/*  Vivace — a fast, pure-Qt media player.
    Copyright (C) 2026 Hironori Komaba
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#include "youtuberesolver.h"

#include <algorithm>

#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QImage>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include "processtree.h"

#include <QSaveFile>
#include <QSignalBlocker>
#include <QStandardPaths>
#include <QThread>
#include <QUrl>
#include <QUrlQuery>

YoutubeResolver::YoutubeResolver(QObject *parent) : QObject(parent)
{
#if QT_CONFIG(process)
    m_process = new QProcess(this);
    m_processTree = std::make_unique<ProcessTree>(m_process);
    connect(m_process, &QProcess::finished, this, &YoutubeResolver::onFinished);
    connect(m_process, &QProcess::errorOccurred, this,
            &YoutubeResolver::onErrorOccurred);
    connect(m_process, &QProcess::readyReadStandardOutput, this,
            &YoutubeResolver::onReadyRead);
#endif
}

YoutubeResolver::~YoutubeResolver()
{
#if QT_CONFIG(process)
    if (m_updateProcess && m_updateProcess->state() != QProcess::NotRunning) {
        m_updateProcessTree->killTree();
        m_updateProcess->kill();
        m_updateProcess->waitForFinished(1000);
    }
    if (m_process->state() != QProcess::NotRunning) {
        m_processTree->killTree();
        m_process->kill();
        m_process->waitForFinished(1000);
    }
#endif
}

void YoutubeResolver::setYtdlPath(const QString &path)
{
    if (path == m_ytdlPath)
        return;
    m_ytdlPath = path;
    emit ytdlPathChanged();
}

void YoutubeResolver::setPreferredHeight(int height)
{
    if (height == m_preferredHeight)
        return;
    m_preferredHeight = height;
    emit preferredHeightChanged();
}

void YoutubeResolver::setCookiesFile(const QString &path)
{
    if (path == m_cookiesFile)
        return;
    m_cookiesFile = path;
    emit cookiesFileChanged();
}

void YoutubeResolver::setCookiesFromBrowser(const QString &browser)
{
    if (browser == m_cookiesFromBrowser)
        return;
    m_cookiesFromBrowser = browser;
    emit cookiesFromBrowserChanged();
}

void YoutubeResolver::setFfmpegLocation(const QString &path)
{
    if (path == m_ffmpegLocation)
        return;
    m_ffmpegLocation = path;
    emit ffmpegLocationChanged();
}

void YoutubeResolver::setDenoLocation(const QString &path)
{
    if (path == m_denoLocation)
        return;
    m_denoLocation = path;
    emit denoLocationChanged();
}

void YoutubeResolver::setCacheDir(const QString &path)
{
    if (path == m_cacheDir)
        return;
    m_cacheDir = path;
    emit cacheDirChanged();
    updateCacheCount();
}

void YoutubeResolver::setCacheSize(int maxFiles)
{
    if (maxFiles == m_cacheSize)
        return;
    m_cacheSize = maxFiles;
    emit cacheSizeChanged();
    if (m_cacheSize > 0)
        enforceCacheLimit(); // a lower limit takes effect immediately
}

void YoutubeResolver::setThumbnailOffset(int seconds)
{
    if (seconds == m_thumbnailOffset)
        return;
    m_thumbnailOffset = seconds;
    emit thumbnailOffsetChanged();
}

void YoutubeResolver::setBusy(bool busy)
{
    if (busy == m_busy)
        return;
    m_busy = busy;
    emit busyChanged();
}

void YoutubeResolver::setDownloading(bool downloading)
{
    if (downloading == m_downloading)
        return;
    m_downloading = downloading;
    emit downloadingChanged();
}

void YoutubeResolver::setInstalling(bool installing)
{
    if (installing == m_installing)
        return;
    m_installing = installing;
    emit installingChanged();
}

void YoutubeResolver::setAutoUpdatePolicy(int policy)
{
    if (policy == m_autoUpdatePolicy)
        return;
    m_autoUpdatePolicy = policy;
    emit autoUpdatePolicyChanged();
}

void YoutubeResolver::setLastAutoUpdateCheck(const QString &isoDateTime)
{
    if (isoDateTime == m_lastAutoUpdateCheck)
        return;
    m_lastAutoUpdateCheck = isoDateTime;
    emit lastAutoUpdateCheckChanged();
}

void YoutubeResolver::setUseManagedYtdlp(bool managed)
{
    if (managed == m_useManagedYtdlp)
        return;
    m_useManagedYtdlp = managed;
    emit useManagedYtdlpChanged();
}

bool YoutubeResolver::isAutoUpdateDue() const
{
    if (!m_useManagedYtdlp)
        return false; // a user-supplied yt-dlp is never touched by Vivace
    switch (m_autoUpdatePolicy) {
    case 1: // every invocation
        return true;
    case 2: // once a day
    case 3: { // once a week
        if (m_lastAutoUpdateCheck.isEmpty())
            return true;
        const QDateTime last =
                QDateTime::fromString(m_lastAutoUpdateCheck, Qt::ISODate);
        if (!last.isValid())
            return true;
        const int days = (m_autoUpdatePolicy == 2) ? 1 : 7;
        return last.addDays(days) <= QDateTime::currentDateTime();
    }
    default: // 0 = never
        return false;
    }
}

void YoutubeResolver::recordAutoUpdateCheck()
{
    if (m_autoUpdatePolicy != 2 && m_autoUpdatePolicy != 3)
        return; // "every invocation" doesn't need a timestamp
    setLastAutoUpdateCheck(QDateTime::currentDateTime().toString(Qt::ISODate));
}

void YoutubeResolver::maybeAutoUpdateThen(const std::function<void()> &next)
{
#if QT_CONFIG(process)
    if (!isAutoUpdateDue()) {
        next();
        return;
    }
    recordAutoUpdateCheck(); // stamp now regardless of outcome below

    m_updateProcess = new QProcess(this);
    // On Windows, yt-dlp -U starts a helper that deletes the replaced
    // yt-dlp.exe.old after yt-dlp exits, so a normal finish must not kill
    // leftover descendants; cancel() still kills them all.
    m_updateProcessTree = std::make_unique<ProcessTree>(
            m_updateProcess, ProcessTree::OnRelease::LeaveDescendants);
    auto finish = [this, next] {
        if (!m_updateProcess)
            return; // already handled (e.g. cancel()) -- don't invoke twice
        m_updateProcess->deleteLater();
        m_updateProcess = nullptr;
        m_updateProcessTree.reset();
        next();
    };
    connect(m_updateProcess, &QProcess::finished, this,
            [finish](int, QProcess::ExitStatus) { finish(); });
    connect(m_updateProcess, &QProcess::errorOccurred, this,
            [finish](QProcess::ProcessError) { finish(); });
    // yt-dlp's own self-update. Failures (offline, or a non-standalone
    // install that rejects -U) are ignored by finish() above -- resolve()/
    // download() proceed with whatever version is already installed.
    m_updateProcess->start(m_ytdlPath, { QStringLiteral("-U") });
#else
    next();
#endif
}

bool YoutubeResolver::isSupportedUrl(const QString &url)
{
    return !videoId(url).isEmpty();
}

// Extract a YouTube video ID; empty when the URL is not a YouTube video page.
// Ported from SMPlayer's RetrieveYoutubeUrl::getVideoID. Only the video ID is
// taken — any `list`, `start_radio`, `index`, timestamp, etc. are discarded.
QString YoutubeResolver::videoId(const QString &url)
{
    QString fixed = url;
    fixed.replace(QLatin1String("m.youtube.com"), QLatin1String("www.youtube.com"));
    if (!fixed.contains(QLatin1String("://")))
        fixed.prepend(QLatin1String("https://"));

    const QUrl u(fixed);
    const QString host = u.host();
    const QString path = u.path();

    if (host == QLatin1String("youtu.be") || host == QLatin1String("y2u.be"))
        return path.mid(1).section(QLatin1Char('/'), 0, 0); // "/<id>[/…]"

    if (!host.contains(QLatin1String("youtube")))
        return {};

    if (path.contains(QLatin1String("watch"))) {
        const QUrlQuery q(u);
        if (q.hasQueryItem(QLatin1String("v")))
            return q.queryItemValue(QLatin1String("v"));
        if (q.hasQueryItem(QLatin1String("video_ids")))
            return q.queryItemValue(QLatin1String("video_ids"))
                    .section(QLatin1Char(','), 0, 0);
        return {};
    }
    // /shorts/<id>, /live/<id>, /embed/<id>
    static const char *const prefixes[] = { "/shorts/", "/live/", "/embed/" };
    for (const char *prefix : prefixes) {
        const QString p = QLatin1String(prefix);
        if (path.startsWith(p))
            return path.mid(p.length()).section(QLatin1Char('/'), 0, 0);
    }
    return {};
}

// Canonical watch URL for a page URL, dropping extra query params (esp. `list`).
static QString canonicalUrl(const QString &pageUrl)
{
    const QString id = YoutubeResolver::videoId(pageUrl);
    return id.isEmpty()
            ? pageUrl
            : QStringLiteral("https://www.youtube.com/watch?v=%1").arg(id);
}

void YoutubeResolver::resolve(const QString &pageUrl)
{
    cancel();

    const QString requestUrl = canonicalUrl(pageUrl);
    m_pageUrl = QUrl(requestUrl);
    setBusy(true);
    maybeAutoUpdateThen([this, requestUrl] { startResolve(requestUrl); });
}

void YoutubeResolver::startResolve(const QString &requestUrl)
{
#if QT_CONFIG(process)
    m_op = Op::Resolve;
    m_process->setProcessChannelMode(QProcess::SeparateChannels);

    // -j (dump single JSON), a MUXED format (see the header note), no playlist.
    QString format = QStringLiteral("best");
    if (m_preferredHeight > 0)
        format = QStringLiteral("best[height<=?%1]/best").arg(m_preferredHeight);

    QStringList args = { QStringLiteral("-j"),
                        QStringLiteral("-f"),
                        format,
                        QStringLiteral("--no-playlist"),
                        QStringLiteral("--no-warnings") };
    // Per yt-dlp's own announcement, YouTube without a JS runtime (Deno by
    // default) is merely "deprecated", not broken: format availability is
    // just reduced, severely so for a signed-in (cookie) request. Streaming
    // never sends cookies (see the class doc comment), so it isn't the
    // "severe" case -- but passing this along when configured (e.g. for
    // download mode, see denoLocation's doc comment) is still harmless here
    // and can only improve format availability, never hurt it. Omit the flag
    // when empty: yt-dlp already looks for "deno" on PATH itself by default.
    if (!m_denoLocation.isEmpty())
        args << QStringLiteral("--js-runtimes") << (QStringLiteral("deno:") + m_denoLocation);
    args << potProviderExtractorArgs();
    args << requestUrl;
    m_process->start(m_ytdlPath, args);
#else
    Q_UNUSED(requestUrl)
    setBusy(false);
    emit failed(tr("YouTube playback is not available on this platform."));
#endif
}

void YoutubeResolver::download(const QString &pageUrl)
{
    cancel();

    const QString requestUrl = canonicalUrl(pageUrl);
    m_downloadId = videoId(pageUrl);
    m_pageUrl = QUrl(requestUrl);

    const QString dir = cacheDir();
    if (dir.isEmpty() || !QDir().mkpath(dir)) {
        emit failed(tr("Could not create the download cache folder."));
        return;
    }

    // LRU cache hit: replay the already-downloaded file without re-fetching,
    // and mark it as most-recently-used.
    const QString cached = cachedFileForId(m_downloadId);
    if (!cached.isEmpty()) {
        touchFile(cached);
        emit downloaded(QUrl::fromLocalFile(cached),
                        QFileInfo(cached).completeBaseName());
        return;
    }
    if (m_downloadId.isEmpty()) {
        emit failed(tr("Could not determine the video id to download."));
        return;
    }

    setBusy(true);
    setDownloading(true);
    maybeAutoUpdateThen([this, requestUrl] { startDownload(requestUrl); });
}

void YoutubeResolver::startDownload(const QString &requestUrl)
{
#if QT_CONFIG(process)
    const QString dir = cacheDir();

    // Prefer H.264 video + m4a audio: those merge into MP4 as a clean remux that
    // works with any ffmpeg (incl. old builds) and plays everywhere. Fall back to
    // the best video+audio (VP9/AV1, e.g. for >1080p) then best progressive. The
    // height cap limits the download size when a preferred quality is set.
    QString format = QStringLiteral(
            "bestvideo[vcodec^=avc1]+bestaudio[ext=m4a]/bestvideo+bestaudio/best");
    if (m_preferredHeight > 0)
        format = QStringLiteral(
                "bestvideo[height<=?%1][vcodec^=avc1]+bestaudio[ext=m4a]/"
                "bestvideo[height<=?%1]+bestaudio/best[height<=?%1]/best")
                .arg(m_preferredHeight);

    // Name the output by title so the window shows something friendly; find it
    // afterwards by the trailing "[<id>].mp4".
    const QString outTemplate =
            dir + QStringLiteral("/%(title).100B [%(id)s].%(ext)s");

    QStringList args = { QStringLiteral("-f"), format,
                         QStringLiteral("--merge-output-format"),
                         QStringLiteral("mp4"),
                         QStringLiteral("--no-playlist"),
                         QStringLiteral("--no-part"),
                         QStringLiteral("--no-mtime"),
                         QStringLiteral("--newline"), // progress on its own lines
                         // Save YouTube's poster as the cache thumbnail (usually
                         // the best image; a frame-grab is only a fallback).
                         QStringLiteral("--write-thumbnail"),
                         QStringLiteral("--convert-thumbnails"),
                         QStringLiteral("jpg"),
                         QStringLiteral("-o"), outTemplate };
    // cookiesFromBrowser (a LIVE browser's own cookie store) takes priority
    // over a static exported cookiesFile -- YouTube's own cookie lifetimes
    // got much shorter, so an exported file goes stale quickly, while
    // re-reading a live browser's store doesn't. yt-dlp itself accepts only
    // one cookie source per invocation, so these are mutually exclusive, not
    // combined.
    if (!m_cookiesFromBrowser.isEmpty())
        args << QStringLiteral("--cookies-from-browser") << m_cookiesFromBrowser;
    else if (!m_cookiesFile.isEmpty())
        args << QStringLiteral("--cookies") << m_cookiesFile;
    if (!m_ffmpegLocation.isEmpty())
        args << QStringLiteral("--ffmpeg-location") << m_ffmpegLocation;
    if (!m_denoLocation.isEmpty())
        args << QStringLiteral("--js-runtimes") << (QStringLiteral("deno:") + m_denoLocation);
    args << potProviderExtractorArgs();
    args << requestUrl;

    m_op = Op::Download;
    m_process->setProcessChannelMode(QProcess::MergedChannels); // progress lines
    m_process->start(m_ytdlPath, args);
#else
    Q_UNUSED(requestUrl)
    setBusy(false);
    setDownloading(false);
    emit failed(tr("YouTube playback is not available on this platform."));
#endif
}

void YoutubeResolver::cancel()
{
    const bool wasDownload = (m_op == Op::Download);
    // Drop the pending auto-update step, if any, WITHOUT invoking its
    // continuation (which would otherwise start the real resolve/download
    // right after this cancel).
#if QT_CONFIG(process)
    if (m_updateProcess) {
        m_updateProcess->disconnect(this);
        if (m_updateProcess->state() != QProcess::NotRunning) {
            m_updateProcessTree->killTree();
            m_updateProcess->kill();
            m_updateProcess->waitForFinished(1000);
        }
        m_updateProcess->deleteLater();
        m_updateProcess = nullptr;
        m_updateProcessTree.reset();
    }
    if (m_process->state() != QProcess::NotRunning) {
        // m_process is long-lived (reused for every resolve()/download()), so
        // it can't be disconnect()ed permanently the way m_updateProcess is
        // above -- but without SOME guard, killing it here re-enters
        // onFinished() synchronously from inside waitForFinished() (Qt emits
        // the signal before returning), which ran with m_op still at its old
        // value and emitted a confusing "did not finish normally" failed()
        // toast on every deliberate, successful cancel. QSignalBlocker only
        // suppresses emission for this scope, leaving the connections intact
        // for the next operation.
        const QSignalBlocker blocker(m_process);
        // Kill the whole tree: for a live stream yt-dlp records through a
        // child ffmpeg, which plain kill() would leave running.
        m_processTree->killTree();
        m_process->kill();
        m_process->waitForFinished(1000);
    }
#endif
    m_op = Op::None;
    setBusy(false);
    setDownloading(false);
    // A cancelled download may have left partial / intermediate files behind.
    if (wasDownload)
        removeCacheFilesForId(m_downloadId);
}

#if QT_CONFIG(process)
void YoutubeResolver::onReadyRead()
{
    if (m_op != Op::Download)
        return; // resolve() consumes stdout (JSON) only at finish
    const QString text =
            QString::fromLocal8Bit(m_process->readAllStandardOutput());
    const QStringList lines = text.split(QRegularExpression(QStringLiteral("[\r\n]")),
                                         Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        const QString trimmed = line.trimmed();
        if (!trimmed.isEmpty())
            emit progress(trimmed);
    }
}

void YoutubeResolver::onErrorOccurred(QProcess::ProcessError error)
{
    if (error == QProcess::FailedToStart) {
        const Op op = m_op;
        m_op = Op::None;
        setBusy(false);
        setDownloading(false);
        Q_UNUSED(op);
        emit failed(tr("Could not run yt-dlp (\"%1\"). Check the path in "
                       "Preferences > Network.")
                            .arg(m_ytdlPath));
    }
    // Other errors surface through onFinished / a non-zero exit code.
}

void YoutubeResolver::onFinished(int exitCode, QProcess::ExitStatus status)
{
    const Op op = m_op;
    m_op = Op::None;
    setBusy(false);
    setDownloading(false);
    if (op == Op::Download)
        finishDownload(exitCode, status);
    else
        finishResolve(exitCode, status);
}

void YoutubeResolver::finishResolve(int exitCode, QProcess::ExitStatus status)
{
    if (status != QProcess::NormalExit) {
        emit failed(tr("yt-dlp did not finish normally."));
        return;
    }
    if (exitCode != 0) {
        QString err = QString::fromUtf8(m_process->readAllStandardError())
                              .trimmed();
        if (err.isEmpty())
            err = tr("yt-dlp exited with code %1.").arg(exitCode);
        emit failed(err);
        return;
    }

    // yt-dlp -j prints one JSON object (first line, if several).
    const QByteArray out =
            m_process->readAllStandardOutput().replace('\r', "").trimmed();
    const QByteArray firstLine = out.split('\n').value(0);
    const QJsonObject json = QJsonDocument::fromJson(firstLine).object();

    const QString mediaUrl = json.value(QStringLiteral("url")).toString();
    const QString title = json.value(QStringLiteral("title")).toString();

    if (mediaUrl.isEmpty()) {
        emit failed(tr("yt-dlp returned no playable stream."));
        return;
    }
    emit resolved(QUrl(mediaUrl), title, m_pageUrl);
}

void YoutubeResolver::finishDownload(int exitCode, QProcess::ExitStatus status)
{
    // Prefer a produced file over the exit code (a merge/postprocess hiccup can
    // still leave a playable file, and batch exit codes are unreliable).
    const QString file = cachedFileForId(m_downloadId);
    if (!file.isEmpty()) {
        touchFile(file);       // most-recently-used
        ensureThumbnail(file); // keep the poster, or fall back to a frame
        enforceCacheLimit();   // evict least-recently-used beyond the size cap
        emit downloaded(QUrl::fromLocalFile(file),
                        QFileInfo(file).completeBaseName());
        return;
    }
    // No final file: clean up any partial/intermediate pieces for this id.
    removeCacheFilesForId(m_downloadId);
    if (status != QProcess::NormalExit) {
        emit failed(tr("The download did not finish normally."));
        return;
    }
    emit failed(tr("yt-dlp produced no file (exit code %1). If this is an HD "
                   "video, check the ffmpeg and Deno paths.").arg(exitCode));
}
#endif // QT_CONFIG(process)

// Matches the FINAL merged output "…[<id>].<ext>" — the id followed by exactly
// one extension. Deliberately excludes yt-dlp's intermediates
// ("…[<id>].temp.mp4", "…[<id>].f399.mp4", "…[<id>].f251.webm").
static QRegularExpression finalFileRe(const QString &id)
{
    return QRegularExpression(
            QStringLiteral("\\[%1\\]\\.[A-Za-z0-9]+$")
                    .arg(QRegularExpression::escape(id)));
}

QString YoutubeResolver::cachedFileForId(const QString &id) const
{
    QDir dir(m_cacheDir);
    if (id.isEmpty() || !dir.exists())
        return {};
    const QRegularExpression re = finalFileRe(id);
    QString best;
    QDateTime bestTime;
    for (const QFileInfo &fi : dir.entryInfoList(QDir::Files)) {
        if (!re.match(fi.fileName()).hasMatch())
            continue;
        if (!bestTime.isValid() || fi.lastModified() > bestTime) {
            bestTime = fi.lastModified();
            best = fi.absoluteFilePath();
        }
    }
    return best;
}

void YoutubeResolver::touchFile(const QString &path) const
{
    // Bump the modification time so it counts as most-recently-used. Best-effort
    // (opening the file just to set its time can fail if it's in use).
    QFile f(path);
    if (f.open(QIODevice::ReadWrite)) {
        f.setFileTime(QDateTime::currentDateTime(),
                      QFileDevice::FileModificationTime);
        f.close();
    }
}

// The cached videos (final "…[<id>].<mediaext>" files; excludes yt-dlp's
// intermediates and the .jpg thumbnails).
QList<QFileInfo> YoutubeResolver::finalCacheFiles() const
{
    QList<QFileInfo> files;
    QDir dir(m_cacheDir);
    if (!dir.exists())
        return files;
    static const QRegularExpression re(
            QStringLiteral("\\[[^\\]]+\\]\\.(?:mp4|mkv|webm|m4a|mov)$"),
            QRegularExpression::CaseInsensitiveOption);
    for (const QFileInfo &fi : dir.entryInfoList(QDir::Files))
        if (re.match(fi.fileName()).hasMatch())
            files.append(fi);
    return files;
}

void YoutubeResolver::deleteVideoAndThumbnail(const QString &videoPath) const
{
    // The video may be briefly locked if it was just released by the player
    // (setSource(QUrl()) frees the OS handle asynchronously), so retry a few
    // times. A file that isn't locked is removed on the first try (no delay).
    for (int i = 0; i < 10 && QFileInfo::exists(videoPath); ++i) {
        if (QFile::remove(videoPath))
            break;
        QThread::msleep(80);
    }
    // The sibling thumbnail shares the base name with a .jpg/.webp extension.
    const QFileInfo fi(videoPath);
    const QString base = fi.absolutePath() + QLatin1Char('/') + fi.completeBaseName();
    QFile::remove(base + QStringLiteral(".jpg"));
    QFile::remove(base + QStringLiteral(".webp"));
}

void YoutubeResolver::enforceCacheLimit()
{
    if (m_cacheSize > 0 && !m_cacheDir.isEmpty()) {
        QList<QFileInfo> files = finalCacheFiles();
        if (files.size() > m_cacheSize) {
            std::sort(files.begin(), files.end(),
                      [](const QFileInfo &a, const QFileInfo &b) {
                          return a.lastModified() < b.lastModified(); // oldest 1st
                      });
            for (int i = 0; i < files.size() - m_cacheSize; ++i)
                deleteVideoAndThumbnail(files.at(i).absoluteFilePath());
        }
    }
    updateCacheCount();
}

QString YoutubeResolver::ffmpegBinary() const
{
    const QString name =
#if defined(Q_OS_WIN)
            QStringLiteral("ffmpeg.exe");
#else
            QStringLiteral("ffmpeg");
#endif
    if (m_ffmpegLocation.isEmpty())
        return QStringLiteral("ffmpeg"); // resolved on PATH
    const QFileInfo fi(m_ffmpegLocation);
    // The setting is normally the folder holding ffmpeg; accept the exe too.
    if (fi.isDir())
        return fi.absoluteFilePath() + QLatin1Char('/') + name;
    return m_ffmpegLocation;
}

void YoutubeResolver::ensureThumbnail(const QString &videoPath) const
{
    const QFileInfo fi(videoPath);
    const QString jpg =
            fi.absolutePath() + QLatin1Char('/') + fi.completeBaseName()
            + QStringLiteral(".jpg");
    // yt-dlp's poster (--write-thumbnail) is normally the best image; keep it
    // unless it's missing or (near-)black. Then fall back to a video frame at
    // the configured offset.
    if (QFileInfo::exists(jpg) && !isImageMostlyBlack(jpg))
        return;
    frameGrabThumbnail(videoPath, jpg);
}

void YoutubeResolver::frameGrabThumbnail(const QString &videoPath,
                                         const QString &jpgPath) const
{
#if QT_CONFIG(process)
    // Grab one frame at the configured offset (default past typical black
    // intros). Detached: playback isn't delayed and the image is ready by the
    // time the cache browser is opened.
    QProcess::startDetached(ffmpegBinary(),
                            { QStringLiteral("-y"),
                              QStringLiteral("-ss"),
                              QString::number(qMax(0, m_thumbnailOffset)),
                              QStringLiteral("-i"), videoPath,
                              QStringLiteral("-frames:v"), QStringLiteral("1"),
                              QStringLiteral("-q:v"), QStringLiteral("3"),
                              QStringLiteral("-update"), QStringLiteral("1"),
                              jpgPath });
#else
    Q_UNUSED(videoPath)
    Q_UNUSED(jpgPath)
#endif
}

bool YoutubeResolver::isImageMostlyBlack(const QString &path)
{
    QImage img(path);
    if (img.isNull())
        return true; // unreadable poster -> treat as unusable, fall back
    img = img.scaled(32, 18, Qt::IgnoreAspectRatio, Qt::FastTransformation);
    qint64 sum = 0;
    int n = 0;
    for (int y = 0; y < img.height(); ++y)
        for (int x = 0; x < img.width(); ++x) {
            sum += qGray(img.pixel(x, y));
            ++n;
        }
    // Near-black average (letterboxed posters keep a bright centre, so their
    // mean stays well above this).
    return n > 0 && (sum / n) < 16;
}

void YoutubeResolver::updateCacheCount()
{
    const int count = finalCacheFiles().size();
    if (count == m_cacheCount)
        return;
    m_cacheCount = count;
    emit cacheCountChanged();
}

QVariantList YoutubeResolver::cacheEntries() const
{
    QList<QFileInfo> files = finalCacheFiles();
    // Most-recently-played first.
    std::sort(files.begin(), files.end(),
              [](const QFileInfo &a, const QFileInfo &b) {
                  return a.lastModified() > b.lastModified();
              });
    // "<title> [<id>]" -> title, id.
    static const QRegularExpression nameRe(
            QStringLiteral("^(.*) \\[([^\\]]+)\\]$"));
    QVariantList out;
    for (const QFileInfo &fi : files) {
        const QString baseName = fi.completeBaseName();
        QString title = baseName;
        QString id;
        const QRegularExpressionMatch m = nameRe.match(baseName);
        if (m.hasMatch()) {
            title = m.captured(1);
            id = m.captured(2);
        }
        const QString thumbBase =
                fi.absolutePath() + QLatin1Char('/') + fi.completeBaseName();
        QString thumbUrl;
        for (const QString &ext : { QStringLiteral(".jpg"),
                                    QStringLiteral(".webp") }) {
            if (QFileInfo::exists(thumbBase + ext)) {
                thumbUrl = QUrl::fromLocalFile(thumbBase + ext).toString();
                break;
            }
        }
        const double mb = fi.size() / (1024.0 * 1024.0);
        out.append(QVariantMap{
            { QStringLiteral("title"), title },
            { QStringLiteral("id"), id },
            { QStringLiteral("fileUrl"), QUrl::fromLocalFile(fi.absoluteFilePath()).toString() },
            { QStringLiteral("thumbnailUrl"), thumbUrl },
            { QStringLiteral("sizeText"), QStringLiteral("%1 MB").arg(mb, 0, 'f', 1) },
            { QStringLiteral("path"), fi.absoluteFilePath() },
            // Epoch ms of last-played (for the browser's timestamp sort).
            { QStringLiteral("modified"),
              double(fi.lastModified().toMSecsSinceEpoch()) }
        });
    }
    return out;
}

void YoutubeResolver::removeCacheEntry(const QUrl &fileUrl)
{
    const QString path = fileUrl.toLocalFile();
    if (path.isEmpty() || QFileInfo(path).absolutePath() != QDir(m_cacheDir).absolutePath())
        return; // only delete inside the cache folder
    deleteVideoAndThumbnail(path);
    updateCacheCount();
}

void YoutubeResolver::noteExternalDownload(const QString &path)
{
    if (path.isEmpty() || QFileInfo(path).absolutePath() != QDir(m_cacheDir).absolutePath())
        return; // only inside the cache folder -- same guard as removeCacheEntry()
    touchFile(path);
    enforceCacheLimit();
    updateCacheCount();
}

void YoutubeResolver::clearDestForOverwrite(const QString &destPath)
{
    // Mirrors deleteVideoAndThumbnail()'s retry: a destination file can be
    // momentarily locked (e.g. it's the file Vivace is currently playing),
    // so retry briefly rather than failing the overwrite outright.
    for (int i = 0; i < 10 && QFileInfo::exists(destPath); ++i) {
        if (QFile::remove(destPath))
            break;
        QThread::msleep(80);
    }
}

QVariantList YoutubeResolver::copyOrMoveToFolder(const QStringList &fileUrls,
                                                  const QUrl &destFolder,
                                                  bool moveFiles)
{
    QVariantList out;
    const QString destDir = destFolder.toLocalFile();
    if (destDir.isEmpty() || !QDir().mkpath(destDir)) {
        for (const QString &fileUrlStr : fileUrls)
            out.append(QVariantMap{
                { QStringLiteral("fileUrl"), fileUrlStr },
                { QStringLiteral("ok"), false },
                { QStringLiteral("error"), tr("Could not create the destination folder") }
            });
        return out;
    }

    static const QRegularExpression nameRe(
            QStringLiteral("^(.*) \\[([^\\]]+)\\]$"));
    bool anyMoved = false;

    for (const QString &fileUrlStr : fileUrls) {
        const QString srcPath = QUrl(fileUrlStr).toLocalFile();
        const QFileInfo srcInfo(srcPath);
        if (srcPath.isEmpty() || !srcInfo.exists()) {
            out.append(QVariantMap{
                { QStringLiteral("fileUrl"), fileUrlStr },
                { QStringLiteral("ok"), false },
                { QStringLiteral("error"), tr("File no longer exists") }
            });
            continue;
        }

        QString title = srcInfo.completeBaseName();
        QString id;
        const QRegularExpressionMatch m = nameRe.match(title);
        if (m.hasMatch()) {
            title = m.captured(1);
            id = m.captured(2);
        }

        const QString destPath = destDir + QLatin1Char('/') + srcInfo.fileName();
        clearDestForOverwrite(destPath);
        const bool ok = moveFiles ? QFile::rename(srcPath, destPath)
                                  : QFile::copy(srcPath, destPath);
        if (!ok) {
            out.append(QVariantMap{
                { QStringLiteral("fileUrl"), fileUrlStr },
                { QStringLiteral("ok"), false },
                { QStringLiteral("error"), moveFiles
                          ? tr("Could not move the file")
                          : tr("Could not copy the file") }
            });
            continue;
        }
        if (moveFiles)
            anyMoved = true;

        // Sibling thumbnail: best effort, not fatal if missing or it fails.
        const QString srcThumbBase =
                srcInfo.absolutePath() + QLatin1Char('/') + srcInfo.completeBaseName();
        const QFileInfo destInfo(destPath);
        const QString destThumbBase =
                destInfo.absolutePath() + QLatin1Char('/') + destInfo.completeBaseName();
        for (const QString &ext : { QStringLiteral(".jpg"), QStringLiteral(".webp") }) {
            if (QFileInfo::exists(srcThumbBase + ext)) {
                const QString destThumbPath = destThumbBase + ext;
                clearDestForOverwrite(destThumbPath);
                if (moveFiles)
                    QFile::rename(srcThumbBase + ext, destThumbPath);
                else
                    QFile::copy(srcThumbBase + ext, destThumbPath);
                break;
            }
        }

        out.append(QVariantMap{
            { QStringLiteral("title"), title },
            { QStringLiteral("id"), id },
            { QStringLiteral("fileUrl"), QUrl::fromLocalFile(destPath).toString() },
            { QStringLiteral("ok"), true }
        });
    }

    if (anyMoved)
        updateCacheCount();
    return out;
}

void YoutubeResolver::removeCacheFilesForId(const QString &id) const
{
    QDir dir(m_cacheDir);
    if (id.isEmpty() || !dir.exists())
        return;
    const QString token = QStringLiteral("[%1]").arg(id);
    for (const QFileInfo &fi : dir.entryInfoList(QDir::Files))
        if (fi.fileName().contains(token))
            QFile::remove(fi.absoluteFilePath());
}

// The official yt-dlp release asset for this platform (GitHub "latest").
QString YoutubeResolver::platformDownloadUrl()
{
#if defined(Q_OS_WIN)
    return QStringLiteral("https://github.com/yt-dlp/yt-dlp/releases/latest/"
                          "download/yt-dlp.exe");
#elif defined(Q_OS_MACOS)
    return QStringLiteral("https://github.com/yt-dlp/yt-dlp/releases/latest/"
                          "download/yt-dlp_macos");
#elif defined(Q_OS_LINUX) && defined(__aarch64__)
    return QStringLiteral("https://github.com/yt-dlp/yt-dlp/releases/latest/"
                          "download/yt-dlp_linux_aarch64");
#else
    return QStringLiteral("https://github.com/yt-dlp/yt-dlp/releases/latest/"
                          "download/yt-dlp");
#endif
}

QString YoutubeResolver::defaultBinName()
{
#if defined(Q_OS_WIN)
    return QStringLiteral("yt-dlp.exe");
#else
    return QStringLiteral("yt-dlp");
#endif
}

QString YoutubeResolver::plannedInstallPath() const
{
    // Update an explicitly-configured binary in place; otherwise install into
    // the app data dir (user-writable, no admin) and adopt that path.
    const QFileInfo fi(m_ytdlPath);
    if (fi.isAbsolute())
        return QDir::toNativeSeparators(m_ytdlPath);
    const QString dir =
            QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir::toNativeSeparators(dir + QLatin1Char('/') + defaultBinName());
}

void YoutubeResolver::installOrUpdate()
{
    if (m_installing)
        return;
    setInstalling(true);

    const QString target = QDir::fromNativeSeparators(plannedInstallPath());
    QDir().mkpath(QFileInfo(target).absolutePath());

    const QUrl downloadUrl(platformDownloadUrl());
    QNetworkRequest req(downloadUrl);
    // GitHub's CDN is friendlier to a browser-like UA; releases/latest 302s to
    // the versioned asset, so follow redirects.
    req.setRawHeader("User-Agent",
                     "Mozilla/5.0 (compatible; Vivace yt-dlp installer)");
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                     QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = m_net.get(req);
    connect(reply, &QNetworkReply::downloadProgress, this,
            &YoutubeResolver::installProgress);
    connect(reply, &QNetworkReply::finished, this, [this, reply, target] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            setInstalling(false);
            emit installFailed(reply->errorString());
            return;
        }

        // Write atomically, then mark executable on Unix.
        QSaveFile file(target);
        if (!file.open(QIODevice::WriteOnly)) {
            setInstalling(false);
            emit installFailed(tr("Could not write %1.").arg(target));
            return;
        }
        file.write(reply->readAll());
        if (!file.commit()) {
            setInstalling(false);
            emit installFailed(tr("Could not save %1.").arg(target));
            return;
        }
#ifndef Q_OS_WIN
        QFile::setPermissions(target,
                              QFile::permissions(target) | QFileDevice::ExeOwner
                                      | QFileDevice::ExeGroup
                                      | QFileDevice::ExeOther);
#endif
        setInstalling(false);
        setYtdlPath(target); // adopt the freshly installed binary
        emit installFinished(QDir::toNativeSeparators(target));
    });
}

// --- PO token provider (BgUtils POT Provider, Generation Script mode) ------

QString YoutubeResolver::potProviderDir() const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
            + QStringLiteral("/bgutil-ytdlp-pot-provider");
}

QString YoutubeResolver::potProviderScriptPath() const
{
    return potProviderDir() + QStringLiteral("/server/build/generate_once.js");
}

bool YoutubeResolver::potProviderInstalled() const
{
    return QFileInfo::exists(potProviderScriptPath());
}

QStringList YoutubeResolver::potProviderExtractorArgs() const
{
    if (!potProviderInstalled())
        return {};
    // script_path (not server_home) is the real, working option name --
    // confirmed directly against the project's own install_plugin_dev.sh,
    // not the (differently-worded) informal usage description found
    // earlier. "youtube:player-client=mweb" is the SAME project's own
    // paired recommendation in that same script (their generated
    // yt-dlp.conf sets both together) -- the mweb client is one PO token
    // generation is well-supported for; only added here, gated on the
    // provider actually being installed, so it's a no-op for anyone who
    // hasn't opted in.
    return { QStringLiteral("--extractor-args"),
             QStringLiteral("youtubepot-bgutilscript:script_path=%1").arg(potProviderScriptPath()),
             QStringLiteral("--extractor-args"),
             QStringLiteral("youtube:player-client=mweb") };
}

QString YoutubeResolver::ytdlpPluginDir()
{
    // Matches yt-dlp's own documented "User Plugins" locations exactly
    // (github.com/yt-dlp/yt-dlp/wiki/Plugin-Development) rather than a path
    // relative to ytdlPath's own binary -- so the plugin keeps working even
    // if the user later points ytdlPath at a different copy of yt-dlp.
#if defined(Q_OS_WIN)
    QString appData = qEnvironmentVariable("APPDATA");
    if (appData.isEmpty())
        appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir::fromNativeSeparators(appData) + QStringLiteral("/yt-dlp/plugins");
#else
    QString xdgConfig = qEnvironmentVariable("XDG_CONFIG_HOME");
    if (xdgConfig.isEmpty())
        xdgConfig = QDir::homePath() + QStringLiteral("/.config");
    return xdgConfig + QStringLiteral("/yt-dlp/plugins");
#endif
}

void YoutubeResolver::setPotProviderInstalling(bool installing)
{
    if (installing == m_potProviderInstalling)
        return;
    m_potProviderInstalling = installing;
    emit potProviderInstallingChanged();
}

void YoutubeResolver::potProviderFail(const QString &message)
{
    setPotProviderInstalling(false);
    emit potProviderInstallFailed(message);
}

// Runs one external command (tar extraction, or a Deno build step) as a
// fresh, self-contained QProcess parented to `this` -- deliberately NOT a
// reused member process (unlike m_process/m_updateProcess above): each of
// this install flow's few steps runs at most once per installOrUpdatePotProvider()
// call, so a fresh QProcess per step avoids ever having to reset/rewire
// signal connections between steps.
void YoutubeResolver::potProviderRunProcess(const QString &program, const QStringList &args,
                                            const QString &workingDir,
                                            const std::function<void()> &onSuccess)
{
#if QT_CONFIG(process)
    auto *process = new QProcess(this);
    process->setWorkingDirectory(workingDir);
    process->setProcessChannelMode(QProcess::MergedChannels);
    connect(process, &QProcess::readyReadStandardOutput, this, [this, process] {
        const QByteArray data = process->readAllStandardOutput();
        const QList<QByteArray> lines = data.split('\n');
        for (const QByteArray &line : lines) {
            const QByteArray trimmed = line.trimmed();
            if (!trimmed.isEmpty())
                emit potProviderInstallProgress(QString::fromUtf8(trimmed));
        }
    });
    connect(process, &QProcess::errorOccurred, this, [this, process, program](QProcess::ProcessError) {
        potProviderFail(tr("Could not run %1: %2").arg(program, process->errorString()));
        process->deleteLater();
    });
    connect(process,
            static_cast<void (QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished),
            this,
            [this, process, program, onSuccess](int exitCode, QProcess::ExitStatus status) {
                const bool ok = (status == QProcess::NormalExit && exitCode == 0);
                process->deleteLater();
                if (!ok) {
                    potProviderFail(tr("%1 exited with an error (code %2).")
                                            .arg(program).arg(exitCode));
                    return;
                }
                onSuccess();
            });
    process->start(program, args);
#else
    Q_UNUSED(args)
    Q_UNUSED(workingDir)
    Q_UNUSED(onSuccess)
    Q_UNUSED(program)
    potProviderFail(tr("YouTube playback is not available on this platform."));
#endif
}

void YoutubeResolver::installOrUpdatePotProvider()
{
    if (m_potProviderInstalling)
        return;
    setPotProviderInstalling(true);
    emit potProviderInstallProgress(tr("Checking the latest release…"));

    QNetworkRequest req(QUrl(QStringLiteral(
            "https://api.github.com/repos/Brainicism/bgutil-ytdlp-pot-provider/releases/latest")));
    req.setRawHeader("User-Agent", "Mozilla/5.0 (compatible; Vivace PO-token-provider installer)");
    req.setRawHeader("Accept", "application/vnd.github+json");
    QNetworkReply *reply = m_net.get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            potProviderFail(tr("Could not check the latest release: %1").arg(reply->errorString()));
            return;
        }
        const QJsonObject obj = QJsonDocument::fromJson(reply->readAll()).object();
        const QString tarballUrl = obj.value(QStringLiteral("tarball_url")).toString();
        if (tarballUrl.isEmpty()) {
            potProviderFail(tr("Could not find the source download URL in the release info."));
            return;
        }

        emit potProviderInstallProgress(tr("Downloading source…"));
        QNetworkRequest tarReq{QUrl(tarballUrl)};
        tarReq.setRawHeader("User-Agent",
                           "Mozilla/5.0 (compatible; Vivace PO-token-provider installer)");
        tarReq.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                           QNetworkRequest::NoLessSafeRedirectPolicy);
        QNetworkReply *tarReply = m_net.get(tarReq);
        connect(tarReply, &QNetworkReply::downloadProgress, this,
                &YoutubeResolver::installProgress);
        connect(tarReply, &QNetworkReply::finished, this, [this, tarReply] {
            tarReply->deleteLater();
            if (tarReply->error() != QNetworkReply::NoError) {
                potProviderFail(tr("Could not download the source: %1")
                                        .arg(tarReply->errorString()));
                return;
            }
            const QString downloadDir = potProviderDir() + QStringLiteral("-download");
            QDir(downloadDir).removeRecursively();
            QDir().mkpath(downloadDir);
            const QString tarPath = downloadDir + QStringLiteral("/source.tar.gz");
            QFile file(tarPath);
            if (!file.open(QIODevice::WriteOnly)) {
                potProviderFail(tr("Could not write %1.").arg(tarPath));
                return;
            }
            file.write(tarReply->readAll());
            file.close();
            potProviderExtract(tarPath);
        });
    });
}

void YoutubeResolver::potProviderExtract(const QString &tarGzPath)
{
    emit potProviderInstallProgress(tr("Extracting…"));
    const QString downloadDir = QFileInfo(tarGzPath).absolutePath();
    const QString extractDir = downloadDir + QStringLiteral("/extracted");
    QDir(extractDir).removeRecursively();
    QDir().mkpath(extractDir);

    // `tar` handles GitHub's own tarball_url format (always .tar.gz)
    // identically on Windows (bsdtar, bundled since Windows 10 1803),
    // Linux, and macOS -- no separate zip-handling code needed anywhere in
    // this install flow, since the plugin's Python source (plugin/
    // yt_dlp_plugins/) and its server/ TypeScript both live in this SAME
    // tarball, confirmed directly against the real repository tree rather
    // than assumed.
    potProviderRunProcess(QStringLiteral("tar"),
                          { QStringLiteral("-xzf"), tarGzPath, QStringLiteral("-C"), extractDir },
                          downloadDir, [this, extractDir] {
        // GitHub's source tarball has ONE top-level directory named
        // "<owner>-<repo>-<short-sha>/" -- find it rather than hardcoding
        // a name that changes with every commit.
        QDir extracted(extractDir);
        const QStringList topLevel =
                extracted.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        if (topLevel.size() != 1) {
            potProviderFail(tr("Unexpected archive layout after extracting "
                               "(expected exactly one top-level folder)."));
            return;
        }
        potProviderInstallPluginThenBuild(extractDir + QLatin1Char('/') + topLevel.first());
    });
}

// Recursively copies srcDir's contents into dstDir (created as needed),
// overwriting any existing files -- QDir has no built-in recursive copy.
static bool copyDirRecursively(const QString &srcDir, const QString &dstDir)
{
    QDir().mkpath(dstDir);
    QDirIterator it(srcDir, QDir::Files | QDir::Hidden, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString srcFile = it.next();
        const QString relative = QDir(srcDir).relativeFilePath(srcFile);
        const QString dstFile = dstDir + QLatin1Char('/') + relative;
        QDir().mkpath(QFileInfo(dstFile).absolutePath());
        QFile::remove(dstFile); // QFile::copy() refuses to overwrite
        if (!QFile::copy(srcFile, dstFile))
            return false;
    }
    return true;
}

void YoutubeResolver::potProviderInstallPluginThenBuild(const QString &extractedDir)
{
    emit potProviderInstallProgress(tr("Installing the yt-dlp plugin…"));
    const QString pluginSrc = extractedDir + QStringLiteral("/plugin/yt_dlp_plugins");
    const QString pluginDst =
            ytdlpPluginDir() + QStringLiteral("/bgutil-ytdlp-pot-provider/yt_dlp_plugins");
    if (!QFileInfo::exists(pluginSrc)) {
        potProviderFail(tr("The downloaded source is missing its plugin/yt_dlp_plugins folder "
                           "(unexpected repository layout)."));
        return;
    }
    if (!copyDirRecursively(pluginSrc, pluginDst)) {
        potProviderFail(tr("Could not copy the yt-dlp plugin into %1.").arg(pluginDst));
        return;
    }

    // Move (not copy) the server/ sources into the real, permanent
    // potProviderDir() location -- this IS what generate_once.js's own
    // eventual absolute path points at, so it has to be the final resting
    // place, not the temporary extraction directory.
    const QString serverSrc = extractedDir + QStringLiteral("/server");
    const QString serverDst = potProviderDir() + QStringLiteral("/server");
    if (!QFileInfo::exists(serverSrc)) {
        potProviderFail(tr("The downloaded source is missing its server/ folder "
                           "(unexpected repository layout)."));
        return;
    }
    QDir(serverDst).removeRecursively();
    QDir().mkpath(QFileInfo(serverDst).absolutePath());
    if (!QDir().rename(serverSrc, serverDst)) {
        // rename() can fail across filesystems/drives -- fall back to a
        // real copy in that case rather than failing outright.
        if (!copyDirRecursively(serverSrc, serverDst)) {
            potProviderFail(tr("Could not move the server/ folder into %1.").arg(serverDst));
            return;
        }
    }

    const QString deno = m_denoLocation.isEmpty() ? QStringLiteral("deno") : m_denoLocation;
    emit potProviderInstallProgress(tr("Installing server dependencies (deno install)…"));
    potProviderRunProcess(deno,
                         { QStringLiteral("install"), QStringLiteral("--allow-scripts=npm:canvas"),
                           QStringLiteral("--frozen") },
                         serverDst, [this, deno, serverDst] {
        emit potProviderInstallProgress(tr("Compiling TypeScript (deno run tsc)…"));
        potProviderRunProcess(deno,
                             { QStringLiteral("run"), QStringLiteral("--allow-net"),
                               QStringLiteral("--allow-env"), QStringLiteral("--allow-read"),
                               QStringLiteral("--allow-write"),
                               QStringLiteral("npm:typescript/tsc") },
                             serverDst, [this] {
            if (!potProviderInstalled()) {
                potProviderFail(tr("The build finished but generate_once.js was not produced "
                                   "-- check the output above for a compiler error."));
                return;
            }
            setPotProviderInstalling(false);
            emit potProviderInstalledChanged();
            emit potProviderInstallFinished();
        });
    });
}

/*  Vivace — a fast, pure-Qt media player.
    Copyright (C) 2026 Hironori Komaba
    SPDX-License-Identifier: GPL-3.0-or-later

    Resolves a YouTube page URL to a directly-playable media URL by running an
    external yt-dlp process and reading its JSON (-j) output — the "url" field
    is fed to QMediaPlayer. Modelled on SMPlayer's youtube/retrieveyoutubeurl
    (GPL-2.0-or-later), but simplified for QtMultimedia: we ask yt-dlp for a
    single MUXED stream ("best[height<=?N]/best") because QMediaPlayer cannot
    merge the separate DASH video+audio streams SMPlayer hands to mpv — so the
    resolvable ceiling is whatever progressive format the site offers (≈720p on
    YouTube). Optional feature, off by default; yt-dlp is user-provided, and so
    is Deno, the external JavaScript runtime yt-dlp itself uses to solve
    YouTube's JS challenges (see denoLocation's doc comment for how much this
    actually matters, and for which mode) -- Vivace doesn't bundle or invoke
    either directly, it only shells out to yt-dlp.
*/

#ifndef YOUTUBERESOLVER_H
#define YOUTUBERESOLVER_H

#include <functional>
#include <memory>

#include <QNetworkAccessManager>
#include <QObject>
#include <QProcess>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

class QFileInfo;
class ProcessTree;

class YoutubeResolver : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    // Path to the yt-dlp executable (name only => resolved on PATH).
    Q_PROPERTY(QString ytdlPath READ ytdlPath WRITE setYtdlPath NOTIFY ytdlPathChanged)
    // Preferred maximum video height (e.g. 720); 0 = no cap.
    Q_PROPERTY(int preferredHeight READ preferredHeight WRITE setPreferredHeight
                       NOTIFY preferredHeightChanged)
    // Download mode: cookies.txt (unlocks HD/age-restricted) and the ffmpeg
    // location yt-dlp needs to merge separate HD video+audio (empty = PATH).
    Q_PROPERTY(QString cookiesFile READ cookiesFile WRITE setCookiesFile
                       NOTIFY cookiesFileChanged)
    // Read cookies live from an installed browser instead of a static
    // exported file (yt-dlp --cookies-from-browser <name>) -- takes priority
    // over cookiesFile when non-empty. DOWNLOAD MODE ONLY, same as
    // cookiesFile itself -- streaming deliberately never sends cookies at
    // all (see the class doc comment above and startResolve()'s own code:
    // a cookie-authenticated URL carries extra signed params QMediaPlayer's
    // FFmpeg backend can't open; this applies just as much to a live
    // browser's cookies as to an exported file, so it stays out of
    // startResolve() entirely, only used in startDownload()).
    // Added because YouTube's own cookie lifetimes got much shorter, making a
    // once-exported cookies.txt go stale quickly. NOTE: on Windows, this only
    // actually works for Firefox -- Chrome/Edge's "App-Bound Encryption"
    // (Chrome 127+, mid-2024) ties cookie decryption to the Chrome binary
    // itself, blocking every external reader including yt-dlp (confirmed via
    // yt-dlp's own issue tracker, still open, tagged "external-issue" by the
    // maintainers -- i.e. not something yt-dlp itself can fix). Linux/macOS
    // Chrome/Edge are unaffected (weaker/no OS-level encryption, or Keychain,
    // both of which yt-dlp already handles).
    Q_PROPERTY(QString cookiesFromBrowser READ cookiesFromBrowser
                       WRITE setCookiesFromBrowser NOTIFY cookiesFromBrowserChanged)
    Q_PROPERTY(QString ffmpegLocation READ ffmpegLocation WRITE setFfmpegLocation
                       NOTIFY ffmpegLocationChanged)
    // Path to the Deno executable yt-dlp uses to solve YouTube's JavaScript
    // challenges (empty => yt-dlp looks for "deno" on PATH itself, its own
    // default behavior). Matters most for DOWNLOAD mode: per yt-dlp's own
    // announcement, YouTube without a JS runtime is "deprecated" but still
    // works, with format availability "severely" reduced specifically for a
    // signed-in (cookie) request -- exactly what download mode's cookies
    // field is for. Streaming never sends cookies (see the class doc
    // comment), so it isn't the severe case and doesn't need this to work;
    // it's applied there too (see resolve()) only because doing so is
    // harmless and can only help, never hurt.
    Q_PROPERTY(QString denoLocation READ denoLocation WRITE setDenoLocation
                       NOTIFY denoLocationChanged)
    // Download-mode LRU cache: folder that downloaded videos are kept in, and
    // the max number of files retained (least-recently-used evicted).
    Q_PROPERTY(QString cacheDir READ cacheDir WRITE setCacheDir
                       NOTIFY cacheDirChanged)
    Q_PROPERTY(int cacheSize READ cacheSize WRITE setCacheSize
                       NOTIFY cacheSizeChanged)
    // Seconds into the video to grab the cache thumbnail (past black intros).
    Q_PROPERTY(int thumbnailOffset READ thumbnailOffset WRITE setThumbnailOffset
                       NOTIFY thumbnailOffsetChanged)
    // Number of cached videos (for enabling the cache browser menu item).
    Q_PROPERTY(int cacheCount READ cacheCount NOTIFY cacheCountChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    // True only while a download() (mode 1) is in progress, for the busy overlay
    // (streaming resolve() also sets busy but is quick).
    Q_PROPERTY(bool downloading READ downloading NOTIFY downloadingChanged)
    // True while yt-dlp itself is being downloaded/updated (installOrUpdate(),
    // the "yt-dlp isn't installed yet" flow -- not the per-invocation
    // self-update below, which is much quicker and doesn't toggle this).
    Q_PROPERTY(bool installing READ installing NOTIFY installingChanged)
    // Automatic self-update cadence applied before every resolve()/download()
    // call: 0 = never, 1 = every invocation, 2 = once a day, 3 = once a week.
    // Runs "<ytdlPath> -U" (yt-dlp's own self-update); failures are ignored
    // (proceed with whatever is installed) so a self-update problem (offline,
    // or a non-standalone install that rejects -U) never blocks playback.
    Q_PROPERTY(int autoUpdatePolicy READ autoUpdatePolicy
                       WRITE setAutoUpdatePolicy NOTIFY autoUpdatePolicyChanged)
    // ISO date-time of the last daily/weekly auto-update check; bound from and
    // written back to Settings.youtubeLastAutoUpdateCheck (see Main.qml) so
    // the cadence survives a restart.
    Q_PROPERTY(QString lastAutoUpdateCheck READ lastAutoUpdateCheck
                       WRITE setLastAutoUpdateCheck NOTIFY lastAutoUpdateCheckChanged)
    // False for a user-supplied yt-dlp (a custom ytdlPath): the auto-update
    // cadence above never runs, regardless of autoUpdatePolicy -- Vivace
    // never touches a yt-dlp it doesn't manage.
    Q_PROPERTY(bool useManagedYtdlp READ useManagedYtdlp
                       WRITE setUseManagedYtdlp NOTIFY useManagedYtdlpChanged)

    // PO (proof-of-origin) token provider: recent videos increasingly need a
    // PO token to play at all -- yt-dlp reports this as "player response
    // playability status: UNPLAYABLE" even with no cookies/authentication
    // involved (a general playability requirement, unlike cookies). Uses
    // the community-standard "BgUtils POT Provider" (github.com/Brainicism/
    // bgutil-ytdlp-pot-provider), already integrated into yt-dlp's own POT
    // Provider Framework, in its "Generation Script" mode (no persistent
    // server process to manage -- yt-dlp just runs a small script on demand
    // via Node.js or Deno, which Vivace already depends on for --js-runtimes
    // above). installOrUpdatePotProvider() downloads the project's source,
    // installs its yt-dlp plugin into yt-dlp's own standard plugin
    // directory, and builds the generation script via Deno (reusing
    // denoLocation). True once server/build/generate_once.js exists.
    Q_PROPERTY(bool potProviderInstalled READ potProviderInstalled
                       NOTIFY potProviderInstalledChanged)
    Q_PROPERTY(bool potProviderInstalling READ potProviderInstalling
                       NOTIFY potProviderInstallingChanged)

public:
    explicit YoutubeResolver(QObject *parent = nullptr);
    ~YoutubeResolver() override;

    QString ytdlPath() const { return m_ytdlPath; }
    void setYtdlPath(const QString &path);
    int preferredHeight() const { return m_preferredHeight; }
    void setPreferredHeight(int height);
    QString cookiesFile() const { return m_cookiesFile; }
    void setCookiesFile(const QString &path);
    QString cookiesFromBrowser() const { return m_cookiesFromBrowser; }
    void setCookiesFromBrowser(const QString &browser);
    QString ffmpegLocation() const { return m_ffmpegLocation; }
    void setFfmpegLocation(const QString &path);
    QString denoLocation() const { return m_denoLocation; }
    void setDenoLocation(const QString &path);
    QString cacheDir() const { return m_cacheDir; }
    void setCacheDir(const QString &path);
    int cacheSize() const { return m_cacheSize; }
    void setCacheSize(int maxFiles);
    int thumbnailOffset() const { return m_thumbnailOffset; }
    void setThumbnailOffset(int seconds);
    int cacheCount() const { return m_cacheCount; }

    // The cached videos, most-recently-played first. Each entry is a map with
    // { title, id, fileUrl, thumbnailUrl, sizeText, path } for the cache browser.
    Q_INVOKABLE QVariantList cacheEntries() const;
    // Delete a cached video (and its thumbnail) by its file:// URL.
    Q_INVOKABLE void removeCacheEntry(const QUrl &fileUrl);

    // Called after some OTHER downloader (PythonYoutubeResolver, on
    // Android -- it has no cache mechanism of its own) writes a video
    // directly into this SAME cacheDir. cacheEntries()/cacheCount are
    // already a pure filesystem scan with no dependency on which code
    // wrote the files there, so the only thing that needs an explicit
    // nudge is this class's own private LRU bookkeeping (touchFile/
    // enforceCacheLimit/updateCacheCount) -- bumping mtime (so this
    // fresh download isn't immediately the next eviction candidate),
    // evicting anything now over the cap, and refreshing cacheCount so
    // e.g. the "YouTube cache" menu item enables correctly. Silently
    // ignores a path outside cacheDir, same guard as removeCacheEntry().
    Q_INVOKABLE void noteExternalDownload(const QString &path);

    // Copies (or, if moveFiles, moves) each cached video in fileUrls -- plus
    // its sibling thumbnail, if any -- into destFolder, renaming on a name
    // collision (Explorer-style " (2)", " (3)", ...). Returns one map per
    // input in the same shape cacheEntries() uses ({title, id, fileUrl} for
    // the NEW location) plus {ok, error}, so a caller can build playlist
    // entries from the successful ones and report the rest. Used by the
    // YouTube cache browser's Save menu (Preferences has no bearing here --
    // this always operates on real cache-dir files regardless of mode).
    Q_INVOKABLE QVariantList copyOrMoveToFolder(const QStringList &fileUrls,
                                                const QUrl &destFolder,
                                                bool moveFiles);

    bool busy() const { return m_busy; }
    bool downloading() const { return m_downloading; }
    bool installing() const { return m_installing; }
    int autoUpdatePolicy() const { return m_autoUpdatePolicy; }
    void setAutoUpdatePolicy(int policy);
    QString lastAutoUpdateCheck() const { return m_lastAutoUpdateCheck; }
    void setLastAutoUpdateCheck(const QString &isoDateTime);
    bool useManagedYtdlp() const { return m_useManagedYtdlp; }
    void setUseManagedYtdlp(bool managed);

    // Where installOrUpdate() would place the yt-dlp binary (in-place if
    // ytdlPath is already an absolute file, else the app data dir).
    Q_INVOKABLE QString plannedInstallPath() const;

    // Download the latest official yt-dlp binary for this platform to
    // plannedInstallPath(), then set ytdlPath to it. Emits installProgress /
    // installFinished / installFailed.
    Q_INVOKABLE void installOrUpdate();

    bool potProviderInstalled() const;
    bool potProviderInstalling() const { return m_potProviderInstalling; }
    // Fetches bgutil-ytdlp-pot-provider's latest tagged source, installs its
    // yt-dlp plugin, and builds its Generation Script via Deno. Safe to call
    // again later to pick up a newer release. Emits potProviderInstallProgress
    // (a line of build output, for a progress overlay) / potProviderInstallFinished
    // / potProviderInstallFailed.
    Q_INVOKABLE void installOrUpdatePotProvider();

    // True for YouTube page URLs (youtube.com / youtu.be family). Mirrors
    // SMPlayer's isUrlSupported, which keys off a resolvable YouTube video ID.
    Q_INVOKABLE static bool isSupportedUrl(const QString &url);

    // The bare video ID for a supported URL (empty otherwise). resolve() uses
    // it to build a canonical watch URL that keeps only the video, dropping
    // extra query parameters — notably `list`, which would otherwise make
    // yt-dlp resolve a whole playlist/radio instead of the single video.
    Q_INVOKABLE static QString videoId(const QString &url);

    // Start resolving to a stream URL; emits resolved() or failed(). A running
    // operation is cancelled first.
    Q_INVOKABLE void resolve(const QString &pageUrl);

    // Download & play mode: run yt-dlp to download an HD file (merging separate
    // video+audio via ffmpeg, using cookies) into a temp folder; emits
    // downloaded() (the local file to play) or failed(), with progress().
    Q_INVOKABLE void download(const QString &pageUrl);
    Q_INVOKABLE void cancel();

signals:
    void ytdlPathChanged();
    void preferredHeightChanged();
    void cookiesFileChanged();
    void cookiesFromBrowserChanged();
    void ffmpegLocationChanged();
    void denoLocationChanged();
    void cacheDirChanged();
    void cacheSizeChanged();
    void thumbnailOffsetChanged();
    void cacheCountChanged();
    void busyChanged();
    void downloadingChanged();
    void autoUpdatePolicyChanged();
    void lastAutoUpdateCheckChanged();
    void useManagedYtdlpChanged();
    // mediaUrl is directly playable; title is the video title; pageUrl echoes
    // the original request.
    void resolved(const QUrl &mediaUrl, const QString &title, const QUrl &pageUrl);
    // A downloaded local file (download mode) to play, with a title from its name.
    void downloaded(const QUrl &fileUrl, const QString &title);
    // A line of yt-dlp's output during a download, for the progress overlay.
    void progress(const QString &line);
    void failed(const QString &message);
    void installingChanged();
    void installProgress(qint64 received, qint64 total);
    void installFinished(const QString &path);
    void installFailed(const QString &message);
    void potProviderInstalledChanged();
    void potProviderInstallingChanged();
    void potProviderInstallProgress(const QString &line);
    void potProviderInstallFinished();
    void potProviderInstallFailed(const QString &message);

private:
    enum class Op { None, Resolve, Download };

    void setBusy(bool busy);
    void setDownloading(bool downloading);
    void setInstalling(bool installing);
    // Qt for iOS has no QProcess (QT_CONFIG(process) is off), so these
    // process handlers exist only where yt-dlp can run.
#if QT_CONFIG(process)
    void onFinished(int exitCode, QProcess::ExitStatus status);
    void onErrorOccurred(QProcess::ProcessError error);
    void onReadyRead();
    void finishResolve(int exitCode, QProcess::ExitStatus status);
    void finishDownload(int exitCode, QProcess::ExitStatus status);
#endif
    void startResolve(const QString &requestUrl);
    void startDownload(const QString &requestUrl);
    // Runs the auto-update step (if due) then calls next(); calls next()
    // immediately when no update is due.
    void maybeAutoUpdateThen(const std::function<void()> &next);
    bool isAutoUpdateDue() const;
    void recordAutoUpdateCheck(); // stamps lastAutoUpdateCheck (daily/weekly only)
    // The cached file for a video id ("…[<id>].<ext>"), or empty if not cached.
    QString cachedFileForId(const QString &id) const;
    void touchFile(const QString &path) const;  // bump mtime (LRU last-used)
    void enforceCacheLimit();                    // evict least-recently-used
    void removeCacheFilesForId(const QString &id) const; // clean partials
    QList<QFileInfo> finalCacheFiles() const;    // the cached videos (not parts)
    void deleteVideoAndThumbnail(const QString &videoPath) const;
    // Removes destPath if it already exists (retrying briefly in case it is
    // momentarily locked), so a save/move to that exact path always
    // overwrites rather than falling back to Explorer-style "<base> (2)"
    // collision naming -- for a YouTube cache save, the user picked that
    // exact destination on purpose (e.g. re-saving the same video), so a
    // silently-renamed duplicate would be surprising, not helpful.
    static void clearDestForOverwrite(const QString &destPath);
    void updateCacheCount();                     // recount + emit
    // Ensure a cache thumbnail exists: keep yt-dlp's downloaded poster if it is
    // usable, else grab a video frame at the offset as a fallback.
    void ensureThumbnail(const QString &videoPath) const;
    void frameGrabThumbnail(const QString &videoPath, const QString &jpgPath) const;
    static bool isImageMostlyBlack(const QString &path); // poster-quality check
    QString ffmpegBinary() const;                // ffmpeg path (location or PATH)
    static QString platformDownloadUrl();
    static QString defaultBinName();

    // PO token provider install/build (see potProviderInstalled's doc comment).
    QString potProviderDir() const;         // AppDataLocation/bgutil-ytdlp-pot-provider
    QString potProviderScriptPath() const;  // potProviderDir()/server/build/generate_once.js
    static QString ytdlpPluginDir();        // yt-dlp's own standard per-user plugin directory
    void setPotProviderInstalling(bool installing);
    void potProviderExtract(const QString &tarGzPath);
    void potProviderInstallPluginThenBuild(const QString &extractedDir);
    // Runs one external step (tar extraction, or a deno build step) as a
    // fresh, self-contained QProcess; calls onSuccess() on a clean (exit
    // code 0) finish, else potProviderFail() with its captured output.
    void potProviderRunProcess(const QString &program, const QStringList &args,
                               const QString &workingDir,
                               const std::function<void()> &onSuccess);
    void potProviderFail(const QString &message);
    // The --extractor-args pair to append when potProviderInstalled() is
    // true, empty otherwise -- shared by startResolve()/startDownload().
    QStringList potProviderExtractorArgs() const;

    QProcess *m_process = nullptr;
    // Kills m_process together with its children (yt-dlp's ffmpeg).
    std::unique_ptr<ProcessTree> m_processTree;
    QProcess *m_updateProcess = nullptr; // transient "<ytdlPath> -U" self-update
    // Lives exactly as long as m_updateProcess is non-null.
    std::unique_ptr<ProcessTree> m_updateProcessTree;
    bool m_potProviderInstalling = false;
    QNetworkAccessManager m_net;
    QString m_ytdlPath = QStringLiteral("yt-dlp");
    int m_preferredHeight = 720;
    QString m_cookiesFile;
    QString m_cookiesFromBrowser;
    QString m_ffmpegLocation;
    QString m_denoLocation;
    QString m_cacheDir;
    int m_cacheSize = 100;
    int m_thumbnailOffset = 10;
    int m_cacheCount = 0;
    bool m_busy = false;
    bool m_downloading = false;
    bool m_installing = false;
    int m_autoUpdatePolicy = 0;
    QString m_lastAutoUpdateCheck;
    bool m_useManagedYtdlp = true;
    Op m_op = Op::None;              // which operation m_process is running
    QString m_downloadId;            // video id of the in-flight download
    QUrl m_pageUrl; // the request currently in flight
};

#endif // YOUTUBERESOLVER_H

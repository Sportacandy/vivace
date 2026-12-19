/*  Vivace — a fast, pure-Qt media player.
    Copyright (C) 2026 Hironori Komaba
    SPDX-License-Identifier: GPL-3.0-or-later

    Preferences > Network, split into subtabs: OpenSubtitles, YouTube
    (yt-dlp streaming + external HD downloader), Proxy (application-wide;
    see NetworkProxyController), and Cast (the Play > Cast > Smartphone/
    tablet server's port; see CastServer). The port lives here rather than
    only in the Cast dialog so a fixed, known port can be opened in advance
    in the OS/router firewall — every desktop OS's own firewall (Windows
    Firewall, Linux ufw/firewalld, macOS's Application Firewall) blocks a
    freshly-listening app on an arbitrary port until the user allows it.
*/

import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts

ColumnLayout {
    spacing: 8

    required property YoutubeSupportDialog youtubeInstallDialog
    required property QtObject ytResolver
    required property YoutubeLoginDialog ytLoginDialog

    // Inline progress line for the PO token provider install below, updated
    // live from ytResolver's own text-line-per-step signals -- shown right
    // next to the button that triggered it rather than routed through
    // Main.qml's video-download busy overlay/OSD, since this action is
    // triggered from (and normally watched from) this Preferences page
    // itself, which can sit in front of or beside the main window.
    property string potStatus: ""
    Connections {
        target: ytResolver
        function onPotProviderInstallProgress(line) { potStatus = line }
        function onPotProviderInstallFinished() {
            potStatus = qsTr("PO token provider installed.")
        }
        function onPotProviderInstallFailed(message) { potStatus = message }
    }

    // Once the embedded login dialog (Android or desktop -- whichever
    // resolver this platform actually has) reports real cookies saved,
    // adopt the resulting file as the active cookies file immediately --
    // no manual Browse… step needed, matching this feature's whole point
    // (no export/transfer round trip).
    Connections {
        target: ytLoginDialog.resolver
        function onCookiesSaved(count) {
            Settings.youtubeCookiesFile = ytLoginDialog.resolver.plannedCookiesPath()
        }
    }

    readonly property string helpText: qsTr(
        "<h1>Network</h1>"
        + "<p><b>OpenSubtitles</b> search uses the REST API, which requires a "
        + "free per-application API key: register at opensubtitles.com, create "
        + "an API consumer, and paste the key here. An account login (username "
        + "and password) is optional but raises the daily download limit.</p>"
        + "<p><b>YouTube</b>: the optional resolver uses an external yt-dlp "
        + "program — when enabled, opening a YouTube URL runs yt-dlp to obtain a "
        + "directly-playable stream. Vivace offers to install yt-dlp for you the "
        + "first time you turn this on (or point it at your own copy with the "
        + "path field below), and can keep it updated on its own per the "
        + "\"Update yt-dlp automatically\" setting. Because QMediaPlayer "
        + "plays a single muxed stream, streaming tops out at the best "
        + "progressive format (about 720p on YouTube). Cookies are deliberately "
        + "NOT used for streaming: an authenticated (cookie) session returns "
        + "URLs a plain player cannot open.</p>"
        + "<p>For <b>HD</b> (and for cookies), enable download mode, or point "
        + "the external downloader at your own tool (a program or .bat/.cmd). "
        + "HD formats are separate video and audio streams that "
        + "cannot be streamed muxed, so Vivace runs yt-dlp (or your tool) to "
        + "download and merge the video, then plays the file it writes into the "
        + "download folder. Download mode also needs Deno, a further external "
        + "program yt-dlp itself uses to solve YouTube's JavaScript challenges — "
        + "without it, a signed-in (cookie) request, exactly what HD downloads "
        + "rely on, sees severely limited format availability. Streaming mode, "
        + "which never sends cookies, is largely unaffected and doesn't need "
        + "Deno. Install Deno yourself and, if it is not on the PATH, set its "
        + "full path in the Download & play settings.</p>"
        + "<p>Recent YouTube videos increasingly require a <b>PO token</b> "
        + "just to play at all — a general playability requirement, "
        + "unrelated to cookies/login, that shows up as yt-dlp reporting the "
        + "video as unavailable. <b>Install PO token provider…</b> sets up "
        + "the community \"BgUtils POT Provider\": a small yt-dlp plugin "
        + "plus a script (built with Deno, the same program used above) "
        + "that yt-dlp runs on demand to generate a token. It applies to "
        + "both streaming and downloading.</p>"
        + "<p>Since YouTube shortened its own cookie lifetimes, an exported "
        + "cookies.txt file can go stale within days. <b>Get cookies from "
        + "browser</b> reads them live from an installed browser instead, "
        + "so there's nothing to re-export. On Windows, only Firefox works "
        + "here — Chrome/Edge's own \"App-Bound Encryption\" blocks every "
        + "external tool, including yt-dlp, from reading their cookies at "
        + "all; Linux and macOS Chrome/Edge are unaffected.</p>"
        + "<p>See <b>Help ▸ Contents ▸ Options</b> for step-by-step "
        + "instructions on exporting a cookies.txt file from your browser, and "
        + "on installing Deno.</p>"
        + "<p>The stream <b>connection timeout</b> (used mainly by live TV "
        + "tuners) has moved to <i>Preferences ▸ TV and radio</i>.</p>"
        + "<p>The <b>Proxy</b> tab applies application-wide: both HTTP and "
        + "SOCKS5 cover OpenSubtitles search and the update check; only HTTP "
        + "additionally covers media playback and yt-dlp (they read the "
        + "http_proxy/https_proxy convention directly instead of going "
        + "through Qt's network stack, and there is no SOCKS5 equivalent for "
        + "that convention).</p>"
        + "<p>The <b>Cast</b> tab sets the port Play ▸ Cast… listens on. "
        + "It's here (rather than only in the Cast dialog) so it stays "
        + "fixed — set it once, allow that port through your firewall/"
        + "router once, and casting keeps working without a new firewall "
        + "prompt every time.</p>")

    TabBar {
        id: tabs
        Layout.fillWidth: true
        // The YouTube tab was hidden on Android once (yt-dlp could never run
        // there) and is back there: Streaming-mode resolution works via an
        // embedded CPython interpreter (see pythonYoutubeResolver in
        // Main.qml). It is hidden on iOS, which has neither yt-dlp (no
        // QProcess) nor the embedded interpreter. pageIndices maps each
        // shown tab to its page in the StackLayout below.
        readonly property var pageLabels: [
            qsTr("OpenSubtitles"), qsTr("YouTube"), qsTr("Proxy"), qsTr("Cast")
        ]
        readonly property var pageIndices: Qt.platform.os === "ios"
                ? [0, 2, 3]
                : [0, 1, 2, 3]
        Repeater {
            model: tabs.pageIndices
            TabButton { text: tabs.pageLabels[modelData] }
        }
    }

    StackLayout {
        Layout.fillWidth: true
        Layout.fillHeight: true
        currentIndex: tabs.pageIndices[tabs.currentIndex]

        // ------------------------------------------- OpenSubtitles
        ScrollView {
            clip: true
            contentWidth: availableWidth

            ColumnLayout {
                width: parent.width
                spacing: 10

                GroupBox {
                    Layout.fillWidth: true
                    title: qsTr("OpenSubtitles")

                    GridLayout {
                        anchors.fill: parent
                        columns: 2
                        columnSpacing: 8
                        rowSpacing: 6

                        RowLayout {
                            spacing: 6
                            Label { text: qsTr("API key:") }
                            HelpMark { text: qsTr("A free per-application key from opensubtitles.com (create an API consumer); subtitle search will not work until this is set.") }
                        }
                        TextField {
                            Layout.fillWidth: true
                            text: Settings.opensubtitlesApiKey
                            placeholderText: qsTr("from opensubtitles.com → API consumers")
                            onEditingFinished: Settings.opensubtitlesApiKey = text
                        }
                        RowLayout {
                            spacing: 6
                            Label { text: qsTr("Username:") }
                            HelpMark { text: qsTr("Optional opensubtitles.com account login; signing in is not required but raises the daily download limit.") }
                        }
                        TextField {
                            Layout.fillWidth: true
                            text: Settings.opensubtitlesUsername
                            onEditingFinished: Settings.opensubtitlesUsername = text
                        }
                        Label { text: qsTr("Password:") }
                        TextField {
                            Layout.fillWidth: true
                            echoMode: TextInput.Password
                            text: Settings.opensubtitlesPassword
                            onEditingFinished: Settings.opensubtitlesPassword = text
                        }
                    }
                }

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    opacity: 0.7
                    font.pixelSize: 12
                    text: qsTr("The account password is stored securely using your "
                               + "operating system's credential manager.")
                }

                Item { Layout.fillHeight: true }
            }
        }

        // ------------------------------------------------- YouTube
        ScrollView {
            clip: true
            contentWidth: availableWidth

            ColumnLayout {
                width: parent.width
                spacing: 10

                GroupBox {
                    Layout.fillWidth: true
                    title: qsTr("YouTube (yt-dlp)")
                    // Previously disabled outright on Android (yt-dlp needs
                    // an external process, and Android blocks executing a
                    // downloaded native binary) -- no longer needed:
                    // Streaming-mode resolution now works there too, via an
                    // embedded CPython interpreter running yt-dlp's own
                    // pure-Python release instead of spawning a subprocess
                    // (see pythonYoutubeResolver in Main.qml). The specific
                    // parts that still can't work on Android (Download &
                    // play, External tool -- both need a native-binary
                    // exec) are excluded individually further down instead.

                    ColumnLayout {
                        anchors.fill: parent
                        spacing: 6

                        RowLayout {
                            spacing: 6
                            CheckBox {
                                id: ytEnable
                                text: qsTr("Play YouTube URLs with yt-dlp")
                                checked: Settings.youtubeEnabled
                                onToggled: Settings.youtubeEnabled = checked
                            }
                            HelpMark { text: qsTr("When on, opening a YouTube URL runs yt-dlp instead of trying to play the page URL as-is.") }
                            Item { Layout.fillWidth: true }
                        }

                        GridLayout {
                            Layout.fillWidth: true
                            enabled: ytEnable.checked
                            columns: 2
                            columnSpacing: 8
                            rowSpacing: 6

                            RowLayout {
                                spacing: 6
                                Label { text: qsTr("Open YouTube URLs by:") }
                                HelpMark { text: qsTr("Streaming is fastest but caps at ~720p "
                                                      + "and can't use cookies. Downloading gets "
                                                      + "full HD (uses cookies + ffmpeg), then "
                                                      + "plays and deletes the file. Or hand off "
                                                      + "to your own external downloader tool.") }
                            }
                            ComboBox {
                                id: modeCombo
                                Layout.fillWidth: true
                                // An external downloader tool needs an arbitrary
                                // user-supplied binary, which can never be bundled
                                // the way ffmpeg/Node.js are -- so that choice is
                                // simply absent from the model on Android, rather
                                // than present-but-disabled. Streaming and
                                // Download & play are both reachable there (via
                                // pythonYoutubeResolver, Main.qml -- an embedded
                                // CPython interpreter running yt-dlp's pure-Python
                                // release, plus a bundled ffmpeg + Node.js for the
                                // download case's HD merge / JS-challenge needs).
                                model: Qt.platform.os === "android"
                                       ? [
                                           qsTr("Streaming (fast, up to ~720p)"),
                                           qsTr("Downloading then playing (HD, cookies)")
                                         ]
                                       : [
                                           qsTr("Streaming (fast, up to ~720p)"),
                                           qsTr("Downloading then playing (HD, cookies)"),
                                           qsTr("An external downloader tool")
                                         ]
                                currentIndex: Settings.youtubeMode
                                onActivated: Settings.youtubeMode = currentIndex
                            }

                            RowLayout {
                                Layout.columnSpan: 2
                                spacing: 6
                                CheckBox {
                                    id: managedYtdlp
                                    text: qsTr("Use managed yt-dlp")
                                    // Android has no equivalent of "point at
                                    // your own yt-dlp executable" at all --
                                    // PythonYoutubeResolver always runs its
                                    // own managed download through the
                                    // embedded interpreter, never a
                                    // user-supplied path -- so force this on
                                    // and non-interactive there, which also
                                    // correctly cascades (via the enabled:
                                    // bindings below, keyed off this
                                    // checkbox) into enabling "Update yt-dlp
                                    // automatically" and disabling "yt-dlp
                                    // path:".
                                    checked: Qt.platform.os === "android"
                                             ? true : Settings.youtubeUseManagedYtdlp
                                    enabled: Qt.platform.os !== "android"
                                    onToggled: Settings.youtubeUseManagedYtdlp = checked
                                }
                                HelpMark { text: qsTr("When on, Vivace installs yt-dlp for you "
                                                      + "(see the button here) and can keep it "
                                                      + "updated automatically below. Turn this "
                                                      + "off to point at your own yt-dlp instead "
                                                      + "-- Vivace will not install or "
                                                      + "auto-update it.") }
                                Item { Layout.fillWidth: true }
                                Button {
                                    text: qsTr("Install / Update yt-dlp…")
                                    enabled: managedYtdlp.checked
                                    onClicked: youtubeInstallDialog.openDialog()
                                }
                            }

                            RowLayout {
                                Layout.columnSpan: 2
                                spacing: 6
                                visible: Qt.platform.os !== "android"
                                Label { text: qsTr("PO token provider:") }
                                HelpMark { text: qsTr("Recent YouTube videos increasingly "
                                                      + "require a \"PO token\" just to play at "
                                                      + "all, even with no login involved -- "
                                                      + "without one, yt-dlp reports the video as "
                                                      + "unavailable. Installs the community "
                                                      + "\"BgUtils POT Provider\" (a small yt-dlp "
                                                      + "plugin plus a script run on demand via "
                                                      + "Deno, which Vivace already uses above) "
                                                      + "so yt-dlp can generate one automatically. "
                                                      + "Applies to both streaming and "
                                                      + "downloading.") }
                                Item { Layout.fillWidth: true }
                                Button {
                                    text: ytResolver.potProviderInstalling
                                          ? qsTr("Installing…")
                                          : (ytResolver.potProviderInstalled
                                             ? qsTr("Reinstall / Update PO token provider…")
                                             : qsTr("Install PO token provider…"))
                                    enabled: !ytResolver.potProviderInstalling
                                    onClicked: {
                                        potStatus = ""
                                        ytResolver.installOrUpdatePotProvider()
                                    }
                                }
                            }
                            Label {
                                Layout.columnSpan: 2
                                Layout.fillWidth: true
                                visible: Qt.platform.os !== "android" && potStatus !== ""
                                wrapMode: Text.WordWrap
                                opacity: 0.75
                                font.pixelSize: 11
                                text: potStatus
                            }

                            RowLayout {
                                spacing: 6
                                enabled: !managedYtdlp.checked
                                Label { text: qsTr("yt-dlp path:") }
                                HelpMark { text: qsTr("Leave as \"yt-dlp\" if it is on your system PATH; otherwise enter the full path to the yt-dlp executable.") }
                            }
                            TextField {
                                Layout.fillWidth: true
                                enabled: !managedYtdlp.checked
                                text: Settings.ytdlPath
                                placeholderText: qsTr("yt-dlp (on PATH) or a full path")
                                onEditingFinished: Settings.ytdlPath = text
                            }
                            RowLayout {
                                spacing: 6
                                enabled: managedYtdlp.checked
                                Label { text: qsTr("Update yt-dlp automatically:") }
                                HelpMark { text: qsTr("Runs yt-dlp's own self-update before "
                                                      + "playing a YouTube video. \"Every time\" "
                                                      + "adds a short delay to each play; the "
                                                      + "daily/weekly options check only that "
                                                      + "often. Failures (e.g. no network) are "
                                                      + "ignored and playback proceeds with "
                                                      + "whatever version is installed. Only "
                                                      + "applies to a managed yt-dlp.") }
                            }
                            ComboBox {
                                id: autoUpdateCombo
                                Layout.fillWidth: true
                                enabled: managedYtdlp.checked
                                model: [
                                    qsTr("Never"),
                                    qsTr("Every time yt-dlp runs"),
                                    qsTr("Once a day"),
                                    qsTr("Once a week")
                                ]
                                currentIndex: Settings.youtubeAutoUpdate
                                onActivated: Settings.youtubeAutoUpdate = currentIndex
                            }
                            RowLayout {
                                spacing: 6
                                Label { text: qsTr("Maximum quality:") }
                                HelpMark { text: qsTr("Upper limit on resolution. Streaming is "
                                                      + "capped at ~720p regardless; downloading "
                                                      + "can reach this height in full HD.") }
                            }
                            ComboBox {
                                id: qualityCombo
                                Layout.fillWidth: true
                                textRole: "label"
                                valueRole: "height"
                                model: [
                                    { label: qsTr("360p"),  height: 360 },
                                    { label: qsTr("480p"),  height: 480 },
                                    { label: qsTr("720p"),  height: 720 },
                                    { label: qsTr("1080p"), height: 1080 },
                                    { label: qsTr("1440p"), height: 1440 },
                                    { label: qsTr("2160p (4K)"), height: 2160 },
                                    { label: qsTr("Best available"), height: 0 }
                                ]
                                Component.onCompleted:
                                    currentIndex = indexOfValue(Settings.youtubeQuality)
                                onActivated: Settings.youtubeQuality = currentValue
                            }
                        }
                    }
                }

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    opacity: 0.7
                    font.pixelSize: 12
                    text: qsTr("yt-dlp is a separate program and is not bundled with Vivace.")
                }

                // ---- Download & play (mode 1) ----
                GroupBox {
                    Layout.fillWidth: true
                    title: qsTr("Download & play")
                    visible: ytEnable.checked && Settings.youtubeMode === 1

                    ColumnLayout {
                        id: downloadPlaySection
                        anchors.fill: parent
                        spacing: 6

                        // "Get cookies from browser" (below) takes priority
                        // over the cookies file whenever it's set to
                        // anything but "Off" -- both the file field/Browse…
                        // button AND "Log in to YouTube…" (which only ever
                        // WRITES to that same file) are pointless to touch
                        // in that state, since whatever they'd produce gets
                        // ignored. Greyed out (not hidden) rather than left
                        // fully interactive-but-irrelevant, so the real
                        // precedence (already true of the underlying
                        // behaviour, and already documented in both rows'
                        // own HelpMarks) is visible at a glance instead of
                        // only discoverable by reading the help text.
                        readonly property bool cookiesFileActive:
                            Settings.youtubeCookiesFromBrowser === ""

                        Label {
                            Layout.fillWidth: true
                            wrapMode: Text.WordWrap
                            opacity: 0.75
                            font.pixelSize: 12
                            // On Android this downloads via the bundled
                            // ffmpeg + Node.js (pythonYoutubeResolver,
                            // Main.qml) instead of user-supplied ones --
                            // see the ffmpeg-location/Deno-path rows' own
                            // Android exclusion below -- but the cookies/
                            // caching behaviour this text describes is now
                            // genuinely shared, so one description covers
                            // both platforms.
                            text: qsTr("Downloads the video (merging HD video and audio "
                                       + "with ffmpeg), plays it, and keeps it in a cache "
                                       + "folder so replaying it is instant. The cache holds "
                                       + "the most recent downloads up to the size below; "
                                       + "older ones are removed.")
                        }
                        GridLayout {
                            Layout.fillWidth: true
                            columns: 2
                            columnSpacing: 8
                            rowSpacing: 6

                            RowLayout {
                                spacing: 6
                                enabled: downloadPlaySection.cookiesFileActive
                                Label { text: qsTr("Cookies file:") }
                                HelpMark { text: Qt.platform.os === "android"
                                    ? qsTr("Optional cookies.txt; unlocks HD, "
                                          + "members-only and age-restricted videos. "
                                          + "Safe here — cookies only affect the "
                                          + "download, not a stream a player must open. "
                                          + "\"Log in to YouTube…\" below fills this in "
                                          + "for you automatically — use it instead of "
                                          + "exporting cookies.txt from a desktop "
                                          + "browser and transferring it here by hand.")
                                    : qsTr("Optional cookies.txt exported from your "
                                          + "browser (yt-dlp --cookies); unlocks HD, "
                                          + "members-only and age-restricted videos. "
                                          + "Safe here — cookies only affect the "
                                          + "download, not a stream a player must open. "
                                          + "See Help ▸ Contents ▸ Options for "
                                          + "step-by-step export instructions.") }
                            }
                            RowLayout {
                                Layout.fillWidth: true
                                spacing: 6
                                enabled: downloadPlaySection.cookiesFileActive
                                TextField {
                                    Layout.fillWidth: true
                                    text: Settings.youtubeCookiesFile
                                    placeholderText: qsTr("optional cookies.txt")
                                    onEditingFinished: Settings.youtubeCookiesFile = text
                                }
                                Button { text: qsTr("Browse…"); onClicked: cookiesFileDialog.open() }
                            }

                            RowLayout {
                                Layout.columnSpan: 2
                                spacing: 6
                                visible: ytLoginDialog.resolver
                                         && ytLoginDialog.resolver.isSupported()
                                enabled: downloadPlaySection.cookiesFileActive
                                Label { text: qsTr("Log in to YouTube:") }
                                HelpMark { text: qsTr("Opens a sign-in page inside Vivace itself and "
                                                      + "saves the resulting session as the cookies "
                                                      + "file above, with no separate export/transfer "
                                                      + "step. On Android this is the only way to get "
                                                      + "fresh cookies at all (there's no live browser "
                                                      + "cookie store to read); on desktop it's mainly "
                                                      + "a fallback for Chrome/Edge on Windows, where "
                                                      + "\"Get cookies from browser\" below can't read "
                                                      + "their cookies. Sign in with the YouTube "
                                                      + "account whose access you want to use, then "
                                                      + "tap \"Save cookies\", then \"Close\".") }
                                Item { Layout.fillWidth: true }
                                Button {
                                    text: qsTr("Log in to YouTube…")
                                    onClicked: ytLoginDialog.open()
                                }
                            }

                            RowLayout {
                                spacing: 6
                                visible: Qt.platform.os !== "android"
                                Label { text: qsTr("Get cookies from browser:") }
                                HelpMark { text: qsTr("Reads cookies live from an installed "
                                                      + "browser instead of the file above — "
                                                      + "recommended, since YouTube's cookie "
                                                      + "lifetimes are now much shorter, making "
                                                      + "an exported cookies.txt go stale within "
                                                      + "days. Takes priority over the cookies "
                                                      + "file when set. On Windows, only Firefox "
                                                      + "actually works here: Chrome/Edge encrypt "
                                                      + "cookies in a way tied to the browser's "
                                                      + "own binary (\"App-Bound Encryption\"), "
                                                      + "which blocks yt-dlp (and every other "
                                                      + "external tool) from reading them at all — "
                                                      + "this is a Chrome-side restriction yt-dlp's "
                                                      + "own developers can't work around. Linux "
                                                      + "and macOS Chrome/Edge are unaffected.") }
                            }
                            ComboBox {
                                Layout.fillWidth: true
                                visible: Qt.platform.os !== "android"
                                readonly property var browserValues: [
                                    "", "firefox", "chrome", "edge", "brave",
                                    "chromium", "opera", "safari", "vivaldi", "whale"
                                ]
                                model: [
                                    qsTr("Off (use the cookies file above)"),
                                    qsTr("Firefox (recommended)"),
                                    qsTr("Chrome"),
                                    qsTr("Edge"),
                                    qsTr("Brave"),
                                    qsTr("Chromium"),
                                    qsTr("Opera"),
                                    qsTr("Safari"),
                                    qsTr("Vivaldi"),
                                    qsTr("Whale")
                                ]
                                currentIndex: browserValues.indexOf(Settings.youtubeCookiesFromBrowser)
                                onActivated: Settings.youtubeCookiesFromBrowser = browserValues[currentIndex]
                            }

                            RowLayout {
                                spacing: 6
                                // Android's ffmpeg is bundled inside the APK
                                // and resolved automatically at runtime (see
                                // PythonYoutubeResolver::ffmpegToolPath()) --
                                // there is no user-supplied path to point at.
                                visible: Qt.platform.os !== "android"
                                Label { text: qsTr("ffmpeg location:") }
                                HelpMark { text: qsTr("Folder containing ffmpeg (yt-dlp needs it "
                                                      + "to merge HD video+audio). Leave empty to "
                                                      + "use ffmpeg from the system PATH.") }
                            }
                            RowLayout {
                                Layout.fillWidth: true
                                spacing: 6
                                visible: Qt.platform.os !== "android"
                                TextField {
                                    Layout.fillWidth: true
                                    text: Settings.youtubeFfmpegLocation
                                    placeholderText: qsTr("empty = use PATH")
                                    onEditingFinished: Settings.youtubeFfmpegLocation = text
                                }
                                Button { text: qsTr("Browse…"); onClicked: ffmpegFolderDialog.open() }
                            }

                            RowLayout {
                                spacing: 6
                                // Android uses a bundled Node.js instead of
                                // Deno (no Deno build exists for Android) --
                                // resolved automatically, same reasoning as
                                // ffmpeg location above.
                                visible: Qt.platform.os !== "android"
                                Label { text: qsTr("Deno path:") }
                                HelpMark { text: qsTr("yt-dlp uses a separate program, Deno, to "
                                                      + "solve YouTube's JavaScript challenges. It's "
                                                      + "most needed here: a signed-in (cookie) "
                                                      + "request — exactly what unlocks HD above — "
                                                      + "sees severely limited format availability "
                                                      + "without it. Streaming mode, which never "
                                                      + "sends cookies, is largely unaffected. Leave "
                                                      + "empty if \"deno\" is already on your system "
                                                      + "PATH; otherwise enter the full path to the "
                                                      + "deno executable. See Help ▸ Contents ▸ "
                                                      + "Options for installation instructions.") }
                            }
                            RowLayout {
                                Layout.fillWidth: true
                                spacing: 6
                                visible: Qt.platform.os !== "android"
                                TextField {
                                    Layout.fillWidth: true
                                    text: Settings.youtubeDenoLocation
                                    placeholderText: qsTr("empty = use PATH")
                                    onEditingFinished: Settings.youtubeDenoLocation = text
                                }
                                Button { text: qsTr("Browse…"); onClicked: denoFileDialog.open() }
                            }

                            RowLayout {
                                spacing: 6
                                // Android keeps a fixed, app-private cache
                                // folder (Settings::defaultYoutubeCacheDir()'s
                                // own Android branch) rather than exposing an
                                // arbitrary user-editable path here -- writing
                                // to a public folder like the desktop default
                                // needs storage permissions this app doesn't
                                // request, and there is no tested folder
                                // picker for it either. Cache SIZE and the
                                // thumbnail fallback below still apply.
                                visible: Qt.platform.os !== "android"
                                Label { text: qsTr("Cache folder:") }
                                HelpMark { text: qsTr("Where downloaded videos are kept for "
                                                      + "reuse. A video already here is replayed "
                                                      + "without downloading again.") }
                            }
                            RowLayout {
                                Layout.fillWidth: true
                                spacing: 6
                                visible: Qt.platform.os !== "android"
                                TextField {
                                    Layout.fillWidth: true
                                    text: Settings.youtubeCacheDir
                                    onEditingFinished: Settings.youtubeCacheDir = text
                                }
                                Button { text: qsTr("Browse…"); onClicked: cacheFolderDialog.open() }
                            }

                            RowLayout {
                                spacing: 6
                                Label { text: qsTr("Cache size:") }
                                HelpMark { text: qsTr("How many downloaded videos to keep. When "
                                                      + "the limit is reached, the "
                                                      + "least-recently-played one is deleted.") }
                            }
                            RowLayout {
                                spacing: 6
                                SpinBox {
                                    from: 1; to: 10000
                                    value: Settings.youtubeCacheSize
                                    onValueModified: Settings.youtubeCacheSize = value
                                }
                                Label { text: qsTr("files") }
                                Item { Layout.fillWidth: true }
                            }

                            RowLayout {
                                spacing: 6
                                Label { text: qsTr("Thumbnail fallback at:") }
                                HelpMark { text: qsTr("The cache thumbnail is normally YouTube's "
                                                      + "own poster image. Only if that is missing "
                                                      + "or black does Vivace grab a video frame — "
                                                      + "this is how many seconds in (past a black "
                                                      + "intro).") }
                            }
                            RowLayout {
                                spacing: 6
                                SpinBox {
                                    from: 0; to: 3600
                                    value: Settings.youtubeThumbnailOffset
                                    onValueModified: Settings.youtubeThumbnailOffset = value
                                }
                                Label { text: qsTr("seconds") }
                                Item { Layout.fillWidth: true }
                            }
                        }
                    }
                }

                // ---- External downloader tool (mode 2) ----
                GroupBox {
                    Layout.fillWidth: true
                    title: qsTr("External downloader tool")
                    // Not reachable on Android at all (needs an arbitrary
                    // native binary) -- same reasoning as the Download &
                    // play GroupBox above.
                    visible: Qt.platform.os !== "android"
                             && ytEnable.checked && Settings.youtubeMode === 2

                    GridLayout {
                        anchors.fill: parent
                        columns: 2
                        columnSpacing: 8
                        rowSpacing: 6

                        RowLayout {
                            spacing: 6
                            Label { text: qsTr("Downloader command:") }
                            HelpMark { text: qsTr("The program or .bat/.cmd script that "
                                                  + "downloads the video; it receives the "
                                                  + "URL as an argument.") }
                        }
                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 6
                            TextField {
                                Layout.fillWidth: true
                                text: Settings.youtubeDownloaderCommand
                                placeholderText: qsTr("e.g. C:\\Tools\\YouTubeDL.bat")
                                onEditingFinished: Settings.youtubeDownloaderCommand = text
                            }
                            Button { text: qsTr("Browse…"); onClicked: downloaderFileDialog.open() }
                        }

                        RowLayout {
                            spacing: 6
                            Label { text: qsTr("Arguments:") }
                            HelpMark { text: qsTr("Arguments passed to the tool; the token "
                                                  + "{url} is replaced by the video URL "
                                                  + "(if omitted, the URL is appended). Add "
                                                  + "any cookies/format flags your tool needs "
                                                  + "here, e.g. --cookies C:\\path\\cookies.txt.") }
                        }
                        TextField {
                            Layout.fillWidth: true
                            text: Settings.youtubeDownloaderArgs
                            placeholderText: "{url}"
                            onEditingFinished: Settings.youtubeDownloaderArgs = text
                        }

                        RowLayout {
                            spacing: 6
                            Label { text: qsTr("Download folder:") }
                            HelpMark { text: qsTr("The folder the tool writes the finished "
                                                  + "file into; Vivace plays the newest "
                                                  + "media file that appears there, so set "
                                                  + "it to match your tool's output folder.") }
                        }
                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 6
                            TextField {
                                Layout.fillWidth: true
                                text: Settings.youtubeDownloadFolder
                                placeholderText: qsTr("your tool's output folder")
                                onEditingFinished: Settings.youtubeDownloadFolder = text
                            }
                            Button { text: qsTr("Browse…"); onClicked: downloadFolderDialog.open() }
                        }
                    }
                }

                Item { Layout.fillHeight: true }
            }
        }

        // --------------------------------------------------- Proxy
        ScrollView {
            clip: true
            contentWidth: availableWidth

            ColumnLayout {
                width: parent.width
                spacing: 10

                GroupBox {
                    Layout.fillWidth: true
                    title: qsTr("Proxy")

                    ColumnLayout {
                        anchors.fill: parent
                        spacing: 6

                        RowLayout {
                            spacing: 6
                            CheckBox {
                                id: proxyEnable
                                text: qsTr("Enable proxy")
                                checked: Settings.proxyEnabled
                                onToggled: Settings.proxyEnabled = checked
                            }
                            HelpMark { text: qsTr("Applies to OpenSubtitles search and the "
                                                  + "update check (both proxy types). Only an "
                                                  + "HTTP proxy also applies to media playback "
                                                  + "and yt-dlp — a SOCKS5 proxy does not reach "
                                                  + "either, since neither goes through Qt's "
                                                  + "network stack.") }
                            Item { Layout.fillWidth: true }
                        }

                        GridLayout {
                            Layout.fillWidth: true
                            enabled: proxyEnable.checked
                            columns: 2
                            columnSpacing: 8
                            rowSpacing: 6

                            Label { text: qsTr("Host:") }
                            TextField {
                                Layout.fillWidth: true
                                text: Settings.proxyHost
                                onEditingFinished: Settings.proxyHost = text
                            }
                            Label { text: qsTr("Port:") }
                            SpinBox {
                                from: 0; to: 65535
                                editable: true
                                value: Settings.proxyPort
                                onValueModified: Settings.proxyPort = value
                            }
                            Label { text: qsTr("Username:") }
                            TextField {
                                Layout.fillWidth: true
                                text: Settings.proxyUsername
                                onEditingFinished: Settings.proxyUsername = text
                            }
                            Label { text: qsTr("Password:") }
                            TextField {
                                Layout.fillWidth: true
                                echoMode: TextInput.Password
                                text: Settings.proxyPassword
                                onEditingFinished: Settings.proxyPassword = text
                            }
                            Label { text: qsTr("Type:") }
                            ComboBox {
                                Layout.fillWidth: true
                                model: ["HTTP", "SOCKS5"]
                                currentIndex: Settings.proxyType
                                onActivated: Settings.proxyType = currentIndex
                            }
                        }
                    }
                }

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    opacity: 0.7
                    font.pixelSize: 12
                    text: qsTr("The proxy password is stored securely using your "
                               + "operating system's credential manager.")
                }

                Item { Layout.fillHeight: true }
            }
        }

        // ----------------------------------------------------- Cast
        ScrollView {
            clip: true
            contentWidth: availableWidth

            ColumnLayout {
                width: parent.width
                spacing: 10

                GroupBox {
                    Layout.fillWidth: true
                    title: qsTr("Cast")

                    GridLayout {
                        anchors.fill: parent
                        columns: 2
                        columnSpacing: 8
                        rowSpacing: 6

                        RowLayout {
                            spacing: 6
                            Label { text: qsTr("Port:") }
                            HelpMark { text: qsTr("The port Play ▸ Cast… listens on. "
                                                  + "Kept fixed here (rather than editable "
                                                  + "each time in the Cast dialog) so you "
                                                  + "can allow it through your firewall/"
                                                  + "router once and it keeps working.") }
                        }
                        SpinBox {
                            Layout.fillWidth: true
                            from: 1024; to: 65535
                            editable: true
                            value: Settings.castPort
                            onValueModified: Settings.castPort = value
                        }
                    }
                }

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    opacity: 0.7
                    font.pixelSize: 12
                    text: qsTr("Your OS's firewall (and most routers) block an app "
                               + "listening on a fresh port until you allow it. Pick "
                               + "a port once here, allow Vivace through your "
                               + "firewall for it, and Cast will keep working "
                               + "without a new prompt each time.")
                }

                Item { Layout.fillHeight: true }
            }
        }
    }

    // Non-visual file/folder pickers (shared by the YouTube tab fields).
    FileDialog {
        id: cookiesFileDialog
        title: qsTr("Select the cookies.txt file")
        options: Settings.useNativeFileDialog ? 0 : FileDialog.DontUseNativeDialog
        // Android's Storage Access Framework picker (what this dialog uses
        // there) returns an opaque content:// URI for a document outside
        // Vivace's own storage -- Qt's own QFile can open it transparently,
        // but embedded CPython's plain open() (which yt-dlp's cookiefile
        // option ultimately calls) has no such bridge and can never open
        // it directly. Copy it into app-private storage once, right here,
        // and store THAT local path instead -- see UiHelpers::
        // copyToAppStorage()'s own doc comment for the full reasoning.
        // Desktop keeps the existing live-external-path behaviour (a
        // plain, already-openable path -- and re-reading it fresh lets a
        // periodically re-exported cookies.txt stay effective with no
        // need to re-pick it here).
        onAccepted: {
            if (Qt.platform.os === "android") {
                const localPath = UiHelpers.copyToAppStorage(selectedFile, "cookies.txt")
                if (localPath !== "")
                    Settings.youtubeCookiesFile = localPath
                else
                    console.warn("cookiesFileDialog: copyToAppStorage failed for "
                                  + selectedFile)
            } else {
                Settings.youtubeCookiesFile = UiHelpers.toLocalPath(selectedFile)
            }
        }
    }
    FileDialog {
        id: denoFileDialog
        title: qsTr("Select the deno executable")
        options: Settings.useNativeFileDialog ? 0 : FileDialog.DontUseNativeDialog
        onAccepted: Settings.youtubeDenoLocation = UiHelpers.toLocalPath(selectedFile)
    }
    FolderDialog {
        id: ffmpegFolderDialog
        title: qsTr("Select the folder containing ffmpeg")
        onAccepted: Settings.youtubeFfmpegLocation = UiHelpers.toLocalPath(selectedFolder)
    }
    FolderDialog {
        id: cacheFolderDialog
        title: qsTr("Select the download cache folder")
        onAccepted: Settings.youtubeCacheDir = UiHelpers.toLocalPath(selectedFolder)
    }
    FileDialog {
        id: downloaderFileDialog
        title: qsTr("Select the downloader program")
        options: Settings.useNativeFileDialog ? 0 : FileDialog.DontUseNativeDialog
        onAccepted: Settings.youtubeDownloaderCommand = UiHelpers.toLocalPath(selectedFile)
    }
    FolderDialog {
        id: downloadFolderDialog
        title: qsTr("Select the download folder")
        onAccepted: Settings.youtubeDownloadFolder = UiHelpers.toLocalPath(selectedFolder)
    }
}

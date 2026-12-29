# Changelog

All notable changes to Vivace are documented here. Format loosely follows
[Keep a Changelog](https://keepachangelog.com/).

Vivace's `v0.1.1` tag has been re-cut several times without a version bump,
each time replacing the previous release's binaries in place — so unlike a
typical changelog, the `[0.1.1]` entry below has grown across those re-cuts
rather than being written once. Future releases that bump the version will
each get their own entry instead.

## [Unreleased]

### Fixed
- On Android, the app settings showed Vivace's version as 1.0. They now
  show the real version, for example 0.8.1. The APK's version code now
  grows with each release (801 for 0.8.1), so Android can tell releases
  apart.

## [0.8.1] — 2026-12-29

### Fixed
- While the mouse pointer rested on the seek bar, the seek preview decoded
  the same frame again every 60 ms. Depending on the video, this used up
  to about one CPU core.
  Vivace now decodes a new preview frame only when the pointer moves to
  another position.

## [0.8.0] — 2026-12-20

### Added
- An unsigned iOS build (`Vivace-ios-arm64-unsigned.ipa`) for developers,
  untested on real devices. Sign it with your own Apple ID before you
  install it; see "iOS" in README.md.

### Changed
- On Windows, macOS, and Linux, ARIB captions in TS recordings show as
  images with the position, color, and ruby (furigana) of the broadcast.
  Before, they showed as plain white text at the bottom of the video.
  On Linux, the captions need a Japanese font, for example from the
  `fonts-noto-cjk` package.
- When an MP4 or Matroska file has a bitmap subtitle track and a text
  subtitle track in the same preferred language, Vivace now selects the
  bitmap track by default. The bitmap track keeps the position and color
  of the captions. Before, Vivace selected the first track that matched.

### Fixed
- A double-click on a playlist row plays that row. Before, the rows
  above it could grow after the first click and move it down, so the
  second click sometimes played the row above.
- The Android APK from CI can be installed. It had no signature before;
  CI now signs it with the project's private key, so later APKs install
  over it as updates.
- macOS and iOS show the full version (for example 0.7.2) instead of
  the major and minor numbers only (0.7).

## [0.7.2] — 2026-11-29

### Fixed
- ARIB captions in TS recordings no longer show formatting tags such as
  `{\an7}` or `{\pos(...)}` as part of the caption text. Ruby (furigana)
  over the captions is no longer shown.

## [0.7.1] — 2026-11-28

### Changed
- Android: in fullscreen, a tap in the top third of the screen shows or
  hides the toolbar, and a tap in the bottom third shows or hides the
  control bar. Before, you had to touch the thin edge of the screen. A tap
  in the middle third runs the left click function, as before.
- In fullscreen, the toolbar and the control bar stay visible while no
  media plays.

## [0.7.0] — 2026-11-28

### Added
- Playlist: music files without a picture now show a music icon instead
  of an empty box. The note's color changes with the row number. Other
  entries that can't get a thumbnail, such as streams or files that
  ffmpeg can't read, show a neutral media icon. Embedded cover art still
  shows when Vivace can read it.

### Changed
- All prebuilt packages now use the Qt 6.12.0 kits of
  [vivace-qt-build](https://github.com/Sportacandy/vivace-qt-build/releases).
  The kits contain the Vivace Qt Multimedia patches and an LGPL FFmpeg
  7.1.5. The packages no longer contain GPL FFmpeg libraries, such as
  `postproc`.
- macOS: the `.dmg` now has AV1 playback, the improved speed/pitch
  compensation, bitmap subtitles, and deinterlacing. It is now for Apple
  silicon only and doesn't run on Intel Macs.
- Android: the APK now has AV1 playback, the improved speed/pitch
  compensation, and bitmap subtitles.
- Linux arm64: the Ubuntu `.tar.gz` is now built against the
  `gcc_arm64_ubuntu` kit and runs on Ubuntu 24.04 only; the `-bookworm`
  build is for Debian 12 and Raspberry Pi OS based on it. The embedded
  YouTube login is in an arm64 build only if its kit has QtWebEngine.
- Source: the `patches/` folder and the `build-patched-qtmultimedia-*`
  scripts are gone. The patches are now in vivace-qt-build.

### Fixed
- YouTube: cookies saved with **Log in to YouTube…** stopped working after
  a while. The login window kept the YouTube page open after **Close**,
  and YouTube changes the sign-in cookies of an open page. Now **Save
  cookies** leaves the YouTube page before it saves, and **Close** closes
  the page. Each **Log in to YouTube…** starts a new session, so you sign
  in again every time.
- YouTube: after **Save cookies**, the login window showed a plain-text
  page that looked like an error. The window now shows "Saving cookies…"
  and then the result in place of the page.
- YouTube: a video removed in the **YouTube cache** window stayed in the
  playlist, and playing it showed an error. Removing a cached video now
  also removes it from the playlist.

## [0.6.1] — 2026-11-07

### Fixed
- Android: Vivace wasn't listed under "Share" for video, audio and
  playlist files. You can now share these files to Vivace from a file
  manager.
- Android: Vivace wasn't listed under "Open with" for a file on a network
  share (SMB or NAS) in file managers that stream such files over HTTP,
  such as CX File Explorer.
- Android: a file opened from another app while Vivace was running
  restarted Vivace, and the file didn't open.
- Android: a file from another app didn't open if its name had spaces or
  non-ASCII characters, such as Japanese. Vivace showed "Could not open
  source device".

### Changed
- Android: a playlist from another app whose files are all missing now
  shows "The files in this playlist aren't available" instead of "Could
  not open file". Some file managers pass only a copy of the playlist
  file, without the media files it lists. CX File Explorer does this for
  a playlist on a NAS.

## [0.6.0] — 2026-11-06

### Changed
- Vivace now uses Qt 6.12.0 (previously 6.11.1). Vivace's qtmultimedia
  patches (AV1, speed and pitch compensation, bitmap subtitles,
  deinterlacing) now apply to Qt 6.12.0.

### Added
- Android: Vivace is listed under "Open with" in file managers for
  video, audio and playlist files.
- Favorites, TV and Radio editors: a "…" button next to each item's
  Media field picks a media or playlist file. On Android, Vivace stores
  the file's real path when it can read the file by that path.

### Fixed
- Windows: Vivace 0.5.3 needed `python314.dll` and didn't start on a PC
  without Python 3.14 installed.
- Windows: "Launch Vivace" on the installer's last page didn't start
  Vivace. Vivace now also starts when another program opens it from the
  Windows system folder.
- Windows: on a small screen or with high display scaling (for example
  1920×1080 at 150%), the title bar of the main window and of large
  dialogs such as Preferences was above the top of the screen, so you
  couldn't move, minimize, maximize or close them. Vivace now moves each
  window so its title bar is visible, and makes a window smaller if it
  doesn't fit. Windows that span several monitors stay where they are.
- Android: a playlist opened with the system file picker didn't play,
  because Vivace didn't read its entries. Vivace now plays the entries,
  including file names relative to the playlist's folder. The first time,
  Vivace asks for permission to read media files.
- Android: "Add current media" saved the playlist's address instead of
  the video that was playing.
- Android: the Favorites editor named a new item after an internal
  document ID (for example `msf:7333`) instead of the file name.
- Cancel during a YouTube download or address lookup now also stops the
  ffmpeg processes that yt-dlp starts.
- Android release builds failed Android's lint check because they
  included the test files of the embedded Python. The APK is about 36 MB
  smaller without them.
- Android: the downloadable APKs (built by CI, including 0.5.3) were
  missing parts of the embedded Python's standard library, such as
  `zipfile/_path`, which yt-dlp needs for YouTube playback. Vivace's
  Android build now always keeps them.
- Android: YouTube downloads failed with "Requested format is not
  available". Vivace's bundled Node.js didn't run: the Qt 6.12 build
  kept it inside the APK, and current yt-dlp passes it a flag that
  Node.js 18 rejects. Vivace now installs Node.js as a real file and
  patches yt-dlp to skip that flag.

## [0.5.3] — 2026-09-26

### Added
- Android: a "Log in to YouTube…" button (Preferences ▸ Network ▸
  YouTube, next to the cookies file field) opens a sign-in page inside
  Vivace itself and saves the resulting session as the active cookies
  file — no manual export/transfer from a desktop browser needed, the
  Android equivalent of desktop's "Get cookies from browser".
- Windows/Linux/macOS: the same "Log in to YouTube…" button is now also
  available on desktop (using an embedded, Chromium-based view instead
  of Android's native WebView) — mainly useful as a fallback for
  Chrome/Edge on Windows, where "Get cookies from browser" can't read
  their cookies at all. Requires a Qt build with QtWebEngine; degrades
  gracefully (the button just doesn't appear) if it isn't available.

### Fixed
- Preferences ▸ Network ▸ YouTube: "Cookies file" and "Log in to
  YouTube" are now greyed out whenever "Get cookies from browser" is
  set to anything but "Off", instead of staying interactive while
  silently ignored (yt-dlp only ever reads one cookie source per
  invocation, preferring the live browser cookie store when set).
- CI: the Android release build was missing a required Qt module,
  which would have made it fail the same way the nightly build once
  did before that was fixed.

## [0.5.2] — 2026-09-22

### Added
- YouTube: Preferences ▸ Network ▸ YouTube ▸ Download & play gained a
  "Get cookies from browser" option, reading cookies live from an
  installed browser instead of a previously-exported `cookies.txt` —
  recommended now that YouTube's own cookie lifetimes are much shorter,
  making an exported file go stale within days. On Windows, only
  Firefox actually works here; Chrome/Edge's "App-Bound Encryption"
  blocks yt-dlp (and every other external tool) from reading their
  cookies at all. Linux and macOS Chrome/Edge are unaffected.
- YouTube: an "Install PO token provider…" button (Preferences ▸
  Network ▸ YouTube) sets up the community "BgUtils POT Provider" so
  yt-dlp can generate a PO token on demand — increasingly required just
  to play a video at all, independent of cookies/login. Applies to both
  streaming and downloading.
- Android: YouTube playback now generates a PO token automatically too
  (via a bundled, pre-built copy of the same "BgUtils POT Provider"
  project, running on the app's own bundled Node.js) — no user setup
  needed, unlike the desktop install button above.

## [0.5.1] — 2026-09-21

### Fixed
- Android: `find_program(bash)` for the bundled YouTube "Download & play"
  build step could resolve to `C:\Windows\System32\bash.exe` on some
  Windows machines, which cannot run the build script at all — build now
  prefers Git for Windows' own bash and rejects the System32 one
  explicitly if found instead.
- Android: a device that had run an earlier build (from before a fix to
  how the embedded Python standard library gets extracted from the APK)
  could get stuck reusing that old, incomplete extraction forever, even
  after installing a newer build with the fix already in it — showing
  `ModuleNotFoundError: No module named 'zipfile._path'` when trying to
  use YouTube. Fixed by making a fresh extraction happen once,
  independent of the bundled Python version.

## [0.5.0] — 2026-09-20

### Added
- Android support: an initial port covering playback, YouTube (both
  streaming and Download & play, via a bundled embedded Python running
  yt-dlp plus a bundled minimal ffmpeg + Node.js for HD merging and
  JS-runtime challenges), AndroidKeyStore-backed credential storage,
  and a Share-intent handler for opening files from other apps.
  CI now also builds and publishes a (debug-signed) Android APK
  alongside every other platform's nightly and release downloads.
- A dedicated Preferences ▸ Toolbars page for editing the toolbar,
  control bar, and status bar, reachable even when the menu bar itself
  is hidden — replacing the old Options ▸ Toolbars/Status bar
  submenus and the standalone toolbar-editor dialog. A new "Show menu
  bar" option (Preferences ▸ Interface) lets it be hidden entirely,
  mainly useful on Android.
- The toolbar and control bar can now show every action already
  reachable from the menu bar — speed controls, A-B markers, TV/Radio,
  video track/aspect/rotate/size, audio/subtitle delay, DVD/Blu-ray
  title/chapters/bookmarks, and more (35 new items in the editable
  catalog) — and both bars now wrap onto extra rows instead of
  clipping when the window is too narrow.
- A "Seek" submenu (Play menu) grouping the Rewind/Forward actions,
  mirroring the existing "Speed" submenu.
- New menu icons for delay/volume/speed/subtitle actions, a dedicated
  help icon, and refreshed playback-speed icon artwork.

### Fixed
- Seeking while paused could leave the picture frozen on the pre-seek
  frame whenever Video ▸ Deinterlace's Auto/Yadif/Bwdif modes were
  active (the seek bar and OSD still updated correctly) — deinterlace's
  own one-frame lookahead was stalling the single frame Qt forces
  through the renderer on a paused seek.
- Play ▸ Speed's +1%/-1%/+4%/-4%/+10%/-10% actions multiplied the
  current playback rate instead of adding a fixed step, so repeated
  presses compounded instead of moving by a consistent amount.
- Several duplicate menu keyboard mnemonics (Play, Zoom and pan,
  Audio, Toolbars, Help).
- Preferences ▸ Network's YouTube tab, and Interface's Instances and
  Fullscreen tabs, could render far too narrow.
- A duplicate internal id could make the Preferences dialog fail to
  open at all.
- Removed the "DVB tuner" section from Preferences ▸ TV and radio, and
  the "Multimedia engine" row from Preferences ▸ General — both were
  non-functional placeholders for capabilities Vivace never actually
  has (DVB capture, multiple media backends).

## [0.4.7] — 2026-09-12

### Fixed
- A preferred audio language (Preferences ▸ General ▸ Audio) could be
  silently ignored on DVDs, leaving a different track active than the
  one requested — the disc's own declared audio languages weren't
  being consulted for this, the same class of issue already fixed for
  DVD subtitles and Blu-ray audio.

## [0.4.6] — 2026-09-05

### Fixed
- Pressing Stop on a DVD while a subtitle was on screen left that
  subtitle showing over the "Drop media files here" placeholder.

## [0.4.5] — 2026-09-05

### Fixed
- Selecting a DVD subtitle language in Subtitles ▸ Track could show the
  wrong language, or none at all, on discs with many subtitle tracks —
  the disc's own stream-mapping table wasn't being consulted, so a
  language selection could silently resolve to a completely different
  physical subtitle stream on the disc.

## [0.4.4] — 2026-08-31

### Fixed
- Pressing Stop while playing a live TV stream didn't close the
  connection to the streaming server, and in some cases could freeze
  Vivace entirely. Radio streams and ordinary files were unaffected.

## [0.4.3] — 2026-08-27

### Fixed
- The small preview thumbnail shown while dragging the seek bar could
  show a solid black box instead of a frame, whenever Video ▸
  Deinterlace's default mode was Auto (the default since v0.4.1).
  Deinterlacing is now skipped for that preview specifically — ordinary
  playback's own Auto deinterlacing is unaffected.

## [0.4.2] — 2026-08-23

### Fixed
- Windows builds could silently ship with Blu-ray Disc playback disabled
  (a Chocolatey/MSI PATH-refresh timing issue in CI meant the build tool
  needed to compile it in wasn't always found). If Blu-ray discs failed
  to open in v0.4.1's Windows release with "Could not open the Blu-ray
  disc" or "No Blu-ray video found", this release fixes it — no user
  action needed beyond updating.

## [0.4.1] — 2026-08-22

### Added
- An "Auto" choice for Video ▸ Deinterlace's default mode (Preferences ▸
  General ▸ Video), which deinterlaces (using Bwdif) only the frames a
  file itself marks as interlaced, leaving progressive frames untouched
  — no per-file configuration needed. Not offered on the per-file
  Video ▸ Deinterlace menu, since it only makes sense as a default.
  Requires the same custom-built Qt Multimedia as the other Deinterlace
  modes.

### Changed
- Auto is now the default deinterlace mode (previously None). If you had
  explicitly set Video ▸ Deinterlace's default to "None" or "Auto"
  before this release, that saved choice now means the other one —
  re-check Preferences ▸ General ▸ Video if this matters to you.

## [0.4.0] — 2026-08-20

### Added
- Video ▸ Deinterlace (None / Yadif / Bwdif), with a configurable default
  in Preferences ▸ General ▸ Video. Requires a custom-built Qt Multimedia
  (see README.md's "Deinterlacing" section) — no effect with a stock Qt.
- Basic Blu-ray Disc playback: Open ▸ Disc ▸ Blu-ray, title/chapter
  browsing (Browse ▸ Title/Chapters), Audio/Subtitles ▸ Track labelled
  with the disc's own declared language, via libbluray. Multi-clip
  titles now play back gaplessly, with no stutter or rebuild at clip
  boundaries. Selecting a Blu-ray subtitle (PG/PGS) track now correctly
  renders on screen (requires the custom-built Qt Multimedia mentioned
  above). No on-disc menu navigation, and AACS-encrypted commercial
  discs need a usable key libbluray can find — see README.md's
  "Blu-ray Disc playback" section. libbluray is built from source
  automatically as part of the build (needs `meson`/`ninja`/`git` at
  configure time; optional, compiles out gracefully otherwise) — no
  system package or manual setup needed.
- Preferences ▸ General ▸ Preferred audio and subtitles: an option to
  skip the automatically-shown subtitle when the audio track that
  actually got selected is already in a preferred language.
- Configurable edge smoothing for bitmap subtitles (DVD discs and
  embedded tracks), Preferences ▸ Subtitles.

### Fixed
- Several DVD on-screen menu bugs: menus unreachable behind
  title-chained decision trees on some discs, a chapter-submenu
  carousel that replayed earlier pages instead of jumping directly to
  the selected one, dead audio/subtitle-selection buttons on some
  menus, and mispositioned highlight rectangles on some menu pages.
- DVD subtitle position and timing after seeking, on discs with an
  uneven (VBR) bitrate, and in fullscreen.
- The DVD menu's button-highlight overlay could get stuck on screen
  after a drag-and-drop open, clicking Stop, or opening a new file or
  disc while a menu was showing.
- A Blu-ray disc could show a phantom extra audio track that doesn't
  actually exist on the disc; audio/subtitle track selection wasn't
  remembered across a seek; track labels didn't show the disc's own
  declared language.

## [0.3.2] — 2026-08-10

### Fixed
- Help ▸ About Vivace's Links section, and all three installer configs,
  pointed at an invalid GitHub URL (`github.com/vivace-player`, not a
  real user/org) instead of the actual repo.
- The YouTube "Download & play" progress overlay's Cancel button didn't
  respond to clicks — an invisible click-catching layer over the video
  sat on top of it and swallowed the click before it reached the button.
- Cancelling a YouTube download showed a confusing "did not finish
  normally" error message even though the cancel itself worked correctly.

## [0.3.1] — 2026-08-10

### Added
- A Linux `.tar.gz` build for arm64 desktop Linux, alongside the existing
  x86_64 build.
- A second, separate arm64 build, `Vivace-linux-aarch64-bookworm.tar.gz`,
  specifically for Raspberry Pi OS: Qt's official prebuilt arm64 binaries
  need glibc 2.39+, but Raspberry Pi OS is still commonly based on
  Debian 12 "bookworm" (glibc 2.36), so this build compiles the entire
  Qt SDK from source inside a Debian 12 container instead. See README's
  "Which Linux arm64 build do I want?" for which one to use.
- A desktop menu entry for the `.tar.gz` releases: run
  `share/applications/install-desktop-entry.sh` once after extracting to
  add Vivace to your application menu and make it pinnable to your
  taskbar/dock.

### Fixed
- The Linux `.tar.gz` didn't bundle Qt's own Wayland platform plugin, so
  on a Wayland session (the default on many current distributions) it
  fell back to xcb/XWayland — which doesn't work on every system — and
  needed the `qt6-wayland` system package installed separately just to
  start. CI now ensures the plugin's own runtime libraries are present
  at build time, so the deploy step picks it up automatically; no
  separate system package is needed for this anymore.
- Help ▸ Check for update always reported `0.1.2` as the latest available
  version, regardless of what was actually installed — the version
  manifest it checks against hadn't been bumped since that release.
- The Raspberry Pi OS Bookworm build started but couldn't play any media
  at all, with no error shown: its container image had no PulseAudio,
  PipeWire, or ALSA development package installed, so Qt Multimedia's
  FFmpeg backend — which requires PulseAudio or PipeWire on Linux — was
  never built in the first place.

### Documentation
- Documented that the Linux `.tar.gz` may still need `libxcb-cursor0`
  installed (a well-known Qt 6.5+ packaging gotcha — the xcb platform
  plugin loads it at runtime rather than linking it, so it can't be
  bundled automatically).

## [0.3.0] — 2026-08-08

### Fixed
- After reopening a file whose audio/subtitle track choice was
  remembered (or that has a language preference set in Preferences),
  playback correctly resumed the right track — but the *Audio ▸ Track*/
  *Subtitles ▸ Track* menus kept showing "Off"/the default track
  checked instead of the actual one. Qt Multimedia doesn't announce a
  track change unless the track *list* itself changes, only when a
  track is picked directly through the menu; the code path that
  restores a remembered or preferred track was setting it a level
  too low to trigger that announcement. The menus now correctly
  reflect the track that's actually playing.
- Selecting certain embedded subtitle tracks (image-based formats like
  DVD subtitles, PGS, or DVB — anything that isn't text) could crash
  Vivace outright, on every platform. The bug is in Qt Multimedia's
  FFmpeg plugin itself (a missing null check before reading subtitle
  text that image-based tracks never populate). Fixing it — and making
  those bitmap subtitles actually display, which Qt Multimedia's public
  API had no way to do at all before — requires a custom-built Qt; see
  "Bitmap-based embedded subtitle tracks (crash, and missing display)"
  in README.md.
- Both bitmap *and* embedded text subtitles could silently fail to
  display at all — with no crash or error, just nothing shown — whenever
  a **negative** audio delay was configured (*Preferences ▸ Audio ▸
  Global audio delay*, or a per-file delay), since Vivace's delay-
  compensation routing re-dispatches frames through a second `QVideoSink`
  and a bug in Qt Multimedia wiped out any subtitle already attached to
  the frame during that re-dispatch. Same custom-built-Qt fix as above
  (same patch file).
- **macOS:** every menu Vivace fills in while running came up empty —
  *Video/Audio/Subtitles ▸ Track* showed only their `<empty>` placeholder
  (even for the video track that was visibly playing), and *Open ▸ Recent
  files*, *Open ▸ Favorites/TV/Radio*, *Browse ▸ Titles* and *Browse ▸
  Chapters* were blank the same way. Since Qt 6.8, Qt Quick Controls builds
  the menu bar as a real macOS menu, and Qt only carries a menu item's text
  across when the menu is first created — never for items added afterwards,
  which is how all of those menus are filled in. They reached macOS with no
  text at all and drew as blank rows. Qt also can't hide an item in a native
  menu, so the placeholder stayed on screen next to them. Both are handled
  now, and the menus stay where macOS users expect them, at the top of the
  screen. Playback itself was never affected: the tracks were read correctly
  all along, they just never reached the menu.
- **macOS:** Vivace showed up in Finder with the generic "unknown application"
  icon instead of its own, even though the icon looked right in the Dock once
  the app was running. The app bundle never carried an `.icns` file or named
  one in its `Info.plist`, which is where Finder looks; the icon Vivace sets at
  startup only reaches the running app. The bundle now carries a proper icon,
  generated during the build from the same artwork the other platforms use.
- **macOS:** the installed app identified itself to the system as
  `com.yourcompany.vivace`, a placeholder CMake/Qt bakes into `Info.plist`
  when a bundle doesn't name itself. It now uses `org.vivaceplayer.vivace`,
  matching the ID the macOS installer already used. Vivace's own settings
  were never stored under the placeholder and carry over untouched.
- **macOS:** the system menu read "About vivace"/"Hide vivace"/"Quit vivace"
  (lowercase), inconsistent with the app's own "Vivace" display name
  elsewhere. Finder's name for the app is unaffected.
- The menu bar's text could go nearly invisible on a system set to Dark
  mode (Windows/Linux; macOS's menu bar is a native `NSMenu` and was
  already unaffected, see the "Video/Audio/Subtitles ▸ Track" entry
  above). Its text color was fixed dark, which stopped matching the
  background once Qt's Fusion style started following the OS color
  scheme. It now follows the same live palette Fusion itself uses,
  so it stays correct in both light and dark. The menu/list selection
  highlight is also now a darker, less glaring color in Dark mode
  instead of reusing the same bright light-blue fill both modes had
  before. Toolbar, control bar and the playlist panel already have
  their own fixed-dark look independent of the system theme and were
  unaffected.
- Several dialogs (Bookmarks, Favorites editor, Media info, Enter URL,
  Toolbar editor, Find subtitles) and the Keyboard and mouse shortcuts
  page kept a fixed light-gray/white look regardless of Dark mode, so
  their list rows, table headers and (in Keyboard and mouse
  specifically) alternating row stripes could render bright and
  washed-out against the rest of a dark-themed window. All now follow
  the same live palette as the rest of the app. Error-message text
  (e.g. a failed Cast server, a missing OpenSubtitles API key) also
  switches to a brighter red in Dark mode, since the original dark red
  had poor contrast against a dark background.
- The always-visible scrollbar on *Preferences ▸ Keyboard and mouse*
  had a hard-to-see handle in Dark mode. It uses Qt's own default
  scrollbar look, which fades in briefly almost everywhere else in the
  app, so the low contrast was never noticeable elsewhere; here it's
  permanently on. It now gets its own lighter handle color in Dark mode.

## [0.2.0] — 2026-08-04

### Changed
- Saving a playlist now writes just the filename (instead of a full path)
  for any entry that lives in the same folder as the playlist file itself,
  so moving or copying a playlist together with its media to another
  folder, drive, or computer no longer breaks it. Entries in a different
  folder still store their full path as before.

### Fixed
- Dropping a file onto the main window from Explorer left keyboard focus
  on Explorer instead of Vivace, so the natural next move — a volume or
  speed shortcut — didn't reach the app. Vivace now claims keyboard focus
  right after a drop.
- Pressing Enter/Return in the playlist now plays the selected row —
  previously only Up/Down moved the selection, with no way to confirm it
  from the keyboard.
- The WSOLA/phase-vocoder pitch-compensation patch (`patches/
  qtmultimedia-wsola-pitch-compensation.patch`) failed to build Qt
  Multimedia's FFmpeg plugin on Linux, since the vendored SoundTouch
  library's exception-based error handling conflicted with the plugin
  module's `-fno-exceptions` policy there. SoundTouch's sources now
  auto-detect whether exceptions are enabled and fall back to its own
  assert-based mode when they aren't, fixing the Linux build (Windows
  is unaffected) — see "Audio speed/pitch compensation" in README.md.
- Saving/moving a cached YouTube video to a folder now overwrites a
  same-named file already there, instead of adding an Explorer-style
  " (2)" suffix — for a re-save of the same video, an accumulating pile of
  numbered duplicates wasn't the intended behavior.
- "Add to an existing playlist" / "Add to current playlist" (YouTube cache
  Save) no longer add a duplicate row when the video is already in that
  playlist and already sitting at the destination folder — matching a
  file already there is now recognized as "already added", not just
  "already overwritten".
- The Favorites/Radio cascading submenus (`Open ▸ Favorites`, `Open ▸ Radio`)
  could take an ever-growing amount of time to open, then stop opening at
  all, after repeatedly opening/canceling any file dialog while a video
  played — caused by the menu's dynamically-created items being left
  eligible for JavaScript garbage collection despite still being part of
  the menu.
- The seek slider's hover preview thumbnail was unreachable on a tablet,
  since touch has no hover phase at all — it now also shows while
  pressing/dragging the slider (touch or mouse), reflecting the exact
  position the handle is being dragged to.
- Error-type OSD messages (playback errors, YouTube/download failures, a
  folder with no DVD video, an unreadable shortcut file) now stay on
  screen for a fixed 20 seconds, instead of the user's regular (often much
  shorter) OSD duration setting — long error text needs more time to read
  than a routine status message like a volume or seek notification.
- Preferences ▸ Interface: moved "Gradient background for the toolbar and
  control bar" and "Use the system native file dialog" back from the
  *Text* subtab to *Interface*, alongside the other main-window/appearance
  settings they belong with.
- The remembered window position could point at empty space if a monitor
  was unplugged or the display layout changed since the last run, leaving
  the main window impossible to find. The remembered position is now only
  restored when it still lands on a currently connected screen; the
  remembered size is kept either way.
- The YouTube cache window's "Move or copy?" dialog now shows OK before
  Cancel (matching Windows convention), and its toolbar has a visible gap
  between the Save and Remove buttons' help marks so the two aren't
  mistaken for one control.
- Open ▸ File / Directory / Playlist now default to your Videos folder the
  very first time (before any folder has been remembered), instead of an
  arbitrary OS-chosen location; Open ▸ Directory also now remembers its
  own last-used folder like the other Open dialogs already did.
- The separate Playlist window (Preferences ▸ Playlist ▸ Playlist style =
  "Separate window") now remembers its position and size across restarts,
  with the same off-screen safety check as the main window: the remembered
  size is always restored, but the position falls back to a safe default
  if it no longer lands on a currently connected screen.
- The Playlist panel/window's header now shows the loaded playlist file's
  name (e.g. "Playlist: MyList (12)") instead of the generic "Playlist
  (12)" whenever the in-memory playlist corresponds to a saved `.m3u`/
  `.m3u8` file; it falls back to the generic label once plain media (a
  folder, a DVD, a single file/stream) replaces it. Fixed several places
  that could leave a stale playlist-file association behind after such a
  replacement — Open ▸ Directory, DVD title/menu playback, opening a
  single stream, and the "auto-add files from the same folder" case — so
  the header no longer keeps showing a previously loaded playlist's name.
- The in-app Help window (`F1`) was missing entire sections in every
  translated language except English and (partially) Japanese: the
  "Installing and updating yt-dlp" and "Installing Deno" sections on the
  Options help page, and a description of playlist row thumbnails on the
  View help page. Added the missing content, translated, to all 22
  previously-covered languages, and filled the one gap that remained in
  Japanese. Also fixed a pre-existing typo in the Ukrainian translation of
  the Preferences "Misc" tab label (a Cyrillic "и" where Ukrainian "і" was
  meant), found while cross-checking the new content against it.
- The Options help page never explained what the **ffmpeg location:**
  field (*Preferences ▸ Network ▸ YouTube ▸ Download & play*) is for or
  how to install ffmpeg itself, even though it's required to merge HD
  video and audio downloads. Added a new "Installing ffmpeg" section,
  covering Windows/macOS/Linux install options, to every translated
  language. Also fixed two pre-existing terminology mismatches found
  along the way, where the Hungarian and Catalan translations of
  "Streaming" mode in that page's Deno section used words that don't
  match what the Preferences dialog itself actually says.

### Added
- Linux prebuilt releases and the nightly build now get AV1 video
  playback and the improved (WSOLA/phase-vocoder) speed/pitch
  compensation, matching Windows — CI swaps in a patched, prebuilt Qt
  Multimedia FFmpeg plugin for Linux the same way it already did for
  Windows. See "AV1 support" and "Audio speed/pitch compensation" in
  README.md; macOS still uses stock Qt behavior for both.
- Playlist row thumbnails: each entry shows a thumbnail — a sibling
  "`<name>.jpg`" next to the media file if one exists, otherwise a frame
  grabbed automatically in the background and cached (as a small SQLite
  database, not one file per thumbnail) for reuse. A button at the top
  right of the playlist switches the row/thumbnail size (Small/Medium/
  Large); at Small and Medium, the selected row and the now-playing row
  each grow toward a larger preview — independently configurable at
  Preferences ▸ Playlist ▸ Misc, per row, to no enlargement, enlarge just
  that one row, or also taper its nearest neighbours toward it, Dock-style
  "wavy" style (the default for both). Thumbnails for a newly loaded
  playlist generate in playlist order (top to bottom) rather than in
  whatever order rows happen to become visible. The generated-thumbnail
  cache size is also configurable there (Maximum cached thumbnails,
  default 20,000).
- A **Save ▾** button in the YouTube cache window (alongside the existing
  Remove button), letting you keep a downloaded video permanently instead
  of leaving it to the cache's size-limited rotation: save it to a plain
  folder, a new playlist file, an existing playlist, or straight into the
  playlist currently loaded in Vivace. Every option relocates the file (and
  its thumbnail) out of the cache — or copies it, your choice — since a
  video left referenced only inside the cache can eventually be evicted.
  Adding to the currently loaded playlist updates it live, including in a
  separate (modeless) Playlist window, and auto-saves it if it's backed by
  a file.
- Automated yt-dlp setup and updates in Preferences ▸ Network ▸ YouTube,
  replacing the old Help ▸ "Install / Update YouTube support" menu item
  (removed): a new **Use managed yt-dlp** checkbox lets Vivace install and
  maintain its own copy of yt-dlp — with a manual **Install / Update
  yt-dlp…** button, and an **Update yt-dlp automatically** option (Never /
  every time yt-dlp runs / once a day / once a week) that runs yt-dlp's own
  self-update right before a YouTube URL is played. Turning the checkbox
  off instead points Vivace at a yt-dlp you manage yourself (e.g. via
  `pip`); Vivace never installs, updates, or auto-updates that copy. A
  failed automatic update is silently ignored and playback proceeds with
  whatever version is already installed.

## [0.1.2] — 2026-07-28

### Fixed
- The last video frame staying on screen forever after playback ended with
  a negative A/V delay set, instead of the window returning to the default
  "drop a file here" placeholder.
- Long OSD messages (e.g. a YouTube download failure) overflowing past the
  right edge of the main window instead of wrapping.
- Preferences pages taller than the window, making it easy to miss content
  below the fold: *Interface* is now split into *Interface* and *Text*
  subtabs (the latter absorbing the former standalone *High DPI* subtab),
  and *Playlist*'s "Remember the playlist between sessions" moved to the
  *Misc* subtab — both now fit without scrolling. *Keyboard and mouse ▸
  Keyboard shortcuts*' list keeps its scrollbar (needed, since the full
  shortcut list is long) but the scrollbar no longer auto-hides and no
  longer overlaps the row text.

### Added
- A **Deno path** field in *Preferences ▸ Network ▸ YouTube ▸ Download &
  play*, since yt-dlp itself now depends on an external Deno runtime for
  full-quality YouTube downloads and previously assumed it was already on
  PATH with no way to point at a different location.

## [0.1.1] — 2026-07-18 (updated 2026-07-19)

### Fixed
- Critical Windows issue where AV1 video hung and leaked memory instead of
  playing, caused by a hardware-decode fault in at least some GPU/driver
  combinations — AV1 now decodes through software `libdav1d` instead
  (requires a custom-built Qt; see the "AV1 support" section in README.md).
- Media files remaining locked and undeletable/unmovable in Explorer after
  playback stopped or finished.
- Unreadable Preferences text in Windows dark mode ([#1](https://github.com/Sportacandy/vivace/issues/1)).
- Audible vibrato/echo when playing above 1x speed, and audio splitting
  into "strips" with a buzz between them below 1x speed, with pitch
  compensation enabled — now uses a WSOLA algorithm (SoundTouch) for
  speed-up and the original phase-vocoder algorithm for slow-down, since
  each holds up better in the direction the other struggles with (requires
  a custom-built Qt; see "Audio speed/pitch compensation" in README.md).
- Stale "Vivace is not translated yet" text in the About dialog's
  Translations tab, left over from before any localization existed.
- Playback speed silently resetting to 1x when dragging the seek bar,
  instead of staying at the speed the user set (matches SMPlayer's
  behavior, which keeps the set speed across a seek).

### Added
- Linux and macOS release packaging (`.tar.gz` tarball / `.dmg`), alongside
  the existing Windows installer.
- GitHub Actions CI: cross-platform builds and automatic release
  publishing on version tags.
- The Windows (NSIS) installer now registers Vivace as a file-type option
  in Windows' Default Apps / "Open with" list right after installing,
  instead of only being discoverable via Preferences > File types.

## [0.1.0] — 2026-07-16

Initial public release of Vivace, a pure-Qt media player inspired by
SMPlayer: playback (mkv/mp4/mpeg2, seeking, embedded + external subtitles,
audio/subtitle track switching, speed control with pitch compensation), a
full SMPlayer-style menu layout, playlists, favorites, bookmarks, a video
equalizer, screenshots, unencrypted DVD playback (including interactive
menus), optional YouTube playback/download, OpenSubtitles search, casting
to a phone/tablet, OS media integration (Windows SMTC, Linux MPRIS2), and a
Windows installer.

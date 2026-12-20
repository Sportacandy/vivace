# Options

The **Options** menu holds preferences and interface configuration.

- **Preferences…** (`Ctrl+P`) — the main settings dialog: General, Interface,
  Subtitles, Keyboard and mouse, Playlist, Drives, TV, File types, Updates,
  Network and Advanced. Changes apply instantly; **Cancel** reverts them.
  - **General ▸ Video** sets the default **Deinterlace** mode (None / Yadif /
    Bwdif / Auto) for newly opened files — change it per file from *Video ▸
    Deinterlace* (None/Yadif/Bwdif only; Auto is not offered there, since it
    only makes sense as a default). **Auto** uses Bwdif but only on frames
    the file itself marks as interlaced, leaving progressive frames
    untouched.
  - **General ▸ Preferred audio and subtitles** sets the languages Vivace
    auto-selects among a file's embedded tracks. **Show subtitles by
    default** turns one on automatically when available; its sub-option
    **…but not if the audio is already in a preferred language** skips that
    automatic subtitle when its language matches the audio track that
    actually got selected — useful if you already understand the audio and
    don't want a same-language subtitle competing for attention.
    When a file has a bitmap subtitle track and a text subtitle track in
    the same language, for example an MP4 made from a TV recording,
    Vivace selects the bitmap track. The bitmap track keeps the position
    and color of the captions.
  - **Network** has OpenSubtitles, YouTube, Proxy and Cast tabs; **Proxy**
    configures an optional HTTP or SOCKS5 proxy applied application-wide
    (OpenSubtitles search, the update check, and — HTTP only — media
    playback and yt-dlp); **Cast** sets the fixed port *Play ▸ Cast ▸
    Smartphone/tablet* listens on. The OpenSubtitles account password and
    the proxy password are stored securely in your operating system's
    credential manager, not in Vivace's own settings.
- **Show icon in system tray** — keep Vivace reachable from the tray.
- **Toolbars**
  - **Toolbar** / **Control bar** — show or hide each bar.
  - **Edit main toolbar…** / **Edit control bar…** — choose which buttons
    appear and their order and icon size.
- **Status bar**
  - **Show status bar**, and what it displays: **Video info**, **Audio info**,
    **Format info**, **Bitrate info**, **Frame counter**, **Display total
    time**, **Display remaining time**, and **Show the current time with
    milliseconds**.

**Tip:** the overall layout (Basic / Mini / MPC) is chosen under
*Preferences ▸ Interface*.

## Installing and updating yt-dlp

*Preferences ▸ Network ▸ YouTube* has a **Use managed yt-dlp** checkbox that
controls how Vivace gets and maintains the `yt-dlp` program it uses to play
YouTube links:

- **On** (the default) — Vivace can install `yt-dlp` for you and keep it
  current. The **yt-dlp path:** field is fixed to Vivace's own copy and
  can't be edited directly; use the **Install / Update yt-dlp…** button
  (next to the checkbox) whenever you want to fetch the latest official
  release. The **Update yt-dlp automatically:** setting also becomes
  available, letting Vivace run this update on its own — **Never**, before
  **Every time yt-dlp runs**, or once a **day**/**week**. An automatic
  update runs right before a YouTube URL is actually resolved or downloaded,
  so the first play after it becomes due takes a little longer; if the
  update itself fails (e.g. no network), Vivace quietly proceeds with
  whatever version is already installed rather than blocking playback.
- **Off** — for a yt-dlp you manage yourself (e.g. installed via `pip` or
  your OS package manager). The **yt-dlp path:** field becomes editable so
  you can point it at that copy, and **Update yt-dlp automatically** is
  disabled — Vivace never installs or updates a yt-dlp it doesn't manage.
  The **Install / Update yt-dlp…** button is also disabled in this mode.

## Installing the YouTube PO token provider

Recent YouTube videos increasingly require a **PO (proof-of-origin) token**
just to play at all — a general playability requirement, independent of
cookies or being signed in. Without one, yt-dlp reports the video as
unavailable even for an ordinary, anonymous request. This applies to
**both** Streaming and Download & play modes, unlike cookies (download-only,
see below) or Deno (mainly a Download & play concern, see further below).

*Preferences ▸ Network ▸ YouTube* has an **Install PO token provider…**
button that sets up the community **"BgUtils POT Provider"** project: a
small yt-dlp plugin plus a script — run on demand via Deno, the same
program covered further below — that lets yt-dlp generate a token
automatically. Click it, wait for the short download-and-build process to
finish, and it's done; the button's label changes to **Reinstall / Update
PO token provider…** once installed, in case a later update is ever
needed.

**Keep in mind:**

- This needs a working Deno install (see "Installing Deno for YouTube
  downloads" below) — the button downloads and builds the provider's own
  script, which yt-dlp then runs through Deno whenever a video actually
  needs a token.
- Not every video needs a PO token, so playback can work fine without this
  installed — but if a video reports itself as unavailable when it plays
  fine elsewhere, this is worth installing.
- **On Android,** this is bundled with Vivace and set up automatically —
  there's nothing to install and no equivalent button; it just works.

## Cookies for YouTube downloads

The **Download & play** and **external tool** YouTube modes can act as if
you were signed in — needed for age-restricted, members-only, or otherwise
account-gated videos, and it's what unlocks full HD/4K downloads. Vivace
supports three ways to supply cookies (all under *Preferences ▸ Network ▸
YouTube*): **Get cookies from browser** on Windows/Linux/macOS, **Log in
to YouTube…** on Android, and manually exporting a `cookies.txt` file as
a fallback everywhere.

### Get cookies from browser (recommended on Windows/Linux/macOS)

The **Get cookies from browser:** combo box lists Firefox, Chrome, Edge,
Brave, Chromium, Opera, Safari, Vivaldi, and Whale. Pick your browser and
Vivace reads its cookies live, every time — nothing to export, nothing
that goes stale.

**Keep in mind:**

- YouTube shortened its own cookie lifetimes significantly, so a
  previously-exported `cookies.txt` file (see below) can go stale within
  days — this option avoids that entirely by reading the browser's own,
  always-current cookie store.
- **On Windows, only Firefox actually works here.** Chrome, Edge, and other
  Chromium-based browsers on Windows encrypt their cookies in a way tied to
  the browser's own binary ("App-Bound Encryption", Chrome 127+) — this
  blocks yt-dlp, and every other external tool, from reading them at all.
  It's a restriction on Chrome's side; yt-dlp's own developers can't work
  around it. Linux and macOS Chrome/Edge are unaffected by this and work
  normally.
- Selecting a browser here takes priority over the **Cookies file:** field
  below, when both are set.
- **Doesn't work at all on Android, and doesn't work for Chrome/Edge on
  Windows** — see **Log in to YouTube** below for both cases.

### Log in to YouTube (Android, and a Windows Chrome/Edge fallback)

*Preferences ▸ Network ▸ YouTube* has a **Log in to YouTube…** button
(next to the cookies file field) that opens a real sign-in page inside
Vivace itself — an embedded, OS-native WebView on Android, or a bundled
Chromium-based view (QtWebEngine) on Windows/Linux/macOS. Sign in with the
account whose access you want to use, then tap **Save cookies** — Vivace
reads the resulting session cookies and saves them as the active cookies
file automatically. Tap **Close** once done. On Android this is the only
way to get fresh cookies at all; on desktop it's mainly there for
Chrome/Edge on Windows, where **Get cookies from browser** above can't
read their cookies — either way, nothing to export, nothing to transfer
from another device by hand.

**Keep in mind:**

- Android has no equivalent of a live desktop-browser cookie store to
  read from at all (each app's storage is sandboxed from every other
  app's), which is why this works differently from the desktop **Get
  cookies from browser** option — signing in *inside* Vivace's own
  embedded browser is the practical substitute there.
- On desktop, this is a real, separate browser session Vivace itself
  controls — a genuinely heavier feature than **Get cookies from
  browser** (it bundles its own browser engine), so it's mainly worth
  using where that simpler option doesn't work, i.e. Chrome/Edge on
  Windows.
- YouTube changes the sign-in cookies of every open YouTube page from time
  to time. Each change makes the saved cookies stop working. For this
  reason, **Save cookies** first opens a YouTube page that runs no
  scripts, and then saves the cookies. **Close** also closes the YouTube
  page.
- Each **Log in to YouTube…** starts a new session, so you must sign in
  again every time. The cookies file from your last **Save cookies**
  continues to work until you save new cookies.
- The cookies file is a one-time snapshot taken the moment you tap **Save
  cookies** — Vivace never reopens the sign-in page or contacts YouTube
  on its own just to keep it fresh. From then on, every ordinary resolve/
  download YouTube video updates the file with whatever newer session
  cookies YouTube's own servers hand back during that request (the same
  way a browser's cookie jar quietly refreshes itself from normal
  browsing), so cookies from an account you use regularly tend to stay
  valid a long time. If YouTube ever starts asking you to sign in again
  (e.g. after a long period without using this feature), just repeat
  **Log in to YouTube…** once to save a fresh snapshot.

### Exporting cookies to a file (fallback on every platform)

The **Cookies file:** field expects a plain-text `cookies.txt` file in the
classic Netscape cookie-jar format (the same format yt-dlp's own
`--cookies` option reads) — use this when neither of the live options
above is available or working for you (e.g. **Log in to YouTube** isn't
available in your build of Vivace).

**To create one:**

1. Sign in to youtube.com in your everyday browser, using the account whose
   access you want to use.
2. Install a cookie-export browser extension that writes the Netscape
   format — for Chrome, Edge or Brave, search your browser's extension store
   for something like "Get cookies.txt"; for Firefox, search for
   "cookies.txt". Any extension that clearly states it exports the classic
   Netscape `cookies.txt` format will work.
3. With youtube.com open in a tab, use the extension to export cookies for
   that site, and save the result as a `.txt` file somewhere on disk.
4. In Vivace, open *Preferences ▸ Network ▸ YouTube* and use **Browse…** next
   to **Cookies file:** to select that file.

**On Android:** prefer **Log in to YouTube…** above instead — it needs no
export/transfer step at all. If you still want to do it this way, note that
Chrome for Android does not support browser extensions, so steps 2–3 above
can't be done on the device itself: export `cookies.txt` on a desktop or
laptop computer as described above, then transfer that file to your
Android device (e.g. via cloud storage, a USB cable, or email) before
using **Browse…** in step 4.

**Keep in mind:**

- A `cookies.txt` file is effectively a saved login session — anyone who has
  the file can act as your YouTube account until the cookies expire or you
  sign out. Store it somewhere private and don't share it.
- Cookies expire. If downloads that previously worked start failing, or fall
  back to a lower-quality/public result, export a fresh `cookies.txt` — or
  switch to **Get cookies from browser** above, if available, to avoid this
  entirely.

**Applies to both methods above:**

- Cookies are used only by the **download** path (Download & play / external
  tool). Vivace deliberately never sends cookies in **streaming** mode — a
  signed-in stream URL is bound to that session in a way Vivace's plain video
  player cannot open, so streaming stays anonymous even if cookies are
  configured either way.

## Installing ffmpeg for YouTube downloads

**Download & play** mode needs `ffmpeg` to merge the separate video and audio
streams yt-dlp downloads into one playable file — YouTube rarely offers HD as
a single combined stream, so a video track and an audio track are downloaded
separately and then merged. The **ffmpeg location:** field (*Preferences ▸
Network ▸ YouTube ▸ Download & play*) tells yt-dlp where to find it; leave it
empty to use `ffmpeg` from your system PATH instead.

**To install ffmpeg:**

1. **Windows** — the easiest option is a package manager:
   `winget install ffmpeg` (or `scoop install ffmpeg` / `choco install
   ffmpeg`). Alternatively, download a prebuilt archive from
   [gyan.dev](https://www.gyan.dev/ffmpeg/builds/) or
   [BtbN/FFmpeg-Builds](https://github.com/BtbN/FFmpeg-Builds) and unzip it
   somewhere.
2. **macOS** — `brew install ffmpeg` (Homebrew).
3. **Linux** — install it from your distribution's package manager, e.g.
   `sudo apt install ffmpeg` (Debian/Ubuntu), `sudo dnf install ffmpeg`
   (Fedora), or `sudo pacman -S ffmpeg` (Arch).
4. If you added ffmpeg to your system PATH, leave **ffmpeg location:** empty.
   Otherwise, paste the path to the *folder* containing the `ffmpeg`
   executable (not the executable itself) into that field.
5. Restart Vivace (or just retry a download) after installing.

**Keep in mind:**

- This is a dependency of **yt-dlp**, like Deno below — Vivace only ever runs
  it as an external process.
- **Streaming** mode never needs ffmpeg, since it plays a single
  already-combined stream; only **Download & play** does, because that mode
  fetches separate video and audio and merges them locally.
- If a download fails with a merge-related error, check the ffmpeg location
  first — it's the most common cause, besides a missing or outdated Deno.

## Installing Deno for YouTube downloads

yt-dlp itself — not just Vivace — uses a separate external JavaScript
runtime to solve challenges YouTube presents before handing out a video's
real download URL. Per yt-dlp's own documentation, running without one is
"deprecated" but does not outright fail: format availability is simply
reduced, and **severely so for a signed-in (cookie) request** — exactly
the kind of request **Download & play** mode makes to unlock HD,
members-only, and age-restricted videos. **Streaming** mode never sends
cookies (see "Cookies for YouTube downloads" above), so it isn't the
severe case and works fine without Deno in most cases. This is why the
**Deno path:** field lives under *Preferences ▸ Network ▸ YouTube ▸
Download & play*, not as a general YouTube setting. yt-dlp supports
several JS runtimes; Deno is the one it looks for by default.

**To install Deno:**

1. Follow the official installation instructions at
   [docs.deno.com](https://docs.deno.com/runtime/getting_started/installation/)
   for your operating system (an installer script, or a package manager like
   winget/scoop/Homebrew/apt, depending on platform).
2. Make sure the `deno` executable ends up on your system PATH — the
   installers above normally do this for you. On Windows, be sure to get
   `deno`, not `denort` (a different, related executable that won't work
   here).
3. If you'd rather not modify PATH, leave it where it is and instead paste
   its full path into **Deno path:** (*Preferences ▸ Network ▸ YouTube ▸
   Download & play*).
4. Restart Vivace (or just retry a download) after installing.

**Keep in mind:**

- This is a dependency of **yt-dlp**, not of Vivace directly — Vivace only
  ever runs yt-dlp as an external process and never invokes Deno itself.
- yt-dlp requires a reasonably recent Deno version (2.3.0 or later at the
  time of writing). If downloads still show reduced quality/format errors
  after installing, check `deno --version` and update it if it's older.
- This requirement comes from changes on YouTube's/yt-dlp's side, not from
  Vivace — the same **Deno path:** field exists for exactly this reason and
  needs no further configuration once Deno itself is installed and
  reachable.

## Bitmap subtitle smoothing

*Preferences ▸ Subtitles ▸ Bitmap subtitles* has a **Smoothing:** setting
(0–3, default 1) for subtitles that are rendered as images rather than
text — DVD subpicture, PGS, and DVB tracks. This covers both a real DVD
disc's own subtitles and an embedded subtitle track of the same kind in
an ordinary video file (e.g. an .mp4 with a `dvd_subtitle`-codec track).
These formats are pre-rendered bitmap images baked in at native,
standard-definition resolution when the source was authored — their
edges can look jagged once scaled up to a modern window size. Vivace can
apply a slight blur to soften those edges:

- **0** — off; shows the original subtitle bitmap exactly as authored.
- **1** (the default) — softens the roughest edges while keeping the text
  at essentially full brightness.
- **2** / **3** — progressively more blur.

This setting only affects bitmap-based subtitles — it has no effect on
Vivace's own external subtitle renderer (SRT/VTT/ASS) or on ordinary
text-based subtitle tracks, both of which are unrelated rendering paths.

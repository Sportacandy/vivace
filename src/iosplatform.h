/*  Vivace — a fast, pure-Qt media player.
    Copyright (C) 2026 Hironori Komaba
    SPDX-License-Identifier: GPL-3.0-or-later

    iOS calls that Qt has no API for. The implementation is Objective-C++
    (iosplatform.mm) and is compiled only for iOS.
*/

#ifndef IOSPLATFORM_H
#define IOSPLATFORM_H

namespace IosPlatform {

// Sets the audio session category to Playback, so that audio plays when the
// Ring/Silent switch is set to silent, as in other media players. Call once
// at startup, before playback starts.
void configureAudioSession();

// Turns the idle timer of the app off (true) or on (false). While it is off,
// iOS does not dim the screen or lock the device.
void setIdleTimerDisabled(bool disabled);

} // namespace IosPlatform

#endif // IOSPLATFORM_H

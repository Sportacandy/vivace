/*  Vivace — a fast, pure-Qt media player.
    Copyright (C) 2026 Hironori Komaba
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#include "iosplatform.h"

#import <AVFoundation/AVFoundation.h>
#import <UIKit/UIKit.h>

#include <QtGlobal>

namespace IosPlatform {

void configureAudioSession()
{
    AVAudioSession *session = [AVAudioSession sharedInstance];
    NSError *error = nil;
    if (![session setCategory:AVAudioSessionCategoryPlayback
                         mode:AVAudioSessionModeMoviePlayback
                      options:0
                        error:&error]) {
        qWarning("Could not set the audio session category: %s",
                 error.localizedDescription.UTF8String);
    }
}

void setIdleTimerDisabled(bool disabled)
{
    // UIApplication may only be used on the main thread; ScreenSaver lives
    // on the GUI thread, which is the main thread on iOS.
    [UIApplication sharedApplication].idleTimerDisabled = disabled ? YES : NO;
}

} // namespace IosPlatform

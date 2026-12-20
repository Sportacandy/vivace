/*  Vivace — a fast, pure-Qt media player.
    Copyright (C) 2026 Hironori Komaba
    SPDX-License-Identifier: GPL-3.0-or-later

    Facts about a local media file that Qt Multimedia does not report.
    QMediaPlayer::subtitleTracks() gives the language of a subtitle track
    but not its codec, so Vivace reads the container itself to tell bitmap
    subtitles (DVD, PGS, DVB) from text subtitles.
*/

#ifndef MEDIACONTAINER_H
#define MEDIACONTAINER_H

#include <QList>
#include <QString>

namespace MediaContainer {

// One entry for each subtitle stream that FFmpeg (and so Qt's FFmpeg
// backend) reports for the file, in the same order as
// QMediaPlayer::subtitleTracks(). An entry is true for a bitmap subtitle
// track. The list is empty when the file is not MP4/MOV or Matroska/WebM,
// or cannot be read.
QList<bool> subtitleTrackBitmapFlags(const QString &filePath);

} // namespace MediaContainer

#endif // MEDIACONTAINER_H

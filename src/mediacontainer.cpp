/*  Vivace — a fast, pure-Qt media player.
    Copyright (C) 2026 Hironori Komaba
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#include "mediacontainer.h"
#include "containerio_p.h"

#include <QFile>
#include <QFileInfo>
#include <QSet>

namespace {

using namespace ContainerIO;

// ---- MP4 / MOV --------------------------------------------------------------
//
// The rules follow FFmpeg's mov demuxer (libavformat/mov.c, n7.1), because
// the order of QMediaPlayer::subtitleTracks() is the order of FFmpeg's
// subtitle streams:
// - A track is a subtitle stream when its handler is 'subp' or 'clcp', or
//   when its sample entry is a text type ('text', 'tx3g', 'c608', TTML).
// - A track that a 'tref'/'chap' box refers to is a QuickTime chapter
//   track. Unless it is a video track, FFmpeg makes it a data stream.
// - An 'mp4s' sample entry whose 'esds' has the object type 0xE0 is
//   dvd_subtitle (bitmap). This is how FFmpeg and MP4Box store DVD
//   subtitles in MP4.

quint32 trackId(QFile &f, const Box &trak)
{
    Box tkhd;
    if (!findBox(f, trak.contentStart, trak.contentEnd, fourcc('t', 'k', 'h', 'd'), tkhd))
        return 0;
    const QByteArray d = boxData(f, tkhd);
    if (d.size() < 8)
        return 0;
    const int idOff = 4 + (uchar(d[0]) == 1 ? 16 : 8);
    if (idOff + 4 > d.size())
        return 0;
    return beU32(reinterpret_cast<const uchar *>(d.constData()) + idOff);
}

// Reads an MPEG-4 descriptor header (tag and variable-length size) at *pos.
bool readDescriptor(const QByteArray &d, int &pos, quint8 &tag, int &size)
{
    if (pos >= d.size())
        return false;
    tag = quint8(d[pos++]);
    size = 0;
    for (int i = 0; i < 4; ++i) {
        if (pos >= d.size())
            return false;
        const quint8 b = quint8(d[pos++]);
        size = (size << 7) | (b & 0x7F);
        if (!(b & 0x80))
            return true;
    }
    return true;
}

// The objectTypeIndication of an 'esds' box, or -1.
int esdsObjectType(QFile &f, const Box &esds)
{
    const QByteArray d = boxData(f, esds);
    int pos = 4; // version and flags
    quint8 tag = 0;
    int size = 0;
    if (!readDescriptor(d, pos, tag, size) || tag != 0x03) // ES_Descriptor
        return -1;
    if (pos + 3 > d.size())
        return -1;
    const quint8 flags = quint8(d[pos + 2]);
    pos += 3; // ES_ID, flags
    if (flags & 0x80) // streamDependenceFlag
        pos += 2;
    if (flags & 0x40) { // URL_Flag
        if (pos >= d.size())
            return -1;
        pos += 1 + quint8(d[pos]);
    }
    if (flags & 0x20) // OCRstreamFlag
        pos += 2;
    if (!readDescriptor(d, pos, tag, size) || tag != 0x04) // DecoderConfigDescriptor
        return -1;
    if (pos >= d.size())
        return -1;
    return quint8(d[pos]);
}

QList<bool> parseMp4(QFile &f)
{
    QList<bool> result;
    const qint64 fileEnd = f.size();

    Box moov;
    if (!findBox(f, 0, fileEnd, fourcc('m', 'o', 'o', 'v'), moov))
        return result;
    const QList<Box> traks =
        childBoxesOfType(f, moov.contentStart, moov.contentEnd, fourcc('t', 'r', 'a', 'k'));

    QSet<quint32> chapterIds;
    for (const Box &trak : traks) {
        Box tref, chap;
        if (findBox(f, trak.contentStart, trak.contentEnd, fourcc('t', 'r', 'e', 'f'), tref)
            && findBox(f, tref.contentStart, tref.contentEnd, fourcc('c', 'h', 'a', 'p'), chap)) {
            const QByteArray d = boxData(f, chap);
            const auto *p = reinterpret_cast<const uchar *>(d.constData());
            for (int i = 0; i + 4 <= d.size(); i += 4)
                chapterIds.insert(beU32(p + i));
        }
    }

    for (const Box &trak : traks) {
        Box mdia, hdlr, minf, stbl, stsd;
        if (!findBox(f, trak.contentStart, trak.contentEnd, fourcc('m', 'd', 'i', 'a'), mdia))
            continue;
        quint32 handler = 0;
        if (findBox(f, mdia.contentStart, mdia.contentEnd, fourcc('h', 'd', 'l', 'r'), hdlr)) {
            const QByteArray d = boxData(f, hdlr);
            if (d.size() >= 12)
                handler = beU32(reinterpret_cast<const uchar *>(d.constData()) + 8);
        }
        if (handler == fourcc('v', 'i', 'd', 'e') || handler == fourcc('s', 'o', 'u', 'n'))
            continue;

        quint32 format = 0;
        Box entry;
        bool haveEntry = false;
        if (findBox(f, mdia.contentStart, mdia.contentEnd, fourcc('m', 'i', 'n', 'f'), minf)
            && findBox(f, minf.contentStart, minf.contentEnd, fourcc('s', 't', 'b', 'l'), stbl)
            && findBox(f, stbl.contentStart, stbl.contentEnd, fourcc('s', 't', 's', 'd'), stsd)) {
            qint64 pos = stsd.contentStart + 8; // version, flags, entry_count
            haveEntry = nextBox(f, pos, stsd.contentEnd, entry);
            if (haveEntry)
                format = entry.type;
        }

        const bool subtitleHandler =
            handler == fourcc('s', 'u', 'b', 'p') || handler == fourcc('c', 'l', 'c', 'p');
        const bool textFormat = format == fourcc('t', 'e', 'x', 't')
            || format == fourcc('t', 'x', '3', 'g') || format == fourcc('c', '6', '0', '8')
            || format == fourcc('s', 't', 'p', 'p') || format == fourcc('d', 'f', 'x', 'p');
        if (!subtitleHandler && !textFormat)
            continue;
        if (chapterIds.contains(trackId(f, trak)))
            continue;

        bool bitmap = false;
        if (haveEntry && format == fourcc('m', 'p', '4', 's')) {
            // Sample entry: 6 reserved bytes and a data reference index, then boxes.
            Box esds;
            if (findBox(f, entry.contentStart + 8, entry.contentEnd,
                        fourcc('e', 's', 'd', 's'), esds)) {
                bitmap = esdsObjectType(f, esds) == 0xE0;
            }
        }
        result.append(bitmap);
    }
    return result;
}

// ---- Matroska / WebM ----------------------------------------------------------
//
// The rules follow FFmpeg's Matroska demuxer (libavformat/matroskadec.c,
// n7.1): a subtitle track (TrackType 0x11) becomes a subtitle stream when
// its CodecID starts with 'S' or 'D'. The bitmap CodecIDs are S_VOBSUB,
// S_HDMV/PGS and S_DVBSUB. S_ARIBSUB is not counted as bitmap: only the
// desktop Qt kits can decode ARIB captions.

enum EbmlId : quint32 {
    IdSegment = 0x18538067,
    IdTracks = 0x1654AE6B,
    IdTrackEntry = 0xAE,
    IdTrackType = 0x83,
    IdCodecId = 0x86,
};

constexpr quint64 TrackTypeSubtitle = 0x11;

QList<bool> parseMatroska(QFile &f)
{
    QList<bool> result;
    const qint64 fileEnd = f.size();

    qint64 segmentStart = -1, segmentEnd = -1;
    forEachElement(f, 0, fileEnd, [&](quint32 id, qint64 dataStart, qint64 size) {
        if (id == IdSegment && segmentStart < 0) {
            segmentStart = dataStart;
            segmentEnd = dataStart + size;
        }
    });
    if (segmentStart < 0)
        return result;

    qint64 tracksStart = -1, tracksEnd = -1;
    forEachElement(f, segmentStart, segmentEnd,
                   [&](quint32 id, qint64 dataStart, qint64 size) {
                       if (id == IdTracks && tracksStart < 0) {
                           tracksStart = dataStart;
                           tracksEnd = dataStart + size;
                       }
                   });
    if (tracksStart < 0)
        return result;

    forEachElement(f, tracksStart, tracksEnd, [&](quint32 id, qint64 dataStart, qint64 size) {
        if (id != IdTrackEntry)
            return;
        quint64 type = 0;
        QByteArray codec;
        forEachElement(f, dataStart, dataStart + size,
                       [&](quint32 tid, qint64 ts, qint64 tl) {
                           if (tid == IdTrackType) {
                               f.seek(ts);
                               type = readUInt(f, tl);
                           } else if (tid == IdCodecId) {
                               f.seek(ts);
                               codec = f.read(tl);
                           }
                       });
        if (type != TrackTypeSubtitle || codec.isEmpty()
            || (codec[0] != 'S' && codec[0] != 'D'))
            return;
        result.append(codec.startsWith("S_VOBSUB") || codec.startsWith("S_HDMV/PGS")
                      || codec.startsWith("S_DVBSUB"));
    });
    return result;
}

} // namespace

namespace MediaContainer {

QList<bool> subtitleTrackBitmapFlags(const QString &filePath)
{
    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly))
        return {};

    uchar head[12] = {0};
    const qint64 got = f.read(reinterpret_cast<char *>(head), 12);
    const bool isMatroska = got >= 4 && head[0] == 0x1A && head[1] == 0x45
            && head[2] == 0xDF && head[3] == 0xA3;
    bool isMp4 = got >= 8 && head[4] == 'f' && head[5] == 't'
            && head[6] == 'y' && head[7] == 'p';
    if (!isMatroska && !isMp4) {
        const QString ext = QFileInfo(filePath).suffix().toLower();
        isMp4 = ext == "mp4" || ext == "m4v" || ext == "mov";
    }

    if (isMatroska)
        return parseMatroska(f);
    if (isMp4)
        return parseMp4(f);
    return {};
}

} // namespace MediaContainer

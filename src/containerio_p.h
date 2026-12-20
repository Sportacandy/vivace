/*  Vivace — a fast, pure-Qt media player.
    Copyright (C) 2026 Hironori Komaba
    SPDX-License-Identifier: GPL-3.0-or-later

    Low-level readers for ISO base media (MP4/MOV) boxes and Matroska/WebM
    EBML elements. Shared by the chapter parser and the media container
    probe. Internal header: not part of any public interface.
*/

#ifndef CONTAINERIO_P_H
#define CONTAINERIO_P_H

#include <QByteArray>
#include <QFile>
#include <QList>

namespace ContainerIO {

// ---- MP4 / MOV (ISO base media) boxes ---------------------------------------

constexpr quint32 fourcc(char a, char b, char c, char d)
{
    return (quint32(quint8(a)) << 24) | (quint32(quint8(b)) << 16)
           | (quint32(quint8(c)) << 8) | quint32(quint8(d));
}

inline quint32 beU32(const uchar *p) { return (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }
inline quint64 beU64(const uchar *p)
{
    return (quint64(beU32(p)) << 32) | beU32(p + 4);
}

struct Box {
    quint32 type = 0;
    qint64 contentStart = 0;
    qint64 contentEnd = 0;
};

// Reads the box header at *pos within [pos, end) and advances pos past the box.
inline bool nextBox(QFile &f, qint64 &pos, qint64 end, Box &box)
{
    if (pos + 8 > end || !f.seek(pos))
        return false;
    uchar hdr[8];
    if (f.read(reinterpret_cast<char *>(hdr), 8) != 8)
        return false;
    quint64 size = beU32(hdr);
    qint64 headerSize = 8;
    if (size == 1) {
        uchar big[8];
        if (f.read(reinterpret_cast<char *>(big), 8) != 8)
            return false;
        size = beU64(big);
        headerSize = 16;
    } else if (size == 0) {
        size = quint64(end - pos); // extends to the end of the container
    }
    if (size < quint64(headerSize) || pos + qint64(size) > end)
        return false;
    box.type = beU32(hdr + 4);
    box.contentStart = pos + headerSize;
    box.contentEnd = pos + qint64(size);
    pos = box.contentEnd;
    return true;
}

inline bool findBox(QFile &f, qint64 start, qint64 end, quint32 type, Box &out)
{
    qint64 pos = start;
    Box box;
    while (nextBox(f, pos, end, box)) {
        if (box.type == type) {
            out = box;
            return true;
        }
    }
    return false;
}

inline QList<Box> childBoxesOfType(QFile &f, qint64 start, qint64 end, quint32 type)
{
    QList<Box> out;
    qint64 pos = start;
    Box box;
    while (nextBox(f, pos, end, box))
        if (box.type == type)
            out.append(box);
    return out;
}

inline QByteArray boxData(QFile &f, const Box &box)
{
    if (!f.seek(box.contentStart))
        return {};
    return f.read(box.contentEnd - box.contentStart);
}

// ---- Matroska / WebM (EBML) elements ----------------------------------------

// Byte length of a VINT from its first byte (leading-zero count + 1).
inline int vintLength(quint8 first)
{
    for (int i = 0; i < 8; ++i)
        if (first & (0x80 >> i))
            return i + 1;
    return 0;
}

// Reads an EBML element ID (marker bits kept, as Matroska IDs include them).
inline quint32 readId(QFile &f, int &len)
{
    uchar first;
    if (f.read(reinterpret_cast<char *>(&first), 1) != 1) {
        len = 0;
        return 0;
    }
    len = vintLength(first);
    if (len == 0 || len > 4) {
        len = 0;
        return 0;
    }
    quint32 id = first;
    for (int i = 1; i < len; ++i) {
        uchar b;
        if (f.read(reinterpret_cast<char *>(&b), 1) != 1) {
            len = 0;
            return 0;
        }
        id = (id << 8) | b;
    }
    return id;
}

// Reads an EBML size (marker bits cleared). Returns -1 on error; for the
// (rare, streaming-only) unknown size it returns a value large enough to run
// to the parent's end.
inline qint64 readSize(QFile &f, qint64 parentEnd)
{
    uchar first;
    if (f.read(reinterpret_cast<char *>(&first), 1) != 1)
        return -1;
    const int len = vintLength(first);
    if (len == 0)
        return -1;
    quint64 value = first & (0xFF >> len);
    quint64 unknown = (quint64(1) << (7 * len)) - 1; // all data bits set
    for (int i = 1; i < len; ++i) {
        uchar b;
        if (f.read(reinterpret_cast<char *>(&b), 1) != 1)
            return -1;
        value = (value << 8) | b;
    }
    if (value == unknown)
        return parentEnd - f.pos();
    return qint64(value);
}

inline quint64 readUInt(QFile &f, qint64 size)
{
    quint64 value = 0;
    for (qint64 i = 0; i < size && i < 8; ++i) {
        uchar b;
        if (f.read(reinterpret_cast<char *>(&b), 1) != 1)
            break;
        value = (value << 8) | b;
    }
    return value;
}

// Iterates the direct children of [start, end), calling fn(id, dataStart, size)
// for each. fn returns the position to continue from (normally dataStart+size).
template <typename Fn>
inline void forEachElement(QFile &f, qint64 start, qint64 end, Fn fn)
{
    qint64 pos = start;
    while (pos < end) {
        if (!f.seek(pos))
            return;
        int idLen = 0;
        const quint32 id = readId(f, idLen);
        if (idLen == 0)
            return;
        const qint64 size = readSize(f, end);
        if (size < 0)
            return;
        const qint64 dataStart = f.pos();
        if (dataStart + size > end)
            return;
        fn(id, dataStart, size);
        pos = dataStart + size;
    }
}

} // namespace ContainerIO

#endif // CONTAINERIO_P_H

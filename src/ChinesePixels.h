#ifndef CHINESE_PIXELS_H
#define CHINESE_PIXELS_H

#include <algorithm>
#include <cstdint>
#include "ChineseGameText.h"

struct PixelGlyph {
    unsigned code;
    int width;
    std::uint16_t rows[12];
};

#include "ChinesePixelGlyphs.inc"

inline const PixelGlyph *FindChinesePixelGlyph(unsigned code)
{
    const PixelGlyph *end = chinesePixels + sizeof(chinesePixels)/sizeof(chinesePixels[0]);
    const PixelGlyph *glyph = std::lower_bound(chinesePixels, end, code,
        [](const PixelGlyph &entry, unsigned value) { return entry.code < value; });
    return glyph != end && glyph->code == code ? glyph : nullptr;
}

inline bool ChinesePixelOn(const PixelGlyph &glyph, int x, int y, int size)
{
    const int left = x*12, top = y*12;
    const int right = left+12, bottom = top+12;
    int coverage = 0;
    for (int row = top/size; row <= (bottom-1)/size; ++row)
    {
        const int vertical = std::min(bottom, (row+1)*size) - std::max(top, row*size);
        for (int column = left/size; column <= (right-1)/size; ++column)
            if (glyph.rows[row] & (1u << column))
                coverage += vertical * (std::min(right, (column+1)*size) -
                                        std::max(left, column*size));
    }
    return coverage >= 58;
}

inline unsigned NextPixelCodepoint(const char *&text)
{
    unsigned code = (unsigned char)*text++;
    if (code < 128) return code;
    int tail;
    if ((code & 0xe0) == 0xc0) { code &= 0x1f; tail = 1; }
    else if ((code & 0xf0) == 0xe0) { code &= 0x0f; tail = 2; }
    else if ((code & 0xf8) == 0xf0) { code &= 7; tail = 3; }
    else return '?';
    while (tail-- > 0) {
        const unsigned byte = (unsigned char)*text;
        if ((byte & 0xc0) != 0x80) return '?';
        ++text;
        code = (code << 6) | (byte & 0x3f);
    }
    return code;
}

unsigned GraphicPixel(const unsigned char *bitmap, int stride, int x, int y);
void DrawChineseGraphicLabel(unsigned char *bitmap, int stride, int x, int y, int width,
                             int height, const char *key, int size, unsigned ink,
                             unsigned oldColours, unsigned background, bool letters = true);

void DrawChinesePixelBlock(unsigned char *bitmap, int stride, int x, int y, int width,
                            int height, const char *text, int size, unsigned ink,
                            int highlight = -1);

void PrepareChineseGraphicLabel(ChineseGameText id, unsigned char *bitmap, int stride,
                                int originX, int originY, int x, int y, int width, int height,
                                const char *key, int size, unsigned ink, unsigned rgb,
                                unsigned oldColours, unsigned background);
#endif

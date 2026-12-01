#define STB_TRUETYPE_IMPLEMENTATION
#include "imstb_truetype.h"
#include <algorithm>
#include <cstdio>
#include <cmath>
#include <fstream>
#include <iterator>
#include <set>
#include <vector>

int main(int argc, char **argv)
{
    if (argc != 3) return 1;
    std::ifstream fontFile(argv[1], std::ios::binary), codepoints(argv[2]);
    std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(fontFile)), {});
    if (bytes.empty() || !codepoints) return 2;
    stbtt_fontinfo font;
    if (!stbtt_InitFont(&font, bytes.data(), 0)) return 3;
    std::set<int> codes;
    for (int cp = 32; cp < 127; ++cp) codes.insert(cp);
    int cp;
    while (codepoints >> cp) codes.insert(cp);
    const int size = 12;
    const float scale = stbtt_ScaleForMappingEmToPixels(&font, size);
    puts("// Monochrome 12px glyphs rasterized from Noto Sans CJK SC, SIL Open Font License 1.1.");
    puts("static const PixelGlyph chinesePixels[] = {");
    for (int code : codes) {
        int w, h, xs, ys;
        unsigned char *bits = stbtt_GetCodepointBitmap(&font, scale, scale, code, &w, &h, &xs, &ys);
        if (!bits && code != ' ') return 4;
        int advance, bearing;
        stbtt_GetCodepointHMetrics(&font, code, &advance, &bearing);
        const int width = std::max(1, std::min(size, int(std::round(advance*scale))));
        printf("  {0x%04x, %d, {", code, width);
        constexpr int baseline = 10;
        for (int y = 0; y < size; ++y) {
            int mask = 0;
            for (int x = 0; x < width; ++x) {
                const int srcY = y - (baseline+ys);
                const int srcX = x-xs;
                if (bits && srcY >= 0 && srcY < h && srcX >= 0 && srcX < w &&
                    bits[srcY*w+srcX] >= 103) mask |= 1 << x;
            }
            printf("%s0x%03x", y ? "," : "", mask);
        }
        puts("}},");
        stbtt_FreeBitmap(bits, NULL);
    }
    puts("};");
}

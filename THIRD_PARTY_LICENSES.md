# Third-Party Licenses & Copyright Notice

This repository contains Simplified Chinese localization work built on top of **CSBwin Plus**. Please read the licensing and copyright status of each component carefully.

## 1. Original Game & CSBwin Engine (`COPYING`)
- **Dungeon Master** and **Chaos Strikes Back** artwork, names, game data, and designs remain the intellectual property of **Software Heaven, Inc. (FTL Games)**.
- **CSBwin** (by Paul R. Stevens) and **[CSBwin Plus](https://github.com/codebrewster/CSBwin-Plus)** (by codebrewster, base commit `1ca94b71fc0f3a31f7d65db2075af4b3deafb0e5`) are **NOT** released under GPL, MIT, or another OSI open-source license; they are distributed under Paul R. Stevens' informal non-commercial notice ("use it as you please, do not sell it; game data files are not included and must be obtained separately").
- See [COPYING](COPYING) and [licenses/CSBwin-Plus-COPYING.txt](licenses/CSBwin-Plus-COPYING.txt) for the full notice.
- No copyrighted original game data files (`dungeon.dat`, `graphics.dat`, etc.) are distributed in this repository or its Release archives.

## 2. Noto Sans CJK SC (Font)
- Used in the Windows Release package (`fonts/NotoSansCJKsc.otf`) and rasterized for embedded 12px pixel glyphs (`src/ChinesePixelGlyphs.inc`, `src/ChineseMapBarGlyphs.inc`).
- Licensed under the **SIL Open Font License 1.1**.
- See [licenses/OFL-NotoSansCJK.txt](licenses/OFL-NotoSansCJK.txt).

## 3. SDL2
- Included in the Windows Release package (`SDL2.dll`).
- Licensed under the **zlib License**.
- See [licenses/SDL2.txt](licenses/SDL2.txt).

## 4. MinGW-w64 / GCC Runtime Libraries
- Included in the Windows Release package (`libgcc_s_seh-1.dll`, `libstdc++-6.dll`, `libwinpthread-1.dll`).
- GCC runtime libraries are licensed under **GPLv3 with GCC Runtime Library Exception 3.1**; `winpthreads` is licensed under its MIT/BSD-style license.
- See [licenses/COPYING3](licenses/COPYING3), [licenses/COPYING.RUNTIME](licenses/COPYING.RUNTIME), and [licenses/winpthread.txt](licenses/winpthread.txt).

## 5. Embedded Third-Party Libraries (in `src/`)
- **Dear ImGui** (`src/imgui/`): MIT License
- **miniz** (`src/miniz/`): MIT License
- **tinyfiledialogs** (`src/tinyfiledialogs/`): zlib License
- **SDL_sound** (`src/sdl_sound/`): LGPL / zlib (see file headers)

## 6. Simplified Chinese Localization Assets
- The Simplified Chinese translation catalogs (`locale/zh-CN.po`, `localization/*.tsv`) and helper scripts (`localization/*.py`, `localization/generate_pixel_glyphs.cpp`) are contributed for non-commercial community preservation and fan localization use, subject to the upstream CSBwin copyright notice above.

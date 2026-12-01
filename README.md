# 《地下城主》（Dungeon Master）CSBwin Plus 简体中文汉化版

[![Release](https://img.shields.io/github/v/release/worldwordsziv-a11y/dm1-csbwin-plus-zh?style=flat-square)](https://github.com/worldwordsziv-a11y/dm1-csbwin-plus-zh/releases)
[![Upstream](https://img.shields.io/badge/upstream-CSBwin--Plus-blue?style=flat-square)](https://github.com/codebrewster/CSBwin-Plus)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey?style=flat-square)](#安装与游玩)

> 经典地牢探索 RPG **《地下城主》（*Dungeon Master*, 1987）** 的简体中文汉化项目，基于 [CSBwin Plus](https://github.com/codebrewster/CSBwin-Plus) 现代增强引擎（内置实时自动地图、队伍统计与 DPI 高清渲染）。
>
> 🔗 同系列作品：**《地下城主 2：骷髅堡传奇》简体中文汉化项目** → [dm2-skullwin-zh](https://github.com/worldwordsziv-a11y/dm2-skullwin-zh)

---

## ⚠️ 版权说明（请先阅读）

出于版权合规要求，本仓库及 Release 补丁包**不包含任何原版《地下城主》受版权保护的游戏数据文件**（如 `dungeon.dat`、`graphics.dat` 等）。  
玩家需使用自己合法拥有的原版《地下城主》数据文件配合本补丁运行。

引擎上游 [CSBwin Plus](https://github.com/codebrewster/CSBwin-Plus) 并非 GPL/MIT 开源协议，而是沿用 Paul R. Stevens 的原始非商业分发声明，详见 [COPYING](COPYING) 与 [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md)。

---

## ✨ 汉化亮点

- **全量文本汉化（1,614 / 1,614 条，100%）**：覆盖主菜单、地牢入口、镜中选人、墙文铭刻、卷轴、全部物品与武器动作、角色名与头衔、系统提示、存档对话框、实时地图工具栏及队伍统计全页面。
- **高清思源黑体渲染**：集成 [Noto Sans CJK SC](licenses/OFL-NotoSansCJK.txt)（SIL OFL 1.1）与定制 12px 像素点阵字库，在入口、选人按钮、卷轴、近处墙文、存档槽与统计界面清晰锐利，支持 Windows 按显示器 DPI 感知。
- **现代增强特性全汉化**：完整支持 CSBwin Plus 广受好评的**实时自动地图**与**队伍统计（含雷达图与中文 HTML 导出）**，兼顾原汁原味玩法与现代便利体验。
- **经典施法符文保留原拼写**：`OH IR RA`、`DES IR SAR` 等全部魔法符文组合保留英文拼写，方便直接对照经典咒语表施法。
- **渲染与界面细节打磨**：卷轴文字随纸面定位并在关闭或移走后自动清除；暂停及切换宝箱面板时正确清理底层文字；存档槽支持中文显示且底层存档文件名与原版保持兼容。

---

## 📸 实机截图

| 主菜单 | 地牢入口（高清字体） |
| :---: | :---: |
| ![主菜单](docs/screenshots/01_main_menu.png) | ![地牢入口](docs/screenshots/02_entrance.png) |

| 镜中招募勇士 | 卷轴与符文 |
| :---: | :---: |
| ![镜中招募勇士](docs/screenshots/03_champion.png) | ![卷轴与符文](docs/screenshots/04_scroll.png) |

| 角色信息与战斗动作 | 实时自动地图 |
| :---: | :---: |
| ![角色信息与战斗动作](docs/screenshots/05_character_combat.png) | ![实时自动地图](docs/screenshots/06_automap.png) |

| 战斗统计分析 | 地牢探索进度与雷达图 |
| :---: | :---: |
| ![战斗统计分析](docs/screenshots/07_statistics_combat.png) | ![地牢探索进度与雷达图](docs/screenshots/08_statistics_profile.png) |

---

## 🚀 安装与游玩

1. 前往 [**Releases 页面**](https://github.com/worldwordsziv-a11y/dm1-csbwin-plus-zh/releases) 下载最新版 `DM1-CSBwin-Plus-ZH-Patch-v1.0.zip` 并解压到独立的新文件夹。
2. 从您自己的原版《地下城主》游戏目录（如 DM Encyclopedia Windows CSBwin 包等）中，复制以下两个原版数据文件到解压后的目录：
   - `dungeon.dat`
   - `graphics.dat`
   - *（可选：如有原版 `config.txt` 也可一并放入）*
3. 双击 `Start-ZH.cmd` 即可启动简体中文版（也可以直接把原版游戏文件夹拖放到 `Start-ZH.cmd` 图标上自动复制并启动）。
4. 启动后点击 **「进入地牢」** → 在地牢入口点击 **「进入」** 即可开始冒险。

### 实时地图与统计使用提示

- **实时自动地图**：进入地牢后，点击顶部菜单 **「选项 → 地图」** 打开独立地图窗口。
  - **「跟随」** 可自动随队伍切换楼层；鼠标中键居中，滚轮缩放，顶部左右箭头手动翻层。
  - 开启 **「迷雾」** 与 **「已见」** 可边探索边自动绘制地图。
  - 探索记录会保存在同目录对应的 `.map` 文件中，备份或迁移存档时请一并复制。
- **队伍统计**：支持按全程 / 按楼层查看总览、战斗、魔法、生存、食物与物品、探索、怪物、经验、纪录、进度、勇士 11 个维度的统计数据，并支持导出简体中文 HTML 战报。

---

## 📁 仓库结构

```text
dm1-csbwin-plus-zh/
├── src/                        # 基于 CSBwin Plus 的完整 C/C++ 引擎源码（含中文渲染与字库）
├── locale/
│   ├── orig.po                 # 英文原始键表（1,614 条）
│   └── zh-CN.po                # 简体中文完整译文表（1,614 条，100% 覆盖）
├── localization/               # 汉化辅助 TSV 译表、点阵字库生成器与打包工具
│   ├── generate_pixel_glyphs.cpp
│   ├── build_plus_catalog.py
│   ├── plus_zh.tsv
│   ├── stats_zh.tsv
│   └── zh_extra.tsv
├── patch/
│   └── source-changes.patch    # 相对上游 CSBwin-Plus@1ca94b7 的完整统一补丁
├── docs/
│   ├── screenshots/            # 实机运行截图
│   └── UPSTREAM_README.md      # 上游 CSBwin Plus 英文原版说明文档
├── licenses/                   # CSBwin Plus / 思源黑体 / SDL2 / MinGW 许可文件
├── csb.cfg                     # 默认简体中文配置文件
├── COPYING                     # 上游 CSBwin 原始版权声明
├── THIRD_PARTY_LICENSES.md     # 第三方组件与协议汇总
└── CHANGELOG.md                # 更新日志
```

---

## 🛠️ 从源码自行编译

本引擎基于 `codebrewster/CSBwin-Plus`（commit `1ca94b71fc0f3a31f7d65db2075af4b3deafb0e5`），支持 Windows（MSYS2 / MinGW-w64）、Linux 与 macOS 编译：

- Windows 编译指南：参见 [BUILDING-WINDOWS.md](BUILDING-WINDOWS.md) 与 [build.ps1](build.ps1) / [build-win64.sh](build-win64.sh)
- Linux / macOS 编译指南：参见 [BUILDING.md](BUILDING.md)
- 如需查看全部汉化代码改动，可直接审阅 [patch/source-changes.patch](patch/source-changes.patch)

编译完成后，将可执行文件与 `csb.cfg`、`locale/`、`fonts/NotoSansCJKsc.otf`（思源黑体 SC）及您自己的 `dungeon.dat`、`graphics.dat` 放在同一目录即可运行。

---

## 🙏 致谢

- **FTL Games / Software Heaven, Inc.** — 创造了不朽经典 *Dungeon Master*
- **Paul R. Stevens** — 逆向工程与长期维护 CSBwin
- **codebrewster** — 开发了出色的现代增强分支 [CSBwin Plus](https://github.com/codebrewster/CSBwin-Plus)
- **Google / Adobe** — 提供开源思源黑体 [Noto Sans CJK SC](https://github.com/notofonts/noto-cjk)（SIL OFL 1.1）

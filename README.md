> **Fork 与备份说明**：本仓库 fork 自「爱物为玩」的 [AWWW 相机项目](https://gitee.com/cherishing-things-as-play/awww-gr3x)，主要用于个人备份与留存。所有内容的版权均归原作者及各自权利人所有，本仓库不主张原作品的版权，也不改变原有署名与许可。使用、修改或分发时，请遵守原项目的 [LICENSE](LICENSE) 及[第三方内容的相应许可](docs/PROVENANCE.md)。
>
> **Fork and Backup Notice**: This repository is a fork of the [AWWW Camera project](https://gitee.com/cherishing-things-as-play/awww-gr3x) by 爱物为玩, maintained primarily for personal backup and archival purposes. All copyrights belong to the original authors and respective rights holders. The maintainer of this fork claims no copyright over the original works and does not alter their attribution or licenses. Any use, modification, or redistribution must comply with the original project's [LICENSE](LICENSE) and the [applicable third-party licenses](docs/PROVENANCE.md).

# AWWW 相机 · 理光 GR IIIx 卡载胶片系统

<p align="center"><img src="docs/images/film-detail.png" width="720" alt="胶片详情页：电影绿"></p>

一个来自 B 站的数码博主「爱物为玩」，用时五十多天、七十多个版本，靠 AI 给理光 GR IIIx 写了一套胶片机系统。这里是它的全部源码、构建与仿真工具，以及开发记录。

> 当前版本 **V28**（AWWW 相机 1.0 之后的维护版）。**只支持 GR IIIx 原厂固件 1.60**，1.70 / 1.71 千万别刷。

V28 修复了部分自定义关机图导入后不显示的问题。导入 720×480 的 4:4:4 JPEG 时，相机会转换为原厂关机解码器支持的 4:2:2。详见 [V28 开发与真机记录](reports/v28-plan.md)。

## 能干嘛

### 赛博胶片机：一卷 36 张

装好卷就得拍满 36 张，拨 ADJ 过片，拍满之前不能删、不能回看。全新的预览界面：右上角显示待拍摄 / 待过片，下方片边显示当前胶片和第几张。

<p align="center"><img src="docs/images/roll-hero.jpg" width="900" alt="赛博胶片机：一卷 36 张"></p>

<table>
<tr>
<td align="center"><img src="docs/images/roll-1-pick.jpg" width="430" alt="① 选一卷胶片"><br><sub>① 选一卷胶片</sub></td><td align="center"><img src="docs/images/roll-2-load.jpg" width="430" alt="② 上卷：OK 装入这一卷"><br><sub>② 上卷：OK 装入这一卷</sub></td>
</tr>
<tr>
<td align="center"><img src="docs/images/roll-3-current.jpg" width="430" alt="③ 当前胶卷：拍满 36 张为止"><br><sub>③ 当前胶卷：拍满 36 张为止</sub></td><td align="center"><img src="docs/images/roll-4-viewfinder.jpg" width="430" alt="④ 预览界面：右上角待拍摄，下方片边"><br><sub>④ 预览界面：右上角待拍摄，下方片边</sub></td>
</tr>
<tr>
<td align="center"><img src="docs/images/roll-5-advance.jpg" width="430" alt="⑤ 拍完待过片：不拨 ADJ 快门按不了"><br><sub>⑤ 拍完待过片：不拨 ADJ 快门按不了</sub></td><td align="center"><img src="docs/images/roll-6-next.jpg" width="430" alt="⑥ 拨 ADJ 过片，编号 1 → 2"><br><sub>⑥ 拨 ADJ 过片，编号 1 → 2</sub></td>
</tr>
</table>

### 52 卷胶片，看字就能选

理光正片 / 负片、电影黄、电影绿、Portra、Gold、2383 / 2393 电影卷、一整套黑白卷……每卷都有胶片筒界面和「适合拍什么」的说明。400D / 800T 拍灯带红色光晕；森山特制版在 400TX 上加深黑位、拉大反差，配强颗粒。上键加星收藏，OK 直接装卷；回放时照片角上有「哪卷拍的」小图标。

<p align="center"><img src="docs/images/films-52.jpg" width="900" alt="52 卷胶片总览"></p>

### 质感页：调一次，所有胶片生效

颗粒 / HDF 柔光 / 时间戳 / 画幅 / 暗角。画幅是真裁切：照片和录像都按画幅裁，相机里回放录像也有对应黑边。

<table>
<tr>
<td align="center"><img src="docs/images/texture-grain.png" width="400" alt="颗粒"><br><sub>颗粒</sub></td><td align="center"><img src="docs/images/aspect-4x5.png" width="400" alt="画幅 4:5"><br><sub>画幅 4:5</sub></td>
</tr>
<tr>
<td align="center"><img src="docs/images/movie-6x7.png" width="400" alt="录像画幅 6:7"><br><sub>录像也能用画幅</sub></td><td align="center"><img src="docs/images/shutdown-import.png" width="400" alt="关机画面导入"><br><sub>关机画面自定义：图放进卡里，插卡自动导入</sub></td>
</tr>
</table>

拔卡、关掉开关、素材缺失时，一律回到原厂行为。

## 这个仓库里有什么

| 目录 | 内容 |
| --- | --- |
| `src/` | 注入固件的代码：ARM 汇编挂点（`v*_film.s`）、C 写的出图 / 质感 / 菜单逻辑，以及脚本生成好的界面素材与色表（`*.bin` / `*.inc`） |
| `tools/` | 构建脚本（`build_v28.py`、`pack_fw.py`、`gr3x_fw.py`）、基于 Unicorn 的整机仿真（`emu*.py`，含冷启动、SD 卡、副 CPU 握手等）、素材与说明书生成脚本 |
| `reports/` | 每一版的方案、上机前检查和真机结果记录 |
| `docs/` | 使用说明书、开发日记（PDF），README 用的界面截图 |

**这里没有任何固件文件**：不含理光原厂固件、不含打好的 AWWW 刷机包、不含机身备份和样张。理光固件的版权归理光所有。

## 自己构建

1. macOS，装 Xcode 命令行工具（要用 `clang` 交叉编译 ARM）。
2. Python 3.9+，建虚拟环境，装 `unicorn capstone numpy pillow`。
3. 自己从理光官网下载 GR IIIx 1.60 原厂固件，把 `fwdc243b.bin` 放到 `firmware/original/v1.60/`。
4. 解出原厂各段（仿真和构建要用）：
   ```bash
   python tools/gr3x_fw.py inspect firmware/original/v1.60/fwdc243b.bin --dump-dir work/v1.60/sections
   ```
5. 构建：`python tools/build_v28.py`，包输出到 `work/build/v28_未放行_勿刷/`。用原厂 1.60 构建出来的包，SHA-256 应为
   `c67c04c889a80ad5120d9beef1cd1b10d4ca2392c4910eae5e7e637b582fcbf9`（和作者放行的 V28 逐字节一致）。
6. 仿真：`python tools/emu_v28.py`、`tools/emu_v28_mn.py`、`tools/emu_v27_chain.py` 等。部分仿真用到作者的关机图、相机样张和录像注释，这些没有公开，相应的检查会跳过或报缺文件。

`work/` 里放的是构建需要的、本项目自己做的中间素材（胶片参数拟合表、胶片图标、页面图、胶片筒图），`assets/named-cartridges/` 是初代 GR 项目里渲染的胶片筒图。

## 刷机前必读

- 改固件有让相机**变砖**的风险。作者的初代 GR 就是这么刷坏的（详见开发日记）。后果自负。
- **只支持 GR IIIx 原厂 1.60**。装过其他第三方固件的机器，先在菜单里执行一次「重设」，刷回原厂 1.60，再刷 AWWW。
- 刷之前先备份相机数据，卡里的照片先拷到电脑。
- 干活的主力机别瞎折腾，玩具归玩具。
- 打好的刷机包和完整视频请到 B 站「爱物为玩」。

## 开发方法

- 让 AI 在电脑里拼了一台**虚拟 GR IIIx**（多核处理器、中断、副 CPU 握手、SD 卡仿真），原厂和改装版逐块对比上千万步，才敢上真机。
- 铁律：没完整验证过的包一律「未放行 勿刷」；不碰引导和升级底层；每次只改一个行为。
- 每版上机前量出图计算量，和上一版比（V19 时间戳曾每张多算 4.85 亿条指令导致过热，重构后砍掉一半多）。

## 许可

本项目原创代码、界面和文档采用 [CC BY-NC 4.0](LICENSE)，须署名「爱物为玩」，仅限非商业用途。第三方代码和色彩数据遵守各自的许可，详见 [开发贡献、来源与许可](docs/PROVENANCE.md)。

本项目与理光（RICOH）无任何关系。RICOH、GR 及文中提到的胶片名称均为各自所有者的商标，仅用于说明兼容性和风格参照。

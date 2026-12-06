# AWWW 相机 V28 的开发、来源与许可

爱物为玩主导需求、界面取舍、版本迭代和真机验证，开发过程中使用 Claude 等 AI 协助编写代码和调试。本文件按现有代码、构建输入和开发记录说明贡献及来源。资料里的胶片名称指要近似的风格，厂商和上游作者均未为本项目背书。

## 本项目编写和制作的部分

| 内容 | 仓库位置及范围 |
| --- | --- |
| 卡载胶片机交互 | AWWW 页面、胶卷选择和收藏、36 张过片状态、取景提示、片边及作废流程。见 [V28 主体](../src/v28_film.s)、[菜单](../src/v28_menu.s)、[胶卷](../src/v18_roll.s)和[片边](../src/roll20.c)。接入点和色彩来源见下文。 |
| 图像功能与相机适配 | 颗粒、柔光、时间戳、暗角、画幅、关机图导入和回放等面向本相机的实现、调参与集成。见 [图像处理](../src/tex_fx23.c)与 [V28 记录](../reports/v28-plan.md)。JPEG 变换例程的上游来源见下文。 |
| 工具与验证 | 本项目的 GR IIIx 构建脚本、界面和素材生成、色彩拟合脚本、仿真用例及开发记录。Unicorn、Capstone、NumPy、Pillow 是单独安装的依赖，沿用各自许可。 |
| 界面与说明 | 本项目排版和制作的菜单、图标、胶片筒渲染、README 截图及说明书。胶片筒沿用 AWWW 初代 GR 项目模型和渲染，部分外观参考实物标签；商标、品牌字体及图案权利仍归各自权利人。素材渲染使用 macOS 自带的苹方、Helvetica Neue、DIN Condensed 等字体，仓库未附字体文件。 |

## 理光固件与社区研究

- **RICOH IMAGING** 提供 GR IIIx 原厂固件 1.60。构建从使用者自行取得的原厂文件读取数据。仓库仅发布源码、自产素材及下文说明的派生数据，未附原厂固件或生成的刷机包。[原厂固件页面](https://www.ricoh-imaging.co.jp/english/support/digital/gr3x_s.html)
- **GRLife** 的实机封包作为格式与追加位置的对照，还参考了 JPEG 编码前的挂点和处理条件。现有记录将这些描述为技术参考。GRLife Runtime 的实现条款由其作者保留，项目没有以本仓库许可授权 GRLife 的代码。[封包注释](../tools/pack_fw.py) · [图像处理注释](../src/tex_fx23.c) · [GRLife](https://grlife.app/) · [GRLife 条款](https://grlife.app/legal/terms.html)
- **idontknownihil / gr3-film-mods** 的研究记录和公开工具提供了原厂调色链路、参数布局、胶片色调槽、拟合及仿真的参考。项目在 GR IIIx 1.60 逐项核对，加入 AWWW 菜单入口和本机适配。上游代码许可为 MIT，独立色彩数据沿用各自许可。[FINDINGS](https://github.com/idontknownihil/gr3-film-mods/blob/main/FINDINGS.md) · [MIT 原文](licenses/gr3-film-mods-MIT.txt) · [本项目调色记录](../reports/stage4-color.md)
- 其余前序资料包括 [yeahnope / gr_unpack](https://github.com/yeahnope/gr_unpack) 的帧格式、[hhornbacher / gr3x-fw-hack](https://github.com/hhornbacher/gr3x-fw-hack) 的平台信息、[parodiniccolo / gr3-12-boxes](https://github.com/parodiniccolo/gr3-12-boxes) 的 GR III 验证、[DoYitNow / gr-custom-tool](https://github.com/DoYitNow/gr-custom-tool) 的容器研究以及 [PentaxForums 的讨论](https://pentaxforums.com/forums/161-ricoh-gr/456956-ricoh-gr3-x-firmware-reversing-hacking-effort-2.html)。其上游权利不随本项目许可变更。

## JPEG 例程

Independent JPEG Group（IJG）的 libjpeg 是整数正反 DCT 的上游，原例程署名 Thomas G. Lane。算法文献为 C. Loeffler、A. Ligtenberg 与 G. Moschytz 的 ICASSP 1989 论文。V28 的 [gb422.c](../src/gb422.c) 把 jfdctint 的两遍定点运算改成针对 8×8 缓冲的就地实现，固定本项目需要的整数位宽和缩放。它复用并调整了本项目 [jd12.c](../src/jd12.c) 的解码流程，后者引用 IJG 的定点 IDCT；4:2:2 水平降采样和质量缩放也按 libjpeg 的做法实现。IJG 派生部分及对应生成汇编保留 IJG 条款，本项目的相机集成逻辑适用项目许可。 [jfdctint.c](https://github.com/libjpeg-turbo/ijg/blob/main/jfdctint.c) · [jidctint.c](https://github.com/libjpeg-turbo/ijg/blob/main/jidctint.c) · [IJG 原始 README 与条款](licenses/IJG-README.txt)

## 色彩数据

[work/iiix_fit_lin](../work/iiix_fit_lin) 的 JSON 是构建实际采用的拟合数据。[色彩表构建器](../tools/film_tables.py) 将它们量化并写进最终色表。下表标注可追溯的色彩数据，不改变胶片卡片、UI 代码或照片的权属。

| 系列 | 原作者、版本与本项目的改动 | 适用许可 |
| --- | --- | --- |
| L03–L08、L12、L15–L16、L24–L26、L35、L40–L41 | Andrea Volpato 的 spektrafilm。初代 GR 使用负片、反转片及印片资料生成色彩目标，再拟合成 G2P，GR IIIx 对其颜色响应重新拟合。L24–L26 是 2383、2393 和 5219；L35 直接以 v0.3.3 的 C200 和 Crystal Archive Type II 生成 IIIx 拟合目标；L40–L41 使用 v0.3.3 的 Vision3 50D、200T 配合 2383。 | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) · [上游](https://github.com/andreavolpato/spektrafilm) · [色彩许可原文](licenses/SPEKTRAFILM_LICENSE.txt) |
| L09 Pro 400H | idontknownihil 的 gr3-film-mods 拟合文件 `pro400h_own_b4n3_lab.json`，上游色彩模型来自 Andrea Volpato 的 spektrafilm。爱物为玩将公开拟合参数采样，转到初代 GR，再对 GR IIIx 重拟合。 | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) · [固定提交的公开拟合](https://github.com/idontknownihil/gr3-film-mods/tree/04d5d5dd6e85d80089c6200bd0f0de5fff2d658f/work/films_v11/fits) |
| L10 CineStill 800T、L11 ColorPlus 200 | Film simulations from GlassMeter by Glass Works (glass-works.ai)。爱物为玩将上游 33³ sRGB CUBE 拟合为初代 GR G2P，再拟合为 IIIx 参数。上游 Git blob 哈希分别为 `2ce16de0371935799025a24446839a5562092550`、`7c7ca837d9b8c068237ec19dcba2e2ee69a48272`，与初代构建记录相符。 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) · [上游 CUBE](https://github.com/TrondW/glassmeter-film-looks/tree/main/luts/cube-srgb-33) · [许可原文](licenses/GlassMeter-CC-BY-4.0.txt) |
| L13 Velvia 50、L18 TRI-X、L19–L23、L32–L34、L52 | Pat David、Pavlov Dmitry、Michael Ezra 的 RawTherapee Film Simulation Collection 2015-09-20。L19–L23 分别是 Kodachrome 64、Astia 100、Portra 800、Superia 800、Vista 200。L32–L34 分别取自 Ilford HP5 Plus 400、Kodak T-Max 400、Fuji Neopan Acros 100 的 12 级 HaldCLUT。转换含采样、插值与拟合。L52 用 L18 的变换加一条本项目高反差曲线，再拟合为 IIIx 参数。 | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) · [上游版本](https://github.com/cedeber/hald-clut/tree/3b3180f82d4dcea1e6e8c5648473539a910d7f49) · [原始署名](licenses/RawTherapee-HaldCLUT-README.txt) |
| L27 Classic Neg、L28 Classic Chrome | abpy 的 FujifilmCameraProfiles。初代 GR 的 NC 采用 Provia → Classic Neg 表，CC 先数值反求 Provia 输入再应用 Classic Chrome 表，之后按 GR IIIx 重新拟合。 | [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) · [固定提交及授权说明](https://github.com/abpy/FujifilmCameraProfiles/tree/b5a1f16abfb2759b337c83d69d9dc49470e7e518#licensing) |
| L14 Eterna 250D、L17 Lomo 800、L29 电影黄、L30 电影绿 | 初代项目自制近似色彩。L14、L17 来自旧预览的饱和度、反差或暖色调设置。L17 的实际 G2P 与实验中的 Buckswood 候选不同。L29、L30 参考理光公开风格说明，使用项目自写的曲线与颜色偏移。 | 项目原创部分采用 [CC BY-NC 4.0](../LICENSE)。 |
| L36–L39、L42–L51 | 初代 V49 依据胶片风格参考自行设定的色调曲线、RGB 混合与色偏。IIIx 重新拟合。原项目编目表的 G2P 或 64³ 色表 SHA-256 与 IIIx 迁移清单一致。 | 项目原创部分采用 [CC BY-NC 4.0](../LICENSE)。 |
| L01、L02、L31 | 理光原机正片、负片、高反差黑白模式，运行时使用原机固件数据。 | 原厂固件的权利归理光。 |

编号对应 `work/iiix_fit_lin/Lnn.json`。L03–L30 的初代 V49 G2P 已全部重新解码为 33³ CUBE，与本项目当时的拟合输入逐字节比对一致。V49 新增配方的跨机型编号见 [编号映射](../tools/film_order.py)。

上述第三方数据及可分离的派生表按各行许可提供。CC BY 与 CC BY-SA 数据不附加项目的非商业限制。项目原创贡献采用根目录的 [CC BY-NC 4.0](../LICENSE)。

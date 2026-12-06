# AWWW 相机：哪些是原创，哪些参考了别人（原创说明与致谢）

适用版本：AWWW 相机 V28（理光 GR IIIx，原厂固件 1.60）。

## 先说结论

- **AWWW 相机是爱物为玩和 AI（Claude）一起，从头一点点做出来的。** 想法、玩法、界面、每一版的取舍和真机测试由爱物为玩负责；代码、仿真和验证由 AI 在爱物为玩的指导下完成。初代 GR 上的 AWWW 也是爱物为玩自己的项目，IIIx 版沿用了它的设计。
- **但这件事不是我们凭空做成的。** 理光相机的改机圈子里，早就有很多前辈公开了自己的研究：固件怎么拆、调色参数藏在哪、照片能在哪一步加工、关机画面怎么换……没有他们先把路探出来，我们不可能在五十多天里走到今天。这份文档最重要的目的，就是把这些人一个个写清楚，说一声谢谢。
- 具体来说，下面分四部分：
  1. **我们自己做的**：玩法、界面、代码、仿真；
  2. **向前辈学来的**：别人公开的研究和经验，我们学了之后自己动手实现；
  3. **用了别人的算法和色彩数据**：JPEG 的 DCT 算法、30 多卷胶片的目标色彩，按原作者的许可署名；
  4. **本来就属于别人的**：理光原厂固件、商标、字体，我们不发布、不主张。

> 这份说明是我们逐个翻看源码、工具和开发记录里每一处引用整理出来的。难免有疏漏，如果你是上面提到的作者、或者发现哪里写得不准，欢迎在仓库提 Issue 或直接联系爱物为玩，我们马上改。

---

## 一、我们原创的部分

下面这些，从设计到代码都是本项目自己做的（爱物为玩提出和拍板，AI 写代码）。

### 玩法和界面

| 内容 | 说明 | 在哪里 |
| --- | --- | --- |
| **AWWW 菜单** | 相机 · 收藏 · 胶片 · 质感 · 关机画面 · 关于，六个标签页；128 张页面、品牌排序、收藏加星、看字选卷。交互设计来自初代 GR 的 AWWW，在 IIIx 上重新做 | `src/v28_film.s`、`src/v28_menu.s`、`tools/pages*.py`、`work/pages720/` |
| **胶片筒、胶片图标、片边、加载页、徽章** | 52 个胶片筒的建模渲染、取景和回放里的小图标、片边读数、爱物为玩徽章 | `work/canister_*`、`work/film_icons_v8/`、`assets/named-cartridges/`、`src/roll18*` |
| **一卷 36 张（赛博胶片机）** | 装卷、待拍摄 / 待过片、拨 ADJ 过片、拍满前不能删不能回看、中途作废（真的删掉这一卷的照片）、关机后接着拍。灵感来自实体胶卷，数字相机里的这一整套流程是我们自己设计的 | `src/v18_roll.s`、`src/roll20.c`、`src/void18.c`、`src/v18_void.s` |
| **按键拦截** | 上着卷时拦住快门、回放、删除等按键，拍满后放开 | `src/v28_film.s`（`sw_hook`、`s2_msg`） |

### 出图效果（拍出来的照片）

这些效果的代码全部是我们自己写的，在 JPEG 编码前直接处理照片：

| 效果 | 我们做了什么 | 思路从哪来 |
| --- | --- | --- |
| **颗粒** | 按亮度分布、尺度、强度三档，对照图和实拍反复调 | 「在机内用软件加颗粒」这个路子参考了 GRLife（见第二部分） |
| **HDF 柔光** | 软件高光扩散，强度档位和预览 | 视觉目标是理光 GR 的 HDF 滤镜；软件做法参考了 GRLife |
| **400D / 800T 红色光晕** | 高光周围一圈偏红的光，模拟 CineStill 胶片没有防光晕层时的现象；V22 按实拍修正了 800T 不触发的问题 | 真实胶片的物理现象，没有参考任何人的代码 |
| **日期背时间戳** | 字形、比例、曝光感由爱物为玩定，按连拍过热反馈优化计算量 | 胶片相机的日期背 |
| **暗角** | 强度档位和预览 | 镜头周边光量衰减，常见摄影效果 |
| **照片真裁切（画幅）** | 主图真正裁小，Exif 尺寸跟着改 | 常用画幅比例、XPan 宽画幅；交互沿用初代 GR 方案 |

代码在 `src/tex_fx23.c`（及更早的 `tex_fx*.c`）、对照模型在 `tools/tex_model*.py`。

### 相机里的其他功能

| 内容 | 说明 | 在哪里 |
| --- | --- | --- |
| **录像画幅与机内回放** | 录像按画幅裁、相机里回放不花屏、回放显示画幅黑边（V25–V27 按真机反复修） | `src/mov12.c`、`src/v28_film.s`、`reports/v25-plan.md` |
| **回放里的胶片标记** | 拍照时把胶片号写进照片，回看时角上显示「哪卷拍的」 | `src/v28_film.s`（`mn_set`、`pb_*`） |
| **自定义关机画面** | 卡上放图、打开菜单自动导入、机内选择、缩略图、卡上删了机内跟着删 | `src/gb12.c`、`src/gbx18.c`、`src/v28_menu.s` |
| **V28 关机图格式自动转换** | 电脑导出的 4:4:4 图导入时转成原厂认的 4:2:2（用到的 JPEG 算法见第三部分） | `src/gb422.c`、`reports/v28-plan.md` |

### 自己调的胶片色

这些卷的颜色是本项目自己调出来的（初代 GR 时调好，IIIx 上重新拟合）：

- L14 Eterna 250D、L17 Lomo 800、**L29 电影黄、L30 电影绿**；
- L36–L39、L42–L51（初代 V49 自己设定的曲线、混色和偏色）；
- L36 CineStill 400D 的底色；
- L52 森山特制版的那条高反差曲线（底色见第三部分）。

电影黄、电影绿参考了理光公开的风格描述，曲线和偏色是自己写的。

### 工具、仿真和文档

- **整台虚拟 GR IIIx**：在电脑里模拟多核处理器、中断、存储、SD 卡、副处理器握手，原厂和改装版逐块对比，验证不碰开机和升级（`tools/emu*.py`、`tools/cold_*.py`）；
- **固件解析、打包、构建和检查**（`tools/gr3x_fw.py`、`tools/pack_fw.py`、`tools/build_v28.py`）——格式知识来自上游研究，见第二部分；
- **色彩拟合工具**（`tools/iiix_fit.py`、`tools/film_tables.py`）——原厂参数格式来自上游研究，见第二部分；
- **上千项测试**、每一版的方案和真机记录（`reports/`）；
- **使用说明书、开发日记、README 截图**。

---

## 二、向前辈学来的（致谢）

这一部分是我们最想好好说的。下面这些项目和作者，把自己辛苦摸索出来的东西公开分享，我们是看着他们的成果一步步学会的。学到之后，我们在 GR IIIx 1.60 上自己动手实现，并逐项重新核对。

| 致谢对象 | 我们学到了什么 | 用在哪里 |
| --- | --- | --- |
| **[GRLife](https://grlife.app/)** | 我们向 GRLife 学得最多：① 刷机包怎么封、自己的代码可以放在固件的哪个位置——GRLife 在同一型号上已经刷通，给了我们最关键的参照；② 照片在 JPEG 编码前可以从哪里接手加工、在什么条件下加工；③ 颗粒、柔光、自定义关机图这些功能在机内用软件实现是走得通的。可以说，GRLife 让我们看到了这件事能做成 | 封包和追加位置（`tools/pack_fw.py`）、出图接入点（`src/tex_fx23.c`）、颗粒与柔光的做法、关机图 |
| **[idontknownihil / gr3-film-mods](https://github.com/idontknownihil/gr3-film-mods)** | 理光原厂调色参数在固件里放在哪、是什么格式（色调槽、矩阵、曲线、色相区）、怎么拟合；GR III 上的画幅实验和原厂图标、照片注释（MakerNote）研究 | 色彩拟合工具、胶片接入原厂调色、回放胶片标记 |
| **[yeahnope / gr_unpack](https://github.com/yeahnope/gr_unpack)** | 理光固件的压缩帧格式 | 固件解包工具 `tools/gr3x_fw.py` |
| **[hhornbacher / gr3x-fw-hack](https://github.com/hhornbacher/gr3x-fw-hack)** | GR IIIx 的平台信息 | 前期研究 |
| **[parodiniccolo / gr3-12-boxes](https://github.com/parodiniccolo/gr3-12-boxes)** | GR III 上的改机验证 | 前期研究 |
| **[DoYitNow / gr-custom-tool](https://github.com/DoYitNow/gr-custom-tool)** | 固件容器格式研究 | 前期研究 |
| **[PentaxForums 的 GR III/IIIx 固件讨论](https://pentaxforums.com/forums/161-ricoh-gr/456956-ricoh-gr3-x-firmware-reversing-hacking-effort-2.html)** | 社区的逆向讨论 | 前期研究 |
| **[Lyle-xub / FRAME-GR2](https://github.com/Lyle-xub/FRAME-GR2)** | 颗粒、柔光的前期研究 | 间接：GRLife 的公开致谢里列了它 |
| **[flydoingnow-sketch / GR III 关机图研究](https://github.com/flydoingnow-sketch/ricoh-gr3-shutdown-image)**、**[radium-wang / GR IV 固件研究](https://github.com/radium-wang/ricoh-gr4-firmware-analysis-and-feature-expansion)** | 自定义关机图的前期研究 | 间接：GRLife 的公开致谢里列了它们 |
| **[ahonn / GRKit](https://github.com/ahonn/grkit)** | 社区相关项目 | 只是相关参考，开发记录里没有用到它的东西 |

上面「间接」的几项，是顺着 [GRLife 的公开致谢](https://grlife.app/legal/credits.html) 追溯到的前序研究，本项目没有直接使用它们的代码。

**特别感谢 GRLife 和它的作者。** AWWW 在 GR IIIx 上的很多关键一步，都是在 GRLife 的启发下迈出去的：知道封包可以这样做、知道照片可以在这里加工、知道这些功能在这台相机上真的能实现，给了我们很大的信心。开发过程中，爱物为玩也一直和 GRLife 的作者保持着联系和交流，在此真诚道谢。GRLife 是作者自己的作品，它的使用条款以[作者的说明](https://grlife.app/legal/terms.html)为准；想体验 GRLife 的朋友，请去 [GRLife 官网](https://grlife.app/)。

---

## 三、用了别人的算法和数据（按对方许可署名）

这部分是「派生」：我们自己写了实现、做了转换，但底子来自别人，所以要保留对方的署名和许可。

### 1. JPEG 算法（V28 关机图转换、菜单缩略图）

- **来源**：Independent JPEG Group（IJG）的 libjpeg，原例程作者 Thomas G. Lane；算法论文是 C. Loeffler、A. Ligtenberg、G. Moschytz（ICASSP 1989）。
- **我们怎么用的**：菜单缩略图的解码器 `src/jd12.c` 和 V28 的转换器 `src/gb422.c` 是自己写的，但里面的整数正反 DCT（把图像块变换成频率、再变回来的那一步）按 libjpeg 的同一套算法和常数重新实现；4:2:2 横向降采样和质量缩放也照 libjpeg 的做法。量化表、哈夫曼表用的是 JPEG 标准里公开的标准表。
- **怎么署名**：这两处按 IJG 派生对待，保留 IJG 的条款，原文见 [docs/licenses/IJG-README.txt](licenses/IJG-README.txt)。参考：[jfdctint.c](https://github.com/libjpeg-turbo/ijg/blob/main/jfdctint.c)、[jidctint.c](https://github.com/libjpeg-turbo/ijg/blob/main/jidctint.c)。
- 按 IJG 的要求说明：**本软件部分基于 Independent JPEG Group 的工作（this software is based in part on the work of the Independent JPEG Group）。**

### 2. 胶片色彩数据

**怎么做出来的：** 先用别人公开的胶片模拟（色彩查找表或胶片模型）生成「这卷胶片应该是什么颜色」，再由本项目把它拟合成理光原厂调色能用的参数（`work/iiix_fit_lin/Lnn.json`），最后编进固件的色表。拟合是我们做的，但颜色的「目标」来自原作者，所以这些卷要署原作者的名，跟随原作者的许可。这些色表会进刷机包，发布刷机包时这份署名也要一起带上。

| 卷 | 色彩来自谁 | 许可 |
| --- | --- | --- |
| L03–L08、L12、L15–L16、L24–L26（2383、2393、5219）、L35（C200）、L40–L41（Vision3 50D、200T） | Andrea Volpato 的 **spektrafilm**（胶片和相纸的物理模型）。L35、L40–L41 用 v0.3.3 生成 | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) · [上游](https://github.com/andreavolpato/spektrafilm) · [许可原文](licenses/SPEKTRAFILM_LICENSE.txt) |
| L09 Pro 400H | idontknownihil 在 gr3-film-mods 里公开的拟合文件 `pro400h_own_b4n3_lab.json`，其色彩模型同样来自 spektrafilm | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) · [固定提交](https://github.com/idontknownihil/gr3-film-mods/tree/04d5d5dd6e85d80089c6200bd0f0de5fff2d658f/work/films_v11/fits) |
| L10 CineStill 800T、L11 ColorPlus 200 | **Film simulations from GlassMeter by Glass Works (glass-works.ai)**。上游文件哈希 `2ce16de0…`、`7c7ca837…` | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) · [上游](https://github.com/TrondW/glassmeter-film-looks/tree/main/luts/cube-srgb-33) · [许可原文](licenses/GlassMeter-CC-BY-4.0.txt) |
| L13 Velvia 50、L18 TRI-X、L19 Kodachrome 64、L20 Astia 100、L21 Portra 800、L22 Superia 800、L23 Vista 200、L32 HP5 Plus 400、L33 T-Max 400、L34 Acros 100、L52 森山特制版的底色 | Pat David、Pavlov Dmitry、Michael Ezra 的 **RawTherapee Film Simulation Collection**（2015-09-20，HaldCLUT） | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) · [上游版本](https://github.com/cedeber/hald-clut/tree/3b3180f82d4dcea1e6e8c5648473539a910d7f49) · [原始署名](licenses/RawTherapee-HaldCLUT-README.txt) |
| L27 Classic Neg、L28 Classic Chrome | abpy 的 **FujifilmCameraProfiles** | [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) · [固定提交及授权说明](https://github.com/abpy/FujifilmCameraProfiles/tree/b5a1f16abfb2759b337c83d69d9dc49470e7e518#licensing) |

拟合用到 gr3-film-mods 研究出来的原厂参数格式（见第二部分），其代码许可是 MIT，原文见 [licenses/gr3-film-mods-MIT.txt](licenses/gr3-film-mods-MIT.txt)。

**几点说明：**
- 色彩数据的许可只管这些颜色数据，不改变胶片筒、界面、程序代码和你拍的照片的归属。
- CC BY / CC BY-SA 的数据不附加本项目的「非商用」限制，按它们自己的许可走；CC BY-SA 的数据改了之后要用同样的许可分享。
- 胶片名称只表示「模拟这种风格」，厂商和上游作者都没有为本项目背书。

---

## 四、不属于我们、也不在仓库里的东西

| 东西 | 归谁 | 本项目怎么处理 |
| --- | --- | --- |
| **GR IIIx 原厂固件 1.60** | 理光（RICOH IMAGING） | AWWW 在原厂固件上改了 57 处、在末尾追加自己的代码，运行时调用原厂的功能。仓库**不带**原厂固件，也**不带**打好的刷机包；构建时读取使用者自己从[理光官网](https://www.ricoh-imaging.co.jp/english/support/digital/gr3x_s.html)下载的文件 |
| **原厂正片、负片、高反差黑白（L01、L02、L31）** | 理光 | 直接用相机自带的模式，AWWW 只负责「装卷」 |
| **GRLife** | GRLife 的作者 | 是作者自己的作品，按作者的条款使用；我们向它学习的内容见第二部分 |
| **字体** | 苹方、Helvetica Neue、DIN Condensed 等（macOS 自带） | 界面图片里渲染了这些字体的字形；仓库不带字体文件 |
| **胶片名称、品牌标志** | 各胶片厂商 | 胶片筒外观参考实物标签，只用于说明风格；商标归各自权利人 |
| **RICOH、GR 商标** | 理光 | 只用于说明兼容哪台相机。本项目与理光没有任何关系 |
| **开发用的软件** | Unicorn、Capstone、NumPy、Pillow、Xcode / clang 等 | 只在电脑上构建和仿真时用，不在仓库里，也不进固件 |

---

## 五、按功能速查

| 功能 | 原创 | 学了谁的研究 | 用了谁的算法 / 数据 |
| --- | --- | --- | --- |
| AWWW 菜单、胶片筒、图标 | ✅ 全部 | — | 字体：macOS 自带 |
| 一卷 36 张 / 过片 / 作废 | ✅ 全部 | — | — |
| 52 卷胶片接入原厂调色 | ✅ 接入和拟合 | gr3-film-mods（参数格式） | 30 多卷的目标色彩，见第三部分 |
| 颗粒、HDF 柔光 | ✅ 代码和调参 | GRLife（软件出图的路子）；FRAME-GR2（间接） | — |
| 800T / 400D 红色光晕 | ✅ 全部 | — | 800T 底色：Glass Works；400D 底色：自调 |
| 时间戳、暗角 | ✅ 全部 | — | — |
| 照片真裁切、取景遮幅 | ✅ 全部 | gr3-film-mods 作者的 GR III 画幅实验 | — |
| 录像画幅、机内回放黑边 | ✅ 全部 | — | — |
| 回放胶片标记 | ✅ 全部 | gr3-film-mods 作者的 MakerNote 研究 | — |
| 自定义关机画面 | ✅ 导入、选择、缩略图 | GRLife 的显示案例；flydoingnow、radium-wang（间接） | 缩略图解码：IJG 算法 |
| V28 关机图格式转换 | ✅ 转换流程 | — | IJG 的 DCT 算法 |
| 固件解包、打包 | ✅ 工具代码 | yeahnope（帧格式）、GRLife（封包和追加位置）、hhornbacher、DoYitNow | — |
| 整机仿真和验证 | ✅ 全部 | 平台信息来自上面的前期研究 | Unicorn / Capstone（开发软件） |

---

## 六、许可怎么算

- **本项目原创的代码、界面和文档**：[CC BY-NC 4.0](../LICENSE)。可以自由使用、修改和转载，须署名「爱物为玩」，**不得商用**（包括有偿刷机服务）。
- **第三方的算法和色彩数据**：按第三部分各行的许可。
- **理光固件、商标、字体，以及 GRLife 等其他项目**：属于各自的作者，以他们自己的条款为准。

---

## 致谢名单

一个人做不成这件事。感谢下面这些人和项目，愿意把自己的研究、代码和数据公开出来——这份分享精神，正是 AWWW 也选择开源的原因：

- **RICOH IMAGING**：做出了 GR IIIx 这台让人想一直折腾下去的相机
- **GRLife 和它的作者**：让我们看到这件事能做成，也一直耐心交流
- **idontknownihil**（gr3-film-mods）
- **yeahnope**（gr_unpack）
- **hhornbacher**（gr3x-fw-hack）
- **parodiniccolo**（gr3-12-boxes）
- **DoYitNow**（gr-custom-tool）
- **Lyle-xub**（FRAME-GR2）
- **flydoingnow-sketch**、**radium-wang**
- **ahonn**（GRKit）
- **PentaxForums** GR 板块的各位
- **Independent JPEG Group**、**Thomas G. Lane**，以及 **C. Loeffler、A. Ligtenberg、G. Moschytz**
- **Andrea Volpato**（spektrafilm）
- **Glass Works**（GlassMeter）
- **Pat David、Pavlov Dmitry、Michael Ezra**（RawTherapee Film Simulation Collection）
- **abpy**（FujifilmCameraProfiles）
- 以及 **Unicorn、Capstone、NumPy、Pillow** 这些开源软件的作者

如果 AWWW 相机也帮到了你，欢迎把这份感谢继续传下去：公开你的发现，署上前人的名字。

—— 爱物为玩，2026 年 12 月

@ V28（机主 2026-12-05：后加的关机图真关机不显示 = 4:4:4，原厂关机解码器不认）：v27_film.s 复制来（那份不动），只换 v28_menu.s（导入时 4:4:4 → 4:2:2）、加 gb422.inc（src/gb422.c）。挂点、补丁、出图和 V27 完全一样。以下是 V27 及以前的说明。
@ V25（机主 2026-12-04：V12 起的画幅录像机内回放花屏；要机内回放也有画幅黑边）：v24_film.s 复制来（不动那份），加：
@   · mp4_tkhd_read（相机读到我们写的裁后 tkhd 宽高 → 当 1920x1080，修花屏，旧录像也好）；
@   · V27：mv_ext_thunk / mh_ext_thunk 挂第二张虚表 +0xC（遍历真正调的那格）；V26：mh_extract（H264 录像提取器，回放真正走的）；mv_set / mv_extract（录像厂商注释 0x22A 记画幅、回放读进胶片格）；回放单张 / 回放录像挂 pb 视图画录像黑边（pbm_mask）。
@   详见文件里 "V25 录像机内回放" 一节和 reports/v25-plan.md。以下是 V24 的说明。
@ V24（机主 2026-12-04 真机试 V23"还是自带黑边的"）：v23_film.s 复制来（不动那份），只去掉 jpeg_post（0x5350492C 不再挂）。
@   原因：Execute 只是把编码请求发出去（0x536abd28 → 0x536aa940），0x536ae71c / 0x536ae870 只是共享指针加解锁，不等编码完；
@   编码器之后才异步读主图描述符，V23 在 Execute 结尾就把描述符改回了 → 真机 JPEG 仍是 6000x4000 带黑边、Exif 却是裁后尺寸。
@   V24 裁切后不再改回：主图描述符（ImageProcessCommonItem）每张由原厂按机内画幅 / 裁切变焦重新填（V10 诊断：机内 1:1 每张给偏移 1000 的描述符）。
@ 以下是 V23 的说明。
@ V23（机主 2026-12-04"照片开了画幅只是加黑边"→ 看过对照图"可以，就这样"）：v22_film.s 复制来（不动那份），照片画幅改成真裁切：
@   · 出图换 src/tex_fx23.c（主图描述符挪到 16 对齐的裁切框，宽高改小；720x480 预览等其他图照旧画黑边），表同 V22（tex_tables23.bin = 22）；
@   · jpeg_tex 每次先清"裁切记录"，这一张真裁了再写（原宽高、画幅、时刻；放在诊断字 0 / 14，V19 起诊断不显示，DG_OPEN / DG_KEY 不再记）；
@   ·（V23 的 jpeg_post 已去掉，见文件头 V24 说明）
@   · 新挂点 exif_w / exif_h（ExifJpegExifEntryDataSetter 0xA002 / 0xA003 取值那两个 bl，0x535FFA40 / 0x535FFA74）：
@     记录有效（30 秒内）、值正好是原宽 / 原高 → 换成裁后的。录像、回放没动。
@ 以下是 V22 的说明。
@ V22（机主 2026-12-01：800T 灯过曝也没有红晕）：v21_film.s 复制来，只换出图 src/tex_fx22.c + tex_tables22.bin（800T 自己的高光门槛表，
@   reports/v22-halo.md）；界面、挂点、补丁和 V21 完全一样。以下是 V21 的说明。
@ V21（2026-12-01，机主视频 IMG_5471"开机还会显示原厂 Fn 快捷菜单"）：src/v20_film.s 复制来（不动那份），只加 src/v21_fnlist.s：
@   上着卷时拦取景"更新视图"第 45 项（开机 Fn 快捷说明框，ListView），让原厂自己藏起来。其余和 V20 完全一样。
@ 以下是 V20 的说明。
@ V20（2026-12-01，机主"一起优化"）：src/v19_film.s 复制来（不动那份），只省计算量，出图、屏幕、功能都和 V19 一样：
@   · 出图换 src/tex_fx20.c（时间戳逐行笔画表 / 光晕按行取 / 弱光晕跳过，颗粒主图查表，黑边按字填；出图和 V19 逐字节相同），
@     表换 tex_tables20.bin（V19 的表原样 + 颗粒结果表 3 x 64KB，tools/tex_model20.py）；工作区大小不变；
@   · 片边合成换 src/roll20.c（叠图裁剪提到循环外、不透明直接写、半透明同底色复用；清行一次 8 个；画面逐像素相同）。
@   起因：V19 真机时间戳开着连拍约 12 张过热（reports/v19-plan.md 第 6、7 节）。卡上页面、机内标记 PAGES.V19 不变。
@ 以下是 V19 的说明。
@ V19（2026-12-01，机主"外观定稿，功能不动"）：src/v18_film.s 复制来（不动那份），只改：
@   · 时间戳：出图换 src/tex_fx19.c（胶片机日期背），表 tex_tables19.bin，工作区 WORK_LEN 加 16KB 放光晕格子；
@   · 关于 → 本机信息：不再盖测试用的诊断数字；
@   · 卡上页面换 V19 那套（awww19 页面表，标记 PAGES.V19）：免责协议加一条、开发目的重排、关机说明按新文件名规则。
@ 以下是 V18 的说明。
@ V18（2026-11-30，机主"作废全删除…严格执行"、Fn 指引、界面加电池 / 白平衡 / 裁切 / 微距；reports/v11-plan.md 22.18）：src/v17_film.s 复制来（不动那份），
@   include 换成 V18 的 v18_roll.s / v18_menu.s / v18_void.s、roll18 / menu18 / void18（C）、awww18 页面表（PAGES.V18）；
@   路由消息里推进作废删除（void_tick），取景刷新时读片边状态（roll_status），打开菜单时接着删没删完的（void_resume）；
@   诊断字 DG 2 / 3 / 4 / 9 / 12 改作作废记录用（原来只写不读的诊断）。以下是 V11 起的说明：
@ V11（2026-11-28，按 V10 真机结果和机主新要求改，方案见 reports/v11-plan.md）。以 V10（src/v10_film.s，不动）为底：
@   · 只有用 AWWW 装的胶片才出质感；原厂正片 / 负片 / 高反差黑白也要是 AWWW 装的（胶片号记 1 / 2 / 31）才算；
@   · 录像模式 / 画幅关掉时，把上次画的遮幅从屏幕上擦掉（V10 开录像后遮幅残留）；
@   · 录像模式：没开录时可以换卷 / 卸卷；正在录制时按 OK 不打开 AWWW，开着时开始录制就关掉（原厂录像状态 +0x1120 ≠ 0）；
@   · 遮幅改纯黑不透明，挪到根视图子表最后画（V10 水平仪 / 图标组画时把黑边挖出透明洞）；
@ 以下是 V10 / V9 的说明：
@ V9（2026-11-27，按 V8 真机结果改，方案见 reports/v9-plan.md）。以 V8 为底：
@   · 半按 / 全按快门（动作 0x05 / 0x07）：菜单开着时先关菜单，再把这个动作原样交给原厂；MENU、PLAY 照旧吞掉（机主要求）；
@   · 菜单打开后 HEAL_MS 内"自我保护"：别人（不是我们自己）要把菜单设成不可见 → 不藏；原厂每次路由消息时检查：
@     根视图里找不到菜单 → 新建并打开、被藏起来 → 重新显示（两样合计最多 HEAL_MAX 次）、不在最上层 → 挪上去。
@     状态放在 .data 末尾和 BSS 开头之间的 128 字节对齐空隙里（AW_RAM：原厂没有任何地址引用，开机不初始化），
@     所以只放带校验的标志、时刻和计数，不放指针；DISP、半按、MENU、PLAY、动作 0x01、我们自己关菜单时清掉"应当开着"；
@   · 诊断搬到 AW_RAM（菜单对象重建不丢）：16 个字，关于 → 本机信息 显示（含义见 DG_* 常量）；
@   · 质感出图：同一张图第二次编码（RAW+JPEG 时 DNG 里的预览 + JPEG 文件）不再处理（结果码 E6）；竖拍时间戳按相机方向；
@     颗粒 / HDF 加强、CineStill 800T / 400D 高光红晕（src/tex_fx.c）；录像模式下质感页换成"录像时不可用"页、按键不改档位；
@   · 页面 AWP2：调色板游程之外加"原色块"（卷图和样片那块存原色），见 awww_draw。
@ 下面是 V8 的说明（仍然成立的部分）：
@   · 胶片 / 收藏页 OK = 装卷 / 卸卷（选用 / 取消这一卷），菜单不关；卷图右上角标签：已装卷绿底、未装卷灰底；DISP 退出；
@   · 质感四项：颗粒、HDF 柔光、时间戳、画幅；质感 / 关于页 OK 不关菜单，统一 DISP 退出；
@   · 页面整套排版见 tools/design_v8.py：页码在顶栏右侧，卡上页面自带顶栏和底栏，固件只盖动态的部分；
@   · 质感出图：JPEG 编码前（0x535048E4，GRLife 也挂在这里）直接改主图和同比例的预览图（YCbCr）：画幅黑边、HDF 柔光、
@     时间戳、颗粒。计算部分是 src/tex_fx.c（tools/build_tex.py 编成 src/tex_fx.inc 并进来），参数和参考模型在
@     tools/tex_model.py；这里只负责挂点、档位、本地时间、方向、HDF 工作区、刷缓存回调和诊断。回放里重新编码的图（RAW 显影、
@     调整、旋转等）原厂会在拍摄属性里置"编辑"标志，tex_fx.c 看到就不动。
    .syntax unified
    .arm
    .text

    .equ BASE,          0x540B5600
    .equ OP_NEW,        0x536AF2A8
    .equ GROUPVIEW_CTOR,0x53393CB4
    .equ SET_VISIBLE,   0x533AD3C0
    .equ VIEW_DRAW,     0x533AB9BC
    .equ NEEDS_DISPLAY, 0x533AD308      @ 原厂：视图自己 +0xA0 = 0 才往下走（V8 一直用它）——新建的视图出生就是 1，父视图永远收不到
    .equ SET_NEEDS_DISPLAY, 0x533AD2C8  @ 原厂：无条件 +0xA0 = 1、通知父视图（父虚表 +0x44）。V9 我们自己要重画一律用它（见 open_view）
    .equ LIVE_HANDLER,  0x5320C844
    .equ LVC_SLOT,      0x55063918
    .equ ROOT_OFF,      0x15C
    .equ KIDS_BEGIN,    0xC
    .equ KIDS_END,      0x10
    .equ VISIBLE_OFF,   0x9E
    .equ RES_GET,       0x53627BDC
    .equ EXISTS,        0x5362E684
    .equ TRY_LOAD,      0x5362DAA0
    .equ FREE_BYTES,    0x5362D478
    .equ WRITE_LOCKED,  0x5362EB24      @ V10：原厂 Resource Write 加锁版（res, 路径, 缓冲, 大小）-> 1/0；原厂 144 处调用。
                                        @ 只读检查只管 A/B/E/G（C/D 查卡写保护），I: 可写；逐级建目录，文件已在就覆盖（tools/emu_coldcall.py 实测）
    .equ GB_SIZE,       0x5362E238      @ V12：原厂 Resource GetFileSize(res, 路径, 0) -> 字节数（没有 = 0，tools/emu_v13_gb.py 实测）
    .equ GB_DRAW,       0x5322E4A8      @ V12：原厂画 JPEG 资源(r0, 图号, r2, r3)；关机控制器 0x5319F234 调
    .equ GB_TAB,        0x55002B78      @ V12：JPEG 资源表（.data 运行时地址；映像里 0x5407E0B8）
    .equ GB_IDS,        13              @ 表里 13 项
    .equ GB_MIN,        1024            @ 关机图大小范围（原厂 GoodBye.jpg 7264 字节，本机内嵌预览约 56 KB）
    .equ GB_MAX,        400000          @ 比读页面的内存池（PAGE_FILE）小
    .equ GB_HEAD,       0x40000         @ 导入时读 SHUTDOWN.JPG 开头多少（内嵌预览样张都在 0x20000 以内）
    .equ MN_SETBYTES,   0x535D034C      @ V12：原厂条目按字节拷数据(条目, 源, 个数)
    .equ MN_SET_DONE,   0x53607C74      @ V12：原厂 0x208 分支的收尾（mov r0, #1；ldm sp, {r4, r5, fp, sp, pc}）
    .equ MN_LEN,        30
    .equ MN_OURS,       12              @ V17：0x208 里我们用的前 12 字节（"AWWW" 版本 胶片号 质感五项 + 1 留空）；后面原厂的（真机第 26–27 字节 3F 0F）不动
    .equ MN_VER,        1
    .equ UD_GUARD,      0x55063ED0      @ V12：USERDATA_GET 0x5320B31C 的单例守卫字（第 0 位 = 已构造；没构造时它会就地构造）
    .equ PB_VTABLE,     0x53B31A20      @ V12：原厂回放单张 PlaybackSingleController 的虚表（RTTI 24PlaybackSingleController；构造里字面量 0x53177A98）
    .equ PB_EXTRACT,    0x535F2394      @ V12：原厂 makernote 条目提取器（虚表 0x53D2FDF0 +0xC）：(提取器, 条目, 4) 按标签往照片信息表 ContentsMetaData 里填
    .equ PB_FILTER,     0x535D3D0C      @ V12：原厂简版读取器的标签白名单（0x535D3EDC bl 它；不收 0x208）
    .equ PB_KEY,        0x85            @ V12：ContentsMetaData（0x8D 格 u32）里原厂既不写也不读的一格，放胶片号
    .equ PB_GUARD,      0x550643B8      @ V12：原厂回放数据模型（静态对象 0x55064DC8，取得 0x5320B97C）的构造守卫字
    .equ PB_VALUE,      0x55064DC8 + 0x18C + PB_KEY * 4    @ 回放数据模型 +0x18C = 当前这张的 ContentsMetaData（0x532B2EB0 整表 0x234 字节拷进来）
    .equ PB_MARK,       0x41575700      @ 胶片号格子的值 = "AWW" << 8 | 胶片号
    .equ PB_FILMS,      52
    .equ PB_W,          64              @ 图标 64x64，RGB565（0 = 透明），tools/make_pb_icons12.py → src/pb_icons12.bin
    .equ PB_X,          720 - 64 - 16   @ 右边、上下居中（机主 7.3）
    .equ PB_Y,          (480 - 64) / 2
    .equ PB_DREW,       0xF0            @ 图标视图对象里：上次画的胶片号（0 = 没画）
    .equ COPY_MAX_MS,   90000           @ V10：拷进相机最多用多久（超过就算失败，照常读卡）
    .equ MASK_SIZE,     0x100           @ V10 遮幅视图对象（GroupView 0xF0 + 空余）
    .equ MASK_DREW,     0xF0            @ V11：遮幅视图对象里，上次画的画幅（0 = 没画）
    .equ MASK_PIX,      0xFF010101      @ V11 纯黑不透明（机主 2026-11-28：遮幅不要半透明）；用 1,1,1 而不是 0,0,0，擦除时不会误擦原厂图标里的纯黑
    .equ USERDATA_GET,  0x5320B31C
    .equ TONE_STORE0,   0x5327B394
    .equ RESET_SHOOT,   0x5326CC40
    .equ PAGE_W,        720
    .equ PAGE_H,        480
    .include "awww19_pages.inc"           @ V19：tools/make_pages19.py（128 页 + 52 个卷盒文件 KnnA.CAN）
    .include "awww11_dots.inc"            @ V11：加载页三个点的位置（tools/design_loading11b.py --fw）
    .include "awww19_overlay.inc"          @ V19：收藏顶栏第一个标签叫「相机」、收藏空页加徽章（tools/pages19.py）
    .equ MARK_LEN,      32              @ 标记文件的大小（tools/make_pages11.py MARK）；V11 起叫 PAGES.V11
    .equ AWP_MAGIC,     0x32505741      @ "AWP2"（V9：游程 + 原色块，tools/make_pages9.py）
    .equ AWP_DATA,      4 + 256 * 4

    .equ ACT_DISP,      0x36
    .equ ACT_DISP_UP,   0x37
    .equ ACT_DISP_LONG, 0x38
    .equ ACT_OK,        0x32
    .equ ACT_OK_LONG1,  0x33
    .equ ACT_OK_LONG2,  0x34
    .equ ACT_OK_UP,     0x35
    .equ ACT_UP,        0x1A
    .equ ACT_DOWN,      0x1D
    .equ ACT_LEFT,      0x20
    .equ ACT_RIGHT,     0x23
    .equ ACT_ADJ_L,     0x0B
    .equ ACT_ADJ_P,     0x0E
    .equ ACT_ADJ_R,     0x10
    .equ ACT_MAIN,      0x01            @ 开机过程中会来（V4D 诊断）
    .equ ACT_S1,        0x05            @ 半按（0x06 松开）
    .equ ACT_S2,        0x07            @ 全按（0x08 松开）
    .equ ACT_MENU,      0x39
    .equ MREC_GUARD,    0x5506A08C      @ V11.1：原厂录像流程单例的"已构造"标志（bit0），取对象 0x533E8904
    .equ MREC_OBJ,      0x5506A090      @ V11.1：录像流程单例；+0x18 = 录像记录对象，记录对象 +0x1120 = 录制状态
    .equ MREC_STATE,    0x1120          @ 0 没在录 / 1 开录请求 / 2 录制中 / 3 正在停（V11 的 +0x8A4/+0x8A5 真机不对）
    .equ ACT_PLAY,      0x3A            @ PLAY 0x3A–0x3D

    @ 视图对象：GroupView（0xF0）+ 我们的字段
    .equ OBJ_SIZE,      0x160
    .equ PAGE_PTR,      0xF0            @ 卡上读来的页面 / HINT_PAGE / FAV_PAGE / 0
    .equ V_TAB,         0xF4
    .equ V_POS,         0xF8            @ 胶片显示位置 0..FILMS-1
    .equ V_ITEM,        0xFC            @ 质感页当前项目 0..TEX_ITEMS-1
    .equ V_ABOUT,       0x100           @ 关于页当前条目 0..2
    .equ V_FREE,        0x104           @ 0x104..OBJ_SIZE：新建时清零（V8 的诊断字段，V9 不用；V10 下面几个）
    .equ V_SRC,         0x104           @ V10：1 = 机内 I:\AWWW 有完整的一套（有标记文件）：读页先读机内，读不到再读卡
    .equ V_COPY,        0x108           @ V10：1 = 要拷进相机、拷贝页还没画过；2 = 拷贝页画过了（下一个按键就拷）
    .equ V_CFAIL,       0x10C           @ V10：这个菜单对象拷失败过（这次开机不再自动重拷）
    .equ HINT_PAGE,     1
    .equ FAV_PAGE,      2
    .equ COPY_PAGE,     3               @ V10：固件里的"正在把页面拷进相机"页
    .equ FAIL_PAGE,     4               @ V10：固件里的"没能拷进相机"页
    .equ LOAD_PAGE,     5               @ V11：固件里的"AWWW 加载中"页（开机初期原厂还在重画时按 OK 先显示，再自动换成菜单）
    .equ SPECIAL_MAX,   5               @ 页面指针 ≤ 这个 = 特殊值（固件里的页，不是读来的，不释放）
    .equ V_LOAD,        0x110           @ V11：加载页显示着第几帧点（1..3）；0 = 不在加载页
    .equ V_LT0,         0x114           @ V11：加载页挂上的时刻（毫秒时钟低 32 位）
    .equ TAB_FAV,       0
    .equ TAB_FILM,      1
    .equ TAB_TEX,       2
    .equ TAB_ABOUT,     3
    .equ FILMS,         52              @ V8：加 GR1 V49 新增 17 卷（36–52）
    .equ TEX_ITEMS,     5               @ V11：加第 5 项暗角（主记录 +0x57）
    .include "v13_roll_equ.inc"           @ V12 一卷 36 张（质感页第 6 项开关等）
    .equ ABOUT_ITEMS,   3

    @ 主记录空位（tools/rec_spare_scan.py：原厂读档修正和恢复设置都不碰）
    .equ FILM_OFF,      5               @ +5/+6/+7 三组的胶片号
    .equ FILM_MAGIC_OFF,0xD
    .equ FILM_SUM_OFF,  0xE
    .equ SEL_FLAG_OFF,  0xF             @ = SEL_FLAG：我们自己在写色调，钩子不清胶片号
    .equ SEL_FLAG,      0x5A
    .equ FILM_MAGIC,    0xA7
    .equ FILM_SALT,     0x3C
    .equ EAT_OFF,       0x2F
    .equ EAT_DISP,      0xE7
    .equ EAT_OK,        0xE8
    .equ FAV_MAGIC_OFF, 0x37            @ 收藏：+0x1D/1E/1F/35/36/3E/3F = 52 卷的星（V7 只有前 5 个字节、35 卷），+0x37 标志，+0x3D 校验
    .equ FAV_BYTES,     7               @   +0x3E/+0x3F 是 V4D / V5D 诊断用过的空位（diag_bytes），V7 起一直是 0，所以 V7 存的星和校验原样有效
    .equ FAV_SUM_OFF,   0x3D
    .equ FAV_MAGIC,     0x5F
    .equ FAV_SALT,      0x6B
    .equ TEX_MAGIC_OFF, 0x63            @ 质感：+0x55/56/61/62/57 = 五项的档位（颗粒、HDF、时间戳、画幅、V11 暗角），+0x63 标志，+0x69 校验
    .equ TEX_SUM_OFF,   0x69
    .equ TEX_MAGIC,     0x3E
    .equ TEX_SALT,      0x51
    .equ USER_REC_PTR,  0x55063F34      @ 主记录指针（同 film_tone.s）
    .equ CAM_ASPECT_OFF, 0x4C2          @ V11：主记录里机内静态画幅（0 = 3:2）
    .equ REC_FORM,      0x4C0           @ V11：文件格式（0 JPEG / 1 RAW / 2 RAW+JPEG）
    .equ REC_FORM_FORCE, 0x114          @ V11：强制格式（3 = 不强制）
    .equ VIS_CONT,      0x533AD3C4      @ 原厂 SetVisible 第二条
    .equ ROUTE_CONT,    0x5316F3BC      @ 原厂消息路由第二条
    .equ REFRESH_CONT,  0x5316D0F4      @ V10：原厂界面控制器刷新第二条
    .equ QV_VTABLE,     0x53B41380      @ V11：原厂拍完回显 QuickViewController 的虚表（RTTI 19QuickViewController；构造 0x531CA634 写进对象 +0）
    .equ L1_TABLE,      0x53004000      @ 一级页表（静态，TTBR0）
    .equ DRAM_INST,     0x536BBC30      @ 原厂：取 DramController 实例
    .equ CACHE_FLUSH,   0x536BBC3C      @ 原厂：DataCacheFlushAddr（实例, 地址, 长度）= 写回 + 作废（c7,c14,1；超过 256KB 原厂改刷整个缓存）
    .equ OP_DELETE,     0x536AF2E4      @ 原厂 operator delete
    .equ DT_INST,       0x536BD838      @ 原厂：日期时间服务（对象 +4 = 时钟）；Exif 写修改时间时也是这样取
    .equ LOCAL_TIME,    0x536B6510      @ 原厂：取本地时间（时钟, 时间结构）：+0 年 u16、+2 月、+3 日、+4 时、+5 分、+6 秒、+8 毫秒 u16
    .equ EXIF_SET,      0x535D02E0      @ V23：Exif 条目填数（r0 条目, r1, r2 = 值）；0xA002 / 0xA003 在 0x535FFA40 / 0x535FFA74 调它
    .equ NOW_MS,        0x536AFBE4      @ 原厂：当前时刻（u64 毫秒写到 r0 指的地方；内核 svc 0x80500100），量耗时和"打开多久"
    .equ ORIENT_OBJ,    0x53525D5C      @ 原厂：方向单例（[返回值] = 模型）；取景刷新方向图标、Exif 调试输出都这样取
    .equ ORIENT_GET,    0x53547FF4      @ 原厂：模型 → 方向（带锁）：0 正、1 场景上方在图左边（Exif 6）、2 倒、3 场景上方在图右边（Exif 8）、4/5 朝上/朝下
    .equ FILM_HALO_A,   10              @ CineStill 800T
    .equ FILM_HALO_B,   36              @ CineStill 400D
    .equ WORK_LEN,      128000          @ V19 工作区（tex_fx19.c 的 WORK_LEN：V11 那 111616 + 时间戳光晕格子 16KB）
    @ tex_fx.c 的 job_t（偏移在 C 里有 _Static_assert）
    .equ JOB_CFG,       0x00
    .equ JOB_GRAIN,     0x04            @ +0x04 颗粒、+0x08 HDF、+0x0C 时间戳、+0x10 画幅
    .equ JOB_HDF,       0x08
    .equ JOB_YEAR,      0x14            @ +0x14 年、月、日、时、分、秒、毫秒（各一个字）
    .equ JOB_TAB,       0x30
    .equ JOB_WORK,      0x34
    .equ JOB_FLUSH,     0x38
    .equ JOB_RES,       0x3C
    .equ JOB_DESC,      0x40
    .equ JOB_DIR,       0x58            @ V9：相机方向（0..5；时间戳关着或读不到 = 0xFF）
    .equ JOB_NOW,       0x5C            @ V9：毫秒时钟低 32 位（同一张图不重复处理）
    .equ JOB_E6,        0x60            @ V9：AW_RAM + E6_CHK（tex_fx9.c 读写这 16 字节）
    .equ JOB_FILM,      0x64            @ V9：当前胶片号（0 = 没装卷）；CineStill 800T / 400D 加高光红晕
    .equ JOB_VIG,       0x68            @ V11：暗角档位 0..3
    .equ JOB_CROP,      0x6C            @ V23：主图裁成的宽 | 高 << 16（0 = 没裁）
    .equ JOB_CORIG,     0x70            @ V23：主图原来的宽 | 高 << 16
    .equ JOB_SIZE,      0x74
    .equ JOB_TM,        JOB_SIZE        @ 后面跟 16 字节的时间结构、两个 u64 时刻
    .equ JOB_T0,        JOB_SIZE + 16
    .equ JOB_T1,        JOB_SIZE + 24
    .equ JOB_ALL,       JOB_SIZE + 32

    @ AW_RAM：.data（0x55000000 起 0x3A080 字节）末尾到 BSS（0x5503A100 起，开机清零）之间的 128 字节对齐空隙。
    @ 原厂没有任何指令或字面量指向这里（tools/build_v9.py 构建时再扫一遍），开机不初始化：内容可能是上次开机留下的或乱的，
    @ 所以每块都带校验，只放标志、时刻、计数，不放指针。
    .equ AW_RAM,        0x5503A080
    .equ ST_CHK,        0x00            @ = ST_MAGIC ^ ST_FLAGS ^ ST_TOPEN
    .equ ST_FLAGS,      0x04            @ bit0 菜单应当开着；bit1 正在补救（防重入）；bit8..15 补救次数
    .equ ST_TOPEN,      0x08            @ 打开时刻（毫秒时钟低 32 位）
    .equ ST_MAGIC,      0x4157AA09
    .equ DG_MAGIC_OFF,  0x0C            @ = DG_MAGIC；不对就把 16 个诊断字清零
    .equ DG_MAGIC,      0x41570D19
    .equ DG,            0x10            @ 16 个诊断字（关于 → 本机信息，按顺序 4 行 x 4 个）
    .equ E6_CHK,        0x50            @ 同一张图不重复处理：4 个字 = 校验（E6_MAGIC ^ 尺寸 ^ 指纹 ^ 时刻）、尺寸、指纹、时刻（tex_fx9.c 读写）
    .equ E6_MAGIC,      0x4157E609
    .equ LR_CHK,        0x60            @ V11：最近一次原厂刷新取景的时刻：校验（= LR_MAGIC ^ 时刻）、时刻（毫秒时钟低 32 位）
    .equ LR_T,          0x64
    .equ LR_MAGIC,      0x41571D0A
    .equ BOOT_WIN_MS,   8000            @ V11：毫秒时钟（开机起算）小于这个才算"开机初期"；时钟不是开机起算时永远不出加载页（= V10）
    .equ QUIET_MS,      600             @ V11：原厂这么久没刷新取景 = 这一轮重画结束
    .equ LOAD_MAX_MS,   2500            @ V11：加载页最多停这么久（到点的下一条路由消息就换菜单）
    .equ DOT_MS,        400             @ V11：三个点每帧 400 毫秒
    .equ HEAL_MS,       6000            @ 打开后多久内自我保护
    .equ HEAL_MAX,      4               @ 每次打开最多补救几次（新建 + 重新显示）
    @ 诊断字（DG 里第几个）
    .equ DG_OPEN,       0               @ 按 OK 打开（菜单原来关着）
    .equ DG_ATTACH,     1               @ 新建菜单对象（OK 打开时找不到 + 自动挂回）
    .equ DG_REATT,      2               @ 自动挂回：应当开着、根视图里找不到 → 新建并打开
    .equ DG_RESHOW,     3               @ 自动重显：应当开着、找到了但不可见 → 重新显示
    .equ DG_DFMT,       4               @ V10：最近一次出图的主图描述符 +0（低字节 = 格式；V9 是"挪到最上层"次数，真机一直 0）
    .equ DG_S2E,        5               @ V16：快门全按（底层发送前）：吃掉标志 | 吃掉的按下 << 8 | 吃掉的松开 << 16 | 照发的按下 << 24（各 8 位封顶 255）
                                        @ （V15 是模式字节 / 轮询拦下次数；V14 及以前是 DG_REFUSE，都不再记）
    .equ DG_DY,         6               @ V10：描述符 +4 = Y 地址（V9 是"过时限照藏"次数，真机一直 0）
    .equ DG_DWH,        7               @ V10：描述符 +0x10 = 宽 | 高 << 16（V9 是藏菜单的调用者，真机一直 0）
    .equ DG_LOAD,       8               @ V11：最近一次按 OK 打开：开机后毫秒（低 16 位）| 加载页停了多少毫秒 << 16（12 位）| 录制状态 << 28 | 录制中按 OK 被拦过 << 30 | 出了加载页 << 31
                                        @ （V10 是描述符行宽，真机已核对过，V11 不再记）
    .equ DG_DRAW,       9               @ 菜单可见时画了几次
    .equ DG_JCNT,       10              @ 质感出图进来的次数（至少一项开着、拍照）
    .equ DG_JRES,       11              @ 最近一次：结果（低字节 A0/A1 处理了、E1..E6 没处理，见 tex_fx.c；次字节 = 处理了几张）| 耗时毫秒 << 16
    .equ DG_DIR,        12              @ 最近一次出图时的相机方向（0 正、1 机顶朝左、2 倒、3 机顶朝右、4/5 朝上/朝下；读不到 = 0xFF）
    .equ DG_S2,         13              @ V16：底层全按消息次数（按下 + 松开，最低字节）| V17：回放画了胶片图标的次数 << 8 | 回放新挂图标视图的次数 << 16 | 3 号按下进了 APP 开关函数 << 24（各 8 位封顶 255）
                                        @ （V15 字节 0–2 是 0x536A7074 那处的计数；V14 及以前是 DG_ROOT，都不再记）
    .equ DG_KEY,        14              @ 最近 4 个按键动作（最新在最低字节）
    .equ DG_COPY,       15              @ V10：最近一次拷进相机：结果（A0 成功；E0 没 Resource、E1 卡上读不到、E2 写机内失败、E3 超时、
                                        @ E4 标记文件，V12：E5 关机图）| 拷到第几张（V18：封顶 127）<< 8 | 拷贝页先画过 << 15 | 耗时毫秒 << 16（V9 是动作 0x01 次数，真机一直 0）
    .equ DIAG_MAGIC_OFF,0x76            @ V4D / V5D 的诊断记录标志
    .equ DIAG_MAGIC,    0xD4
    .equ TONE_STD,      11
    .equ TONE_KICK,     12
    .equ TONE_POSITIVE, 17
    .equ TONE_NEGATIVE, 22
    .equ TONE_HICON,    16

blob_start:

@ ---------------------------------------------------------------------------
@ awww_on_action(r0 = ActionModel, r1 = 动作号) -> r0（1 = 已处理）
awww_on_action:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r0, r5                      @ 诊断：最近 4 个动作
    bl      key_log
    mov     r0, #1                      @ V12：按键时（界面任务）才查机内卷文件、定镜像
    bl      roll_get
    ldr     r0, =LVC_SLOT
    ldr     r0, [r0]
    bl      roll_ensure                 @ V12：上着卷 → 片边视图（在遮幅前面）
    ldr     r0, =LVC_SLOT
    ldr     r0, [r0]
    bl      mask_ensure                 @ V10：取景根视图里没有遮幅视图就挂一个（开机后路由消息可能很少，按键时也补）
    bl      user_rec
    subs    r6, r0, #0
    beq     5f
    bl      diag_clear
    ldrb    r1, [r6, #EAT_OFF]          @ 刚关了卡：吞掉这次按键随后的长按 / 松开；别的动作先清标志再照常处理
    cmp     r1, #EAT_DISP
    beq     2f
    cmp     r1, #EAT_ADJ                @ V12：过片吃掉 ADJ 右拨以后，随后的 0x11 吃掉、0x12 吃掉并清标志，别的清标志照常
    beq     3f
    cmp     r1, #EAT_OK
    bne     5f
    cmp     r5, #ACT_OK_LONG1
    cmpne   r5, #ACT_OK_LONG2
    beq     4f
    mov     r1, #0
    strb    r1, [r6, #EAT_OFF]
    cmp     r5, #ACT_OK_UP
    beq     4f
    b       5f
2:  cmp     r5, #ACT_DISP_LONG
    beq     4f
    mov     r1, #0
    strb    r1, [r6, #EAT_OFF]
    cmp     r5, #ACT_DISP_UP
    bne     5f
4:  mov     r0, #1
    pop     {r4, r5, r6, r7, r8, pc}
3:  cmp     r5, #ACT_ADJ_R2
    beq     4b
    mov     r1, #0
    strb    r1, [r6, #EAT_OFF]
    cmp     r5, #ACT_ADJ_R3
    beq     4b

5:  cmp     r5, #ACT_S2                 @ V12 一卷 36 张：待过片 / 拍满时全按拦住（菜单开着就先关菜单）
    bne     51f
    mov     r0, r5
    bl      roll_key
    cmp     r0, #0
    beq     51f
    bl      find_view
    cmp     r0, #0
    ldrbne  r1, [r0, #VISIBLE_OFF]
    cmpne   r1, #0
    movne   r1, #0
    blne    close_view
    b       30f
51: bl      find_view
    subs    r6, r0, #0
    beq     10f
    ldrb    r0, [r6, #VISIBLE_OFF]
    cmp     r0, #0
    beq     10f
    bl      is_recording                @ V11：开着菜单时录制开始了（例如手机遥控开录）→ 关菜单，按键交给原厂
    cmp     r0, #0
    bne     8f
    cmp     r5, #ACT_S1                 @ 打开中半按 / 全按快门：先关菜单（不吞键），动作原样交给原厂
    cmpne   r5, #ACT_S2
    bne     7f
8:  mov     r0, r6
    mov     r1, #0
    bl      close_view
    b       90f
7:  mov     r0, r6                      @ 打开中：别的键都归菜单（MENU、PLAY 吞掉）
    mov     r1, r5
    bl      on_key
    b       30f

10: cmp     r5, #ACT_S2                 @ V12 一卷 36 张：MENU / PLAY / 过片（全按上面问过了）
    beq     13f
    mov     r0, r5
    bl      roll_key
    cmp     r0, #0
    bne     30f
13: cmp     r5, #ACT_OK                 @ 没打开：只认 OK（取景画面原厂对 OK 无动作）
    beq     11f
    cmp     r5, #ACT_MAIN               @ 用户在做别的事（或刚开机）：不再"应当开着"
    cmpne   r5, #ACT_S1
    cmpne   r5, #ACT_S2
    cmpne   r5, #ACT_DISP
    cmpne   r5, #ACT_MENU
    cmpne   r5, #ACT_PLAY
    bleq    st_clear
    b       90f
11: bl      is_recording                @ V11：录制中按 OK 不打开（机主 2026-11-28），OK 照原厂处理
    cmp     r0, #0
    beq     .Lok_go
    bl      rec_mark                    @ V11.1：诊断记一笔"录制中按 OK 被拦下过"
    b       90f
.Lok_go:                                @ V23：DG_OPEN 不再记（诊断字 0 给照片裁切记录）
    cmp     r6, #0
    bne     12f
    bl      find_view
    subs    r0, r1, #0
    beq     90f
    bl      attach
    subs    r6, r0, #0
    beq     90f
12: bl      now_ms                      @ 记下"应当开着"、打开时刻，补救次数清零（先记再显示：显示过程中有人藏也认得出）
    mov     r1, r0
    mov     r0, #1
    bl      st_set
    mov     r0, r6
    bl      open_view
30: mov     r0, r4                      @ V12：菜单关着、要切 DISP → 按一次原厂 DISP
    bl      roll_disp
    mov     r0, #1
    pop     {r4, r5, r6, r7, r8, pc}

90: mov     r0, r4
    bl      roll_disp
    mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, lr}
    ldr     pc, =LIVE_HANDLER

@ open_view(r0 = 视图)：跳到当前选中的那一卷（没有就停在上次的位置），按当前标签读页，显示，再让根视图整屏重画。
@ V9 修"开机第一下出不来"（仿真复现：取景画面画过之后再新建菜单，SetVisible 和 0x533AD308 都通知不到根视图，
@ 根视图不重画，菜单一直画不出来；按 DISP 让原厂整屏重画后才正常）。见 root_redraw。
open_view:
    push    {r4, lr}
    mov     r4, r0
    bl      cur_film
    cmp     r0, #0
    beq     1f
    bl      pos_of
    cmp     r0, #0
    strge   r0, [r4, #V_POS]
    addge   r0, r0, #1                  @ V13：胶片页位置跟着当前这卷
    strge   r0, [r4, #V_FPOS]
1:  mov     r0, #1                      @ V13：AWWW相机开着 → 打开就到 AWWW相机「当前胶卷」（22.12 第 5、11 条）
    bl      roll_get
    tst     r0, #RF_SW
    movne   r0, #4                      @ TAB_CAM（v13_menu.s 里才定义，mov 不认后定义的符号）
    strne   r0, [r4, #V_TAB]
    movne   r0, #1
    strne   r0, [r4, #V_CITEM]
    mov     r0, #0
    str     r0, [r4, #V_LOAD]
    bl      boot_busy                   @ V11：开机初期、原厂还在重画 → 先挂固件里的加载页（不读卡、不读机内），load_tick / OK 再换菜单
    cmp     r0, #0
    beq     2f
    bl      now_ms
    str     r0, [r4, #V_LT0]
    mov     r0, #1
    str     r0, [r4, #V_LOAD]
    mov     r0, r4
    mov     r1, #LOAD_PAGE
    bl      set_page
    b       3f
2:  mov     r0, r4
    bl      open_pages
3:  bl      load_diag
    mov     r0, r4
    bl      bring_top
    mov     r0, r4
    mov     r1, #1
    ldr     r3, =SET_VISIBLE
    blx     r3
    mov     r0, r4
    bl      view_redraw                 @ V10：只让菜单这一块重画（V9 整屏"清屏 + 全画"，真机打开时闪 1–2 下）
    pop     {r4, pc}

@ open_pages(r0 = 视图)：V10：机内有整套 → 先读机内；机内没有、卡上有 → 先换上"正在拷进相机"页，下一个按键时拷；否则按标签读页。
open_pages:
    push    {r4, lr}
    mov     r4, r0
    bl      src_check
    cmp     r0, #0
    mov     r0, r4
    beq     2f
    mov     r1, #COPY_PAGE
    bl      set_page
    pop     {r4, pc}
2:  bl      void_resume                 @ V18：机内有没删完的作废队列 → 接着删
    cmp     r0, #0
    popne   {r4, pc}
    mov     r0, r4
    bl      show_tab
    pop     {r4, pc}

@ load_diag(r4 = 视图)：DG_LOAD = 开机后毫秒（低 16 位）| 加载页停了多久 << 16（12 位）| 原厂录制状态 << 28 | 录制中按 OK 被拦过 << 30（保留）
@ | 出了加载页 << 31（打开时记这些，换菜单时补停了多久）。
load_diag:
    push    {r4, r5, r6, lr}
    mov     r0, #DG_LOAD
    bl      dg_get
    and     r6, r0, #0x40000000
    bl      now_ms
    ldr     r1, =0xFFFF
    and     r0, r0, r1
    orr     r6, r6, r0
    bl      rec_state
    orr     r6, r6, r0, lsl #28
    ldr     r0, [r4, #V_LOAD]
    mov     r1, r6
    cmp     r0, #0
    orrne   r1, r1, #0x80000000
    mov     r0, #DG_LOAD
    bl      dg_put
    pop     {r4, r5, r6, pc}

@ boot_busy() -> r0 = 1：开机初期（毫秒时钟 < BOOT_WIN_MS）而且原厂不到 QUIET_MS 前还刷新过取景。只改 r0–r3、ip。
boot_busy:
    push    {r4, lr}
    bl      now_ms
    ldr     r1, =BOOT_WIN_MS
    cmp     r0, r1
    bhs     8f
    bl      lr_since
    ldr     r1, =QUIET_MS
    cmp     r0, r1
    movlo   r0, #1
    poplo   {r4, pc}
8:  mov     r0, #0
    pop     {r4, pc}

@ lr_mark()：记下"原厂刚刷新过取景"的时刻（带校验；AW_RAM 开机不清零）。只改 r0–r3、ip。
lr_mark:
    push    {r4, lr}
    bl      now_ms
    ldr     r3, =AW_RAM
    str     r0, [r3, #LR_T]
    ldr     r1, =LR_MAGIC
    eor     r1, r1, r0
    str     r1, [r3, #LR_CHK]
    pop     {r4, pc}

@ lr_since() -> r0 = 离上次原厂刷新取景过了多少毫秒；没记过 / 校验不对 / 记的时刻比现在还晚（上次开机留下的）= 0xFFFFFFFF。只改 r0–r3、ip。
lr_since:
    push    {r4, lr}
    bl      now_ms
    ldr     r3, =AW_RAM
    ldr     r1, [r3, #LR_T]
    ldr     r2, [r3, #LR_CHK]
    ldr     ip, =LR_MAGIC
    eor     ip, ip, r1
    cmp     r2, ip
    bne     8f
    cmp     r1, r0
    subls   r0, r0, r1
    popls   {r4, pc}
8:  mvn     r0, #0
    pop     {r4, pc}

@ load_tick(r0 = 1：可以换菜单（路由消息里）/ 0：只换点（取景刷新里，不读文件）)：菜单在加载页上时——
@   可以换、而且（原厂 QUIET_MS 没刷新取景 或 加载页停够 LOAD_MAX_MS）→ load_done 换菜单；
@   否则按挂上后过了多久算第几帧点，帧变了才让菜单这一块重画（局部重画，和翻页同一条路）。
load_tick:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    bl      find_view
    subs    r4, r0, #0
    beq     9f
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
    beq     9f
    ldr     r0, [r4, #PAGE_PTR]
    cmp     r0, #LOAD_PAGE
    bne     9f
    bl      now_ms
    ldr     r1, [r4, #V_LT0]
    sub     r6, r0, r1
    cmp     r5, #0
    beq     2f
    ldr     r1, =LOAD_MAX_MS
    cmp     r6, r1
    bhs     8f
    bl      lr_since
    ldr     r1, =QUIET_MS
    cmp     r0, r1
    bhs     8f
2:  mov     r0, r6                      @ 第几帧 = (过了多久 / DOT_MS) % 3（最多十来圈，不用除法）
    mov     r1, #0
    ldr     r2, =LOAD_MAX_MS * 4
    cmp     r0, r2
    movhs   r0, #0                      @ 时钟倒退等异常：停在第一帧
3:  cmp     r0, #DOT_MS
    blo     4f
    sub     r0, r0, #DOT_MS
    add     r1, r1, #1
    cmp     r1, #3
    moveq   r1, #0
    b       3b
4:  add     r1, r1, #1
    ldr     r0, [r4, #V_LOAD]
    cmp     r0, r1
    beq     9f
    str     r1, [r4, #V_LOAD]
    mov     r0, r4
    bl      view_redraw
    b       9f
8:  mov     r0, r4
    bl      load_done
9:  pop     {r4, r5, r6, pc}

@ load_done(r0 = 视图)：加载页 → 菜单（读页，局部重画）；诊断补上加载页停了多久。
load_done:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    bl      now_ms
    ldr     r1, [r4, #V_LT0]
    sub     r5, r0, r1
    ldr     r1, =0xFFF
    cmp     r5, r1
    movhi   r5, r1
    mov     r0, #DG_LOAD
    bl      dg_get
    ldr     r1, =0xF000FFFF
    and     r1, r0, r1
    orr     r1, r1, r5, lsl #16
    mov     r0, #DG_LOAD
    bl      dg_put
    mov     r0, #0
    str     r0, [r4, #V_LOAD]
    mov     r0, r4
    bl      open_pages
    mov     r0, r4
    bl      view_redraw
    pop     {r4, r5, r6, pc}

@ view_redraw(r0 = 视图)：视图在当前根视图子表里 → 对视图自己调原厂 SET_NEEDS_DISPLAY（无条件标脏并通知父视图），
@ 原厂走"局部重画"（和翻页一样，真机翻页不闪），不再整屏先清空。新建的视图出生就脏，所以必须用这个无条件的版本。
view_redraw:
    push    {r4, lr}
    mov     r4, r0
    bl      find_view
    cmp     r0, r4
    bne     9f
    mov     r0, r4
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
9:  pop     {r4, pc}

@ root_redraw(r0 = 视图)：视图在当前根视图子表里 → 根视图无条件标脏（+0xA0），原厂 Canvas 重画走"清屏 + 全画"。
@ 为什么要这样：新建的菜单对象 +0x9C/+0x9D（要重新布局）、+0xA0（要重画）出生就是 1，原厂只在视图自己"由 0 变 1"时才通知父视图，
@ 所以我们 SetVisible 显示 / 隐藏都通知不到根视图（仿真复现：第一次打开画不出来；关闭时只做局部重画，菜单图像留在屏上）。
root_redraw:
    push    {r4, lr}
    mov     r4, r0
    bl      find_view
    cmp     r0, r4
    cmpeq   r1, #0
    beq     9f
    mov     r0, r1
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
9:  pop     {r4, pc}

@ close_view(r0 = 视图, r1 = 吞键标志 EAT_DISP / EAT_OK / 0)：隐藏，摘下并释放页面，清"应当开着"，记下吞键标志。
close_view:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r6, r1
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
    mov     r0, r4
    bl      root_redraw
    mov     r0, r4
    mov     r1, #0
    bl      set_page
    mov     r0, #0
    str     r0, [r4, #V_MSG]            @ V12：提示页不留到下次打开
    mov     r0, r4                      @ V12 定稿：卷盒、缩略图、关机图表的缓冲放掉（下次打开重读、重新对账）
    bl      menu_free
    bl      st_clear                    @ 我们自己关的：不再"应当开着"
    bl      user_rec
    cmp     r0, #0
    strbne  r6, [r0, #EAT_OFF]
    pop     {r4, r5, r6, pc}

@ on_key(r0 = 视图, r1 = 动作号)：打开中的按键。
on_key:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    cmp     r5, #ACT_DISP
    bne     1f
    ldr     r0, [r4, #V_MSG]            @ V13：装卷确认页上 DISP = 不装（回原页）
    cmp     r0, #MSG_LOAD
    cmpne   r0, #MSG_VDEL               @ V18：删除中 DISP 也吃掉（作废确认页 / 删完页上 DISP = 关菜单 = 继续拍）
    beq     1f
    mov     r0, r4
    mov     r1, #EAT_DISP
    bl      close_view
    b       99f
1:  mov     r0, r4                      @ V12：换卷提示页 / 关开关确认页
    mov     r1, r5
    bl      msg_key
    cmp     r0, #0
    bne     99f
    ldr     r0, [r4, #PAGE_PTR]
    cmp     r0, #LOAD_PAGE              @ V11 加载页：OK = 不等了、直接换菜单；别的键（包括打开时松开 OK）不管
    bne     5f
    cmp     r5, #ACT_OK
    bne     99f
    mov     r0, r4
    bl      load_done
    b       99f
5:  cmp     r0, #COPY_PAGE              @ V10 拷贝页：页面已经画出来以后的第一个按键（通常就是打开时松开 OK），或者按 OK → 拷
    bne     3f
    ldr     r1, [r4, #V_COPY]
    cmp     r1, #0
    beq     99f
    cmp     r1, #2
    cmpne   r5, #ACT_OK
    bne     99f
    sub     r1, r1, #1
    mov     r0, r4
    bl      copy_run
    b       99f
3:  cmp     r0, #FAIL_PAGE              @ V10 拷失败页：OK 继续（从卡上读），DISP 关闭（上面已处理）
    bne     4f
    cmp     r5, #ACT_OK
    bne     99f
    mov     r0, r4
    bl      show_tab
    b       99f
4:  cmp     r0, #HINT_PAGE              @ 提示页（卡上没有 AWWW 文件）：只认 OK / DISP 关闭
    bne     2f
    cmp     r5, #ACT_OK
    bne     99f
    b       98f
2:  cmp     r5, #ACT_ADJ_L
    beq     40f
    cmp     r5, #ACT_ADJ_P
    cmpne   r5, #ACT_ADJ_R
    beq     41f
    ldr     r6, [r4, #V_TAB]
    cmp     r6, #TAB_TEX
    beq     60f
    cmp     r6, #TAB_ABOUT
    beq     70f
    cmp     r6, #TAB_CAM
    beq     80f
    cmp     r6, #TAB_SD
    beq     81f
    ldr     r0, [r4, #PAGE_PTR]         @ 胶片 / 收藏
    cmp     r0, #FAV_PAGE               @ 收藏空页：只认 ADJ / DISP（上面已处理）
    beq     99f
3:  cmp     r5, #ACT_UP
    beq     50f
    cmp     r5, #ACT_OK
    beq     55f
    cmp     r5, #ACT_RIGHT
    moveq   r7, #1
    beq     45f
    cmp     r5, #ACT_LEFT
    moveq   r7, #FILMS - 1              @ 往回一格 = 往前 FILMS-1 格
    beq     45f
    b       99f

40: mvn     r1, #0                      @ ADJ 左：上一个标签（V12 定稿：六个，按显示顺序）
    b       42f
41: mov     r1, #1                      @ ADJ 右 / 按：下一个标签
42: mov     r0, r4
    bl      tab_step
    mov     r0, r4
    bl      show_tab
    b       99f
80: mov     r0, r4                      @ V12 定稿：AWWW相机
    mov     r1, r5
    bl      cam_key
    b       99f
81: mov     r0, r4                      @ V12 定稿：关机画面
    mov     r1, r5
    bl      sd_key
    b       99f

45: cmp     r6, #TAB_FAV
    beq     47f
    ldr     r1, [r4, #V_POS]            @ 胶片页：新位置 = (位置 + r7) mod FILMS；读不到就停在原页
    add     r1, r1, r7
    cmp     r1, #FILMS
    subhs   r1, r1, #FILMS
    mov     r0, r4
    bl      goto_pos
    b       99f
47: ldr     r0, [r4, #V_POS]            @ 收藏页：往这个方向找下一卷有星的
    mov     r1, r7
    bl      fav_next
    cmp     r0, #0
    blt     48f
    ldr     r1, [r4, #V_POS]
    cmp     r0, r1
    beq     99f
    mov     r1, r0
    mov     r0, r4
    bl      goto_pos
    b       99f
48: mov     r0, r4                      @ 一卷有星的都没有了 → show_tab 给收藏空页
    bl      show_tab
    b       99f

50: ldr     r0, [r4, #V_POS]            @ ↑：加星 / 去星，只重画
    bl      film_at
    bl      fav_toggle
    mov     r0, r4
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
    b       99f

55: ldr     r0, [r4, #V_POS]            @ OK：装卷（选用这一卷）/ 卸卷（已经是当前这卷 = 取消），菜单不关，只重画标签
    bl      film_at
    mov     r7, r0
    mov     r0, #1                      @ V12 一卷 36 张开着：OK = 上卷（这一卷、从第 1 张起）；卷拍了一半换别的卷 → 提示页；
    bl      roll_get                    @   拍了一半在同一卷上 OK = 不动（不卸卷）
    mov     r8, r0
    tst     r8, #RF_SW
    beq     54f
    bl      rl_mid
    cmp     r0, #0
    beq     52f
    ubfx    r0, r8, #8, #8
    cmp     r0, r7
    beq     57f
    mov     r0, r4                      @ V18：中途换卷 = 作废（确认页，OK 作废后装这一卷）
    mov     r1, r7
    bl      void_ask
    b       99f
52: mov     r0, r4                      @ V13：先问「是否装入这一卷」（dlg_open）
    mov     r1, r7
    bl      dlg_open
    b       99f
54: bl      cur_film
    cmp     r0, r7
    bne     56f
    bl      deselect_film
    b       57f
56: mov     r0, r7
    bl      select_film
57: mov     r0, r4
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
    b       99f

60: bl      is_movie                    @ V12：录像模式下质感页只有"画幅"一项（录像画幅），←→ 换档，↑↓ 不动
    cmp     r0, #0
    beq     58f
    cmp     r5, #ACT_RIGHT
    moveq   r1, #1
    beq     59f
    cmp     r5, #ACT_LEFT
    bne     99f
    mvn     r1, #0
59: mov     r0, #3
    bl      tex_step
    b       66f
58:
    bl      is_raw                      @ V11：RAW / RAW+JPEG 同样（提示页 S0RA）
    cmp     r0, #0
    bne     99f
    ldr     r7, [r4, #V_ITEM]           @ 质感页（OK 不关菜单）
    cmp     r5, #ACT_UP
    bne     62f
    subs    r7, r7, #1
    movlt   r7, #TEX_ITEMS - 1
    b       64f
62: cmp     r5, #ACT_DOWN
    bne     63f
    add     r7, r7, #1
    cmp     r7, #TEX_ITEMS
    movhs   r7, #0
    b       64f
63: cmp     r7, #3                      @ V11：机内画幅不是 3:2 时画幅一项灰掉，←→ 不换档
    bne     67f
    bl      cam32
    cmp     r0, #0
    beq     99f
67: cmp     r5, #ACT_RIGHT
    moveq   r1, #1
    beq     65f
    cmp     r5, #ACT_LEFT
    bne     99f
    mvn     r1, #0
65: mov     r0, r7
    bl      tex_step
    b       66f
64: str     r7, [r4, #V_ITEM]
66: mov     r0, r4
    bl      show_tab
    b       99f

70: ldr     r7, [r4, #V_ABOUT]          @ 关于页（OK 不关菜单）
    cmp     r5, #ACT_UP
    bne     72f
    subs    r7, r7, #1
    movlt   r7, #ABOUT_ITEMS - 1
    b       73f
72: cmp     r5, #ACT_DOWN
    bne     99f
    add     r7, r7, #1
    cmp     r7, #ABOUT_ITEMS
    movhs   r7, #0
73: str     r7, [r4, #V_ABOUT]
    mov     r0, r4
    bl      show_tab
    b       99f

98: mov     r0, r4                      @ OK 关闭
    mov     r1, #EAT_OK
    bl      close_view
99: pop     {r4, r5, r6, r7, r8, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 页面

@ show_tab(r0 = 视图)：按当前标签和位置读页、换上。
show_tab:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     r0, [r4, #V_GBX]            @ V12 定稿：这次打开还没读机内关机图表 → 读、和卡上对账（导入新图）
    cmp     r0, #0
    moveq   r0, r4
    bleq    sd_open
    ldr     r0, [r4, #V_TAB]
    cmp     r0, #TAB_CAM
    beq     40f
    cmp     r0, #TAB_SD
    beq     41f
    cmp     r0, #TAB_FAV
    beq     10f
    cmp     r0, #TAB_TEX
    beq     20f
    cmp     r0, #TAB_ABOUT
    beq     30f
    ldr     r0, [r4, #V_POS]            @ 胶片
    bl      film_name
    b       50f
10: ldr     r0, [r4, #V_POS]            @ 收藏：当前这卷没星就往后找；一卷都没有 → 收藏空页
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    bne     11f
    ldr     r0, [r4, #V_POS]
    mov     r1, #1
    bl      fav_next
    cmp     r0, #0
    movlt   r0, #FAV_PAGE
    blt     60f
    str     r0, [r4, #V_POS]
11: ldr     r0, [r4, #V_POS]
    bl      film_name
    b       50f
20: bl      is_movie                    @ V12：录像模式 → 录像画幅页 S24<档位 A..H>（只有画幅能调，其余四项灰；V11 是灰页 S0VA）
    cmp     r0, #0
    beq     21f
    mov     r0, #3
    bl      tex_get
    add     r0, r0, #'A'
    lsl     r0, r0, #24
    ldr     r1, =('S' | ('2' << 8) | ('4' << 16))
    orr     r0, r0, r1
    b       50f
21:
    bl      is_raw                      @ V11：RAW / RAW+JPEG → 提示页 S0RA（"仅在 JPEG 模式下可用"）
    cmp     r0, #0
    ldrne   r0, =('S' | ('0' << 8) | ('R' << 16) | ('A' << 24))
    bne     50f
    ldr     r5, [r4, #V_ITEM]           @ 质感：S0<项目+1><档位 A..>
    bl      cam32                       @ V11：机内画幅不是 3:2 → 灰显那套 S1..（画幅一行灰）；选到画幅 = S14A
    rsb     r6, r0, #1                  @ r6 = 1：灰显
    cmp     r6, #1
    cmpeq   r5, #3
    ldreq   r0, =('S' | ('1' << 8) | ('4' << 16) | ('A' << 24))
    beq     50f
    mov     r0, r5
    bl      tex_get
    add     r0, r0, #'A'
    lsl     r0, r0, #24
    add     r1, r5, #'1'
    orr     r0, r0, r1, lsl #16
    ldr     r1, =('S' | ('0' << 8))
    orr     r0, r0, r1
    orr     r0, r0, r6, lsl #8          @ '0' | 1 = '1'
    b       50f
30: ldr     r0, [r4, #V_ABOUT]          @ 关于：A0<条目+1>A
    add     r0, r0, #'1'
    lsl     r0, r0, #16
    ldr     r1, =('A' | ('0' << 8) | ('A' << 24))
    orr     r0, r0, r1
    b       50f
40: mov     r0, r4                      @ V12 定稿：AWWW相机 C0<项+1><A..D>（当前胶卷上着卷：先读卷盒）
    bl      cam_name
    b       50f
41: mov     r0, r4                      @ V12 定稿：关机画面 G0<项+1><A..C>（选择画面看某一张：先读缩略图）
    bl      sd_name
50: mov     r1, r0
    mov     r0, r4
    bl      load_for
    cmp     r0, #0
    moveq   r0, #HINT_PAGE              @ 卡上没有或读失败：提示页
60: mov     r1, r0
    mov     r0, r4
    bl      set_page
    pop     {r4, r5, r6, pc}

@ load_for(r0 = 视图, r1 = 文件名) -> r0 = 页面 / 0。V9：每页 412KB（AWP2）。先放掉视图上的旧页（页面指针清 0）再读，
@ 内存里永远只有一页（V8 是先读新页再放旧页，两页同时在内存）。读不到时调用方重显或给提示页。
load_for:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r1, [r4, #PAGE_PTR]
    cmp     r1, #SPECIAL_MAX
    bls     1f
    mov     r0, r4
    mov     r1, #0
    bl      set_page
1:  mov     r0, r5
    ldr     r1, [r4, #V_SRC]
    bl      load_page
    pop     {r4, r5, r6, pc}

@ goto_pos(r0 = 视图, r1 = 胶片显示位置)：读到了才换页、记位置；读不到停在原页。
goto_pos:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r0, r5
    bl      film_name
    mov     r1, r0
    mov     r0, r4
    bl      load_for
    cmp     r0, #0
    beq     8f
    mov     r1, r0
    mov     r0, r4
    bl      set_page
    str     r5, [r4, #V_POS]
    b       9f
8:  ldr     r0, [r4, #PAGE_PTR]         @ V9：读失败时旧页已经放掉了 → 按原位置重显（再不行就是提示页）
    cmp     r0, #0
    moveq   r0, r4
    bleq    show_tab
9:  pop     {r4, r5, r6, pc}

@ film_name(r0 = 显示位置) -> r0 = 文件名 4 个字符 "Rnn" + "A"（小端拼成一个字）
film_name:
    push    {r4, lr}
    bl      film_at
    mov     r1, #'0'
1:  cmp     r0, #10
    subhs   r0, r0, #10
    addhs   r1, r1, #1
    bhs     1b
    add     r0, r0, #'0'
    lsl     r0, r0, #16
    orr     r0, r0, r1, lsl #8
    orr     r0, r0, #'R'
    orr     r0, r0, #('A' << 24)
    pop     {r4, pc}

@ load_page(r0 = 文件名 4 个字符, r1 = 1 先读机内) -> r0 = 页面缓冲 / 0。路径 "C:\AWWW\xxxx.AWP" 在栈上拼（代码区只读）。
@ 先 Exists（第三个参数 0 = 不打日志），再 TryLoadBytes 定长 PAGE_FILE。V10：r1 = 1 时盘符先用 I:（机内），读不到再换 C:。
load_page:
    push    {r4, r5, r6, lr}
    sub     sp, sp, #24
    mov     r4, r0
    mov     r6, r1
    bl      res_get
    subs    r5, r0, #0
    beq     8f
    ldr     r1, =0x415C3A43             @ "C:\A"
    str     r1, [sp]
    ldr     r1, =0x5C575757             @ "WWW\"
    str     r1, [sp, #4]
    str     r4, [sp, #8]
    ldr     r1, =0x5057412E             @ ".AWP"
    str     r1, [sp, #12]
    mov     r1, #0
    str     r1, [sp, #16]
    cmp     r6, #0
    movne   r1, #'I'
    strbne  r1, [sp]
1:  mov     r0, r5
    mov     r1, sp
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    beq     5f
    mov     r0, r5
    mov     r1, sp
    ldr     r2, =PAGE_FILE
    ldr     r3, =TRY_LOAD
    blx     r3
    cmp     r0, #0
    bne     9f
5:  ldrb    r1, [sp]                    @ 机内读不到 → 换卡上再试一次
    cmp     r1, #'I'
    bne     8f
    mov     r1, #'C'
    strb    r1, [sp]
    b       1b
8:  mov     r0, #0
9:  add     sp, sp, #24
    pop     {r4, r5, r6, pc}

@ mark_path(r0 = 20 字节缓冲, r1 = 盘符)：拼 "?:\AWWW\PAGES.V19"（V19：关于、关机说明页换了，机内是 V18 那套时要重拷）。只改 r1–r3。
mark_path:
    ldr     r2, =0x415C3A00             @ "?:\A"
    orr     r2, r2, r1
    str     r2, [r0]
    ldr     r2, =0x5C575757             @ "WWW\"
    str     r2, [r0, #4]
    ldr     r2, =0x45474150             @ "PAGE"
    str     r2, [r0, #8]
    ldr     r2, =0x31562E53             @ "S.V1"
    str     r2, [r0, #12]
    mov     r2, #'9'
    str     r2, [r0, #16]
    bx      lr

@ src_check(r0 = 视图) -> r0 = 1：要拷进相机（V_COPY = 1）。机内有标记文件 → V_SRC = 1（先读机内）；
@ 没有：这个菜单对象拷失败过就算了；卡上有标记文件（这一套完整）→ 要拷。卡上没有标记（旧版文件夹）就照旧只读卡。
src_check:
    push    {r4, r5, lr}
    sub     sp, sp, #20
    mov     r4, r0
    mov     r0, #0
    str     r0, [r4, #V_SRC]
    str     r0, [r4, #V_COPY]
    bl      res_get
    subs    r5, r0, #0
    beq     8f
    mov     r0, sp
    mov     r1, #'I'
    bl      mark_path
    mov     r0, r5
    mov     r1, sp
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    movne   r0, #1
    strne   r0, [r4, #V_SRC]
    bne     8f
    ldr     r0, [r4, #V_CFAIL]
    cmp     r0, #0
    bne     8f
    mov     r0, sp
    mov     r1, #'C'
    bl      mark_path
    mov     r0, r5
    mov     r1, sp
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    beq     8f
    mov     r0, #1
    str     r0, [r4, #V_COPY]
    b       9f
8:  mov     r0, #0
9:  add     sp, sp, #20
    pop     {r4, r5, pc}

@ copy_run(r0 = 视图, r1 = 拷贝页先画过 0/1)：一次拷完（界面任务里同步做，约 10 秒；原厂没有任务看门狗）。
@ 成功 → 以后先读机内，按当前标签显示；失败 → 失败页，这个菜单对象不再自动重拷，照常读卡。
copy_run:
    push    {r4, lr}
    mov     r4, r0
    mov     r0, #0
    str     r0, [r4, #V_COPY]
    mov     r0, r1
    bl      copy_all
    cmp     r0, #0
    beq     8f
    mov     r0, #1
    str     r0, [r4, #V_SRC]
    mov     r0, r4
    bl      show_tab
    pop     {r4, pc}
8:  mov     r0, #1
    str     r0, [r4, #V_CFAIL]
    mov     r0, r4
    mov     r1, #FAIL_PAGE
    bl      set_page
    pop     {r4, pc}

@ copy_all(r0 = 拷贝页先画过 0/1) -> r0 = 1 成功 / 0 失败。卡上 AWWW\ 的 PAGE_COUNT 张页面逐张：TryLoadBytes 从 C: 读进内存池
@ （和翻页读页同一个函数、同样大小，内存里只有这一块），同一个路径把盘符改成 I: 用原厂加锁 Write 写进机内，放掉；
@ 全部成功后最后拷标记文件 PAGES.V10，再 Exists 一次确认。中途断电 / 拔卡：没有标记文件，下次照旧读卡、重拷（已有的文件覆盖）。
@ 诊断 DG_COPY 见常量。
copy_all:
    push    {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub     sp, sp, #28
    mov     r11, r0
    bl      now_ms
    str     r0, [sp, #24]
    mov     r9, #0
    mov     r8, #0xE0
    bl      res_get
    subs    r10, r0, #0
    beq     80f
    ldr     r1, =0x5C575757             @ "WWW\"
    str     r1, [sp, #4]
    ldr     r1, =0x5057412E             @ ".AWP"
    str     r1, [sp, #12]
    mov     r1, #0
    str     r1, [sp, #16]
10: cmp     r9, #PAGE_COUNT
    bhs     40f
    ldr     r1, =BASE + (page_names - blob_start)
    ldr     r1, [r1, r9, lsl #2]
    str     r1, [sp, #8]
    ldr     r1, =0x415C3A43             @ "C:\A"
    str     r1, [sp]
    mov     r8, #0xE1
    mov     r0, r10
    mov     r1, sp
    ldr     r2, =PAGE_FILE
    ldr     r3, =TRY_LOAD
    blx     r3
    subs    r5, r0, #0
    beq     80f
    bl      copy_one
    mov     r8, #0xE2
    cmp     r0, #0
    beq     80f
    add     r9, r9, #1
    bl      now_ms
    ldr     r1, [sp, #24]
    sub     r0, r0, r1
    ldr     r1, =COPY_MAX_MS
    cmp     r0, r1
    mov     r8, #0xE3
    bhi     80f
    b       10b
40: mov     r7, #0                      @ V12 定稿：卷盒 K01A.CAN–K52A.CAN（同样从 C: 读、写 I:；E5 读 / E6 写失败）。
    ldr     r1, =0x4E41432E             @ ".CAN"   关机图不在这里拷了（菜单打开时从 AWWW_SHUTDOWN\ 导入，src/v13_menu.s）
    str     r1, [sp, #12]
41: cmp     r7, #CAN_COUNT
    bhs     45f
    add     r7, r7, #1
    mov     r0, r7
    bl      two_dig
    lsl     r0, r0, #8
    orr     r0, r0, #'K'
    orr     r0, r0, #('A' << 24)
    str     r0, [sp, #8]
    ldr     r1, =0x415C3A43             @ "C:\A"
    str     r1, [sp]
    mov     r8, #0xE5
    mov     r0, r10
    mov     r1, sp
    ldr     r2, =CAN_FILE
    ldr     r3, =TRY_LOAD
    blx     r3
    subs    r5, r0, #0
    beq     80f
    mov     r1, #'I'
    strb    r1, [sp]
    mov     r0, r10
    mov     r1, sp
    mov     r2, r5
    ldr     r3, =CAN_FILE
    ldr     ip, =WRITE_LOCKED
    blx     ip
    mov     r6, r0
    mov     r0, r10
    mov     r1, r5
    ldr     r3, =FREE_BYTES
    blx     r3
    mov     r8, #0xE6
    cmp     r6, #0
    beq     80f
    b       41b
45:
    mov     r8, #0xE4                   @ 标记文件：卡上的读出来（小内存池）写进机内
    mov     r0, sp
    mov     r1, #'C'
    bl      mark_path
    mov     r0, r10
    mov     r1, sp
    mov     r2, #MARK_LEN
    ldr     r3, =TRY_LOAD
    blx     r3
    subs    r5, r0, #0
    beq     80f
    mov     r6, #MARK_LEN
    bl      copy_one
    cmp     r0, #0
    beq     80f
    mov     r0, r10
    mov     r1, sp
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    movne   r8, #0xA0
80: bl      now_ms
    ldr     r1, [sp, #24]
    sub     r0, r0, r1
    ldr     r1, =0xFFFF
    cmp     r0, r1
    movhi   r0, r1
    cmp     r9, #127                    @ V18：128 页起张数会顶到第 15 位（先画过），封顶 127（只是诊断）
    movhi   r2, #127
    movls   r2, r9
    orr     r1, r8, r2, lsl #8
    orr     r1, r1, r11, lsl #15
    orr     r1, r1, r0, lsl #16
    mov     r0, #DG_COPY
    bl      dg_put
    cmp     r8, #0xA0
    moveq   r0, #1
    movne   r0, #0
    add     sp, sp, #28
    pop     {r4, r5, r6, r7, r8, r9, r10, r11, pc}

@ copy_one：copy_all 的一步。r5 = 读来的缓冲，r10 = Resource，sp 上是 C: 的路径（调用者的栈：本函数不压栈改 sp 之前先算好），
@ 大小 = PAGE_FILE，或者 r5 对应标记文件时由调用者先把 r6 = MARK_LEN（r9 = PAGE_COUNT 时）。
@ 盘符改成 I:，Write，放掉缓冲。-> r0 = Write 的结果。
copy_one:
    push    {r4, lr}
    add     r4, sp, #8                  @ 调用者的 sp（本函数压了 2 个字）
    mov     r1, #'I'
    strb    r1, [r4]
    ldr     r3, =PAGE_FILE
    cmp     r9, #PAGE_COUNT
    movhs   r3, r6
    mov     r0, r10
    mov     r1, r4
    mov     r2, r5
    ldr     ip, =WRITE_LOCKED
    blx     ip
    mov     r4, r0
    mov     r0, r10
    mov     r1, r5
    ldr     r3, =FREE_BYTES
    blx     r3
    mov     r0, r4
    pop     {r4, pc}

@ ---------------------------------------------------------------------------
@ V12 关机图（reports/v11-plan.md 22.5）。原厂关机控制器 0x5319F180 按版本选图号（普通机 = 2 GoodBye.jpg），
@ 在 0x5319F234 调原厂画 JPEG 0x5322E4A8(r0, 图号, r2, r3)；它从 .data 里的表 GB_TAB[图号] 取 {宽 | 高 << 16, 路径}，
@ 路径交给原厂 Resource（GetFileSize → LoadBytes，和读页面同一套，认 I: / C:；读不到走错误返回，不断言）。
@ 表在 .data（运行时 0x55000000 起，可写）。我们只在这一次调用期间把那一项换成 gb_entry，调完换回去。

@ gb_draw：替换 0x5319F234 的 bl 0x5322E4A8（参数原样）。I:\AWWW\GOODBYE.JPG 大小在 [GB_MIN, GB_MAX] 才换表项；
@ 否则（没拷过、占位、读不到 Resource）原样调原厂。路径放在代码区（原厂把路径指针记下、之后才读文件，不能放栈上）。
gb_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, r2
    mov     r7, r3
    mov     r10, #0
    cmp     r5, #GB_IDS
    bhs     6f
    bl      res_get
    cmp     r0, #0
    beq     6f
    ldr     r1, =BASE + (gb_path - blob_start)
    mov     r2, #0
    ldr     r3, =GB_SIZE
    blx     r3
    ldr     r1, =GB_MIN
    cmp     r0, r1
    blo     6f
    ldr     r1, =GB_MAX
    cmp     r0, r1
    bhi     6f
    ldr     r8, =GB_TAB
    add     r8, r8, r5, lsl #2
    ldr     r9, [r8]
    ldr     r1, =BASE + (gb_entry - blob_start)
    str     r1, [r8]
    mov     r10, #1
6:  mov     r0, r4
    mov     r1, r5
    mov     r2, r6
    mov     r3, r7
    ldr     ip, =GB_DRAW
    blx     ip
    cmp     r10, #0
    strne   r9, [r8]
    pop     {r4, r5, r6, r7, r8, r9, r10, pc}

    .ltorg
    .p2align 2
gb_entry:
    .word   PAGE_W | (PAGE_H << 16)
    .word   BASE + (gb_path - blob_start)
gb_path:
    .asciz  "I:\\AWWW\\GOODBYE.JPG"
    .p2align 2

@ ---------------------------------------------------------------------------
@ V12 回放胶片图标（写）：reports/v11-plan.md 22.7。原厂写文件器的 makernote 条目开机一次建好、拍照复用；每拍一张，
@ PentaxMakernoteEntryDataSetter 0x53606738(this, 条目) 按标签走内嵌跳转表（0x53606768 + 标签×4）给条目填值。
@ 0x208 的原厂分支 0x53607C5C：从拍摄信息 [this+0x18] + 0x71A90 拷 30 字节（样张全 0）。build_v13.py 把跳转表这一格换成 mn_set：
@ V17：真机这一格原厂不是全 0（284 张照片都是第 26–27 字节 3F 0F、其余 0；V12 设计时看的数据全 0），V12–V16 要求 30 字节全 0 → 一张都没写，
@   回放图标从没出来（机主 V15 / V16 反馈）。V17 只看我们用的前 MN_OURS（12）字节是不是 0，后面原厂的字节原样留着。
@ 照原厂拷一遍；拷完前 12 字节全 0、类型 7、主记录单例已构造、装了 AWWW 胶片 → 填
@   [0..3] "AWWW"  [4] 版本 1  [5] 胶片号  [6..10] 质感五项档位  其余 0（[11] 留给一卷 36 张）；
@ 原厂拷进来前 12 字节不是全 0 就不动。最后回原厂分支的收尾 0x53607C74（mov r0, #1；按原厂栈帧返回）。
@ 进来时：r4 = 条目，r5 = this，栈是 0x53606738 压完 {r4, r5, fp, ip, lr, pc} 的样子；r0–r3、ip、lr 可用，别的要自己保存。
mn_set:
    ldr     r1, [r5, #0x18]
    add     r1, r1, #0x71000
    add     r1, r1, #0xA90
    mov     r0, r4
    ldr     r2, [r4, #8]
    ldr     ip, =MN_SETBYTES
    blx     ip
    push    {r6, r7}
    ldrh    r1, [r4, #6]
    cmp     r1, #7
    bne     9f
    ldr     r1, [r4, #8]
    cmp     r1, #MN_LEN
    bne     9f
    ldr     r6, [r4, #0x10]
    cmp     r6, #0
    beq     9f
    mov     r1, #0
    mov     r2, #0
1:  ldrb    r3, [r6, r1]
    orr     r2, r2, r3
    add     r1, r1, #1
    cmp     r1, #MN_OURS                @ V17：只看我们用的前 12 字节（V16 是整 30 字节）
    blo     1b
    cmp     r2, #0                      @ 原厂在这 12 字节里有数据：不动
    bne     9f
    ldr     r0, =UD_GUARD
    ldr     r0, [r0]
    tst     r0, #1
    beq     9f
    bl      cur_film
    cmp     r0, #0
    beq     9f
    strb    r0, [r6, #5]
    mov     r0, #'A'
    strb    r0, [r6]
    mov     r0, #'W'
    strb    r0, [r6, #1]
    strb    r0, [r6, #2]
    strb    r0, [r6, #3]
    mov     r0, #MN_VER
    strb    r0, [r6, #4]
    mov     r7, #0
2:  mov     r0, r7
    bl      tex_get
    add     r1, r6, r7
    strb    r0, [r1, #6]
    add     r7, r7, #1
    cmp     r7, #TEX_ITEMS
    blo     2b
9:  pop     {r6, r7}
    ldr     pc, =MN_SET_DONE

@ set_page(r0 = 视图, r1 = 新页面 / 特殊值 / 0)：换上、标脏重画，最后释放旧页（特殊值不释放；新旧相同不释放）。
set_page:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     r5, [r4, #PAGE_PTR]
    str     r1, [r4, #PAGE_PTR]
    cmp     r1, r5
    moveq   r5, #0
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
    cmp     r5, #SPECIAL_MAX
    bls     9f
    bl      res_get
    cmp     r0, #0
    beq     9f
    mov     r1, r5
    ldr     r3, =FREE_BYTES
    blx     r3
9:  pop     {r4, r5, r6, pc}

@ res_get() -> r0 = Resource 对象（[单例 + 4]），可能为 0
res_get:
    push    {r4, lr}
    ldr     r3, =RES_GET
    blx     r3
    cmp     r0, #0
    ldrne   r0, [r0, #4]
    pop     {r4, pc}

@ ---------------------------------------------------------------------------
@ 视图

@ find_view() -> r0 = 根视图子视图表里虚表是我们的那一个 / 0，r1 = 根视图 / 0
find_view:
    ldr     r1, =LVC_SLOT
    ldr     r1, [r1]
    cmp     r1, #0
    beq     8f
    ldr     r1, [r1, #ROOT_OFF]
    cmp     r1, #0
    beq     8f
    ldr     r2, [r1, #KIDS_BEGIN]
    ldr     r3, [r1, #KIDS_END]
    cmp     r2, #0
    beq     9f
    ldr     ip, =BASE + (awww_vtable - blob_start)
1:  cmp     r2, r3
    bhs     9f
    ldr     r0, [r2], #4
    cmp     r0, #0
    beq     1b
    ldr     r0, [r0]
    cmp     r0, ip
    bne     1b
    ldr     r0, [r2, #-4]
    bx      lr
8:  mov     r1, #0
9:  mov     r0, #0
    bx      lr

@ attach(r0 = 根视图) -> r0 = 新视图（隐藏，字段初始化：胶片标签、第 0 卷）/ 0
attach:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r0, #OBJ_SIZE
    ldr     r3, =OP_NEW
    blx     r3
    subs    r6, r0, #0
    beq     9f
    sub     sp, sp, #8
    ldr     r3, =PAGE_H
    str     r3, [sp]
    mov     r0, r6
    mov     r1, #0
    mov     r2, #0
    ldr     r3, =PAGE_W
    ldr     ip, =GROUPVIEW_CTOR
    blx     ip
    add     sp, sp, #8
    ldr     r0, =BASE + (awww_vtable - blob_start)
    str     r0, [r6]
    mov     r0, #0
    strb    r0, [r6, #0xA1]             @ V11c：叶子 → 原厂局部重画每轮都画（菜单在最后，每轮最后盖一遍）。原厂局部重画不看重叠：
                                        @ 下面的原厂视图（水平仪、信息条…）一更新就清掉自己那块再画，菜单不是叶子就不跟着补，
                                        @ 那几帧菜单上露出取景 / 原厂图标 = 闪（机主 V11 / V11b："开机按OK，或者等会按OK，又会闪"）
    str     r0, [r6, #PAGE_PTR]
    str     r0, [r6, #V_POS]
    str     r0, [r6, #V_ITEM]
    str     r0, [r6, #V_ABOUT]
    mov     r0, #TAB_FILM
    str     r0, [r6, #V_TAB]
    mov     r0, #0                      @ 其余字段清零
    add     r1, r6, #V_FREE
    add     r2, r6, #OBJ_SIZE
1:  str     r0, [r1], #4
    cmp     r1, r2
    blo     1b
    mov     r0, #DG_ATTACH              @ 诊断：新建次数（V15：根视图地址不再记，字 13 给快门诊断）
    bl      dg_inc
    mov     r0, r4                      @ 根视图->AddChild(视图)：加在最上层
    mov     r1, r6
    ldr     r3, [r4]
    ldr     r3, [r3, #0x30]
    blx     r3
    mov     r0, r6
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
9:  mov     r0, r6
    pop     {r4, r5, r6, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 主记录

@ user_rec() -> r0 = 主记录 / 0，r1 = 用户设置对象
user_rec:
    push    {r4, lr}
    ldr     r3, =USERDATA_GET
    blx     r3
    mov     r1, r0
    cmp     r0, #0
    ldrne   r0, [r0, #4]
    pop     {r4, pc}

@ is_movie() -> r0 = 1：录像模式（主记录 +0x44 ≠ 0；jpeg_tex 也按这个字节不处理）；没有主记录 = 0。
is_movie:
    push    {r4, lr}
    bl      user_rec
    cmp     r0, #0
    ldrbne  r0, [r0, #0x44]
    cmp     r0, #0
    movne   r0, #1
    pop     {r4, pc}

@ is_raw() -> r0 = 1：文件格式是 RAW 或 RAW+JPEG。原厂：主记录 +0x4C0 = 用户设的格式（0 JPEG / 1 RAW / 2 RAW+JPEG，取值 0x53245254），
@ +0x114 = 强制格式（0 / 1 / 2 同上，3 = 不强制；取值 0x53243F9C）。强制不是 3 就按强制的算。没有主记录 = 0。只改 r0–r3、ip。
is_raw:
    push    {r4, lr}
    bl      user_rec
    cmp     r0, #0
    popeq   {r4, pc}
    ldrb    r1, [r0, #REC_FORM_FORCE]
    cmp     r1, #3
    ldrbhs  r1, [r0, #REC_FORM]
    cmp     r1, #0
    movne   r0, #1
    moveq   r0, #0
    pop     {r4, pc}

@ is_recording() -> r0 = 1：录像模式、而且原厂录像状态不是 0。只改 r0–r3、ip。
@ 依据（静态，V11.1 重查）：录像流程单例 0x5506A090（取对象 0x533E8904），+0x18 指向录像记录对象，+0x1120 是录制状态：
@ 消息 0x42410805 → 1（0x533E6C44，同时向三个监听者广播状态）、0x2C480804 → 2、0x2C480A05 → 3、0x2C480806 → 0（0x533E6CF4）；
@ 初始化 0x533EE858 写 0。原厂 0x533F1870 把 1 / 3 当"忙"，0x53408870 把 2 当"在录"。所以 1–3 都算正在录（含开 / 停过渡）。
@ 单例没构造或记录对象为空就当没在录。V11 用的拍摄模型 +0x8A4/+0x8A5 真机录制中没起作用（机主 V11 实测），已去掉。
is_recording:
    push    {r4, lr}
    bl      is_movie
    cmp     r0, #0
    beq     9f
    bl      rec_state
    cmp     r0, #0
    movne   r0, #1
9:  pop     {r4, pc}

@ rec_state() -> r0 = 原厂录制状态（0–3；单例没构造 / 记录对象为空 = 0）。不看是不是录像模式。只改 r0、r1。
rec_state:
    ldr     r1, =MREC_GUARD
    ldr     r1, [r1]
    tst     r1, #1
    moveq   r0, #0
    bxeq    lr
    ldr     r1, =MREC_OBJ
    ldr     r1, [r1, #0x18]
    cmp     r1, #0
    moveq   r0, #0
    bxeq    lr
    add     r1, r1, #0x1000
    ldr     r0, [r1, #MREC_STATE - 0x1000]
    and     r0, r0, #3
    bx      lr

@ rec_mark()：DG_LOAD 第 30 位置 1（录制中按 OK 被拦下过；下次打开时保留）。只改 r0–r3、ip。
rec_mark:
    push    {r4, lr}
    mov     r0, #DG_LOAD
    bl      dg_get
    orr     r1, r0, #0x40000000
    mov     r0, #DG_LOAD
    bl      dg_put
    pop     {r4, pc}

@ diag_clear(r0 = 主记录)：V4D / V5D 留下的诊断记录整组清零（标志最后清）。只改 r1–r3。
diag_clear:
    ldrb    r1, [r0, #DIAG_MAGIC_OFF]
    cmp     r1, #DIAG_MAGIC
    bxne    lr
    ldr     r1, =BASE + (diag_bytes - blob_start)
    mov     r2, #0
1:  ldrb    r3, [r1], #1
    cmp     r3, #0
    bxeq    lr
    strb    r2, [r0, r3]
    b       1b

@ cur_film() -> r0 = 当前组选中的胶片号 1..FILMS / 0。
@ 拟合胶片：当前组色调 = 标准且影子胶片号有效；理光正片 / 负片 / 高反差黑白：当前组色调就是原厂那个模式。
cur_film:
    push    {r4, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    ldrb    r1, [r4, #0x1C0]            @ V8：录像也用胶片色，这里不再排除录像（选 / 取消在录像里仍然不动）
    cmp     r1, #2
    bhi     8f
    add     r2, r4, r1, lsl #1
    ldrb    r2, [r2, #0x1C2]
    mov     r0, #1
    cmp     r2, #TONE_POSITIVE
    beq     6f
    mov     r0, #2
    cmp     r2, #TONE_NEGATIVE
    beq     6f
    mov     r0, #31
    cmp     r2, #TONE_HICON
    beq     6f
    cmp     r2, #TONE_STD
    bne     8f
    bl      film_valid
    cmp     r0, #0
    beq     8f
    add     r2, r4, r1
    ldrb    r0, [r2, #FILM_OFF]
    cmp     r0, #3
    blo     8f
    cmp     r0, #FILMS
    bhi     8f
    cmp     r0, #31
    popne   {r4, pc}
8:  mov     r0, #0
    pop     {r4, pc}
@ V11：原厂的正片 / 负片 / 高反差黑白，只有是 AWWW 装的（这一组胶片号 = 1 / 2 / 31）才算 AWWW 胶片；
@ 在原厂菜单里切过去的不算（原厂改色调时钩子会清掉胶片号）。
6:  mov     ip, r0                      @ 要比的胶片号放 ip（film_valid 改 r0、r3）
    bl      film_valid
    cmp     r0, #0
    beq     8b
    add     r2, r4, r1
    ldrb    r0, [r2, #FILM_OFF]
    cmp     r0, ip
    bne     8b
    pop     {r4, pc}

@ film_valid(r4 = 主记录) -> r0 = 1 / 0。只改 r0、r3。
film_valid:
    ldrb    r0, [r4, #FILM_MAGIC_OFF]
    cmp     r0, #FILM_MAGIC
    bne     8f
    ldrb    r0, [r4, #FILM_OFF]
    ldrb    r3, [r4, #FILM_OFF + 1]
    eor     r0, r0, r3
    ldrb    r3, [r4, #FILM_OFF + 2]
    eor     r0, r0, r3
    eor     r0, r0, #FILM_SALT
    ldrb    r3, [r4, #FILM_SUM_OFF]
    cmp     r0, r3
    moveq   r0, #1
    bxeq    lr
8:  mov     r0, #0
    bx      lr

@ film_seal(r4 = 主记录)：写标志字节和校验。只改 r0、r3。
film_seal:
    mov     r0, #FILM_MAGIC
    strb    r0, [r4, #FILM_MAGIC_OFF]
    ldrb    r0, [r4, #FILM_OFF]
    ldrb    r3, [r4, #FILM_OFF + 1]
    eor     r0, r0, r3
    ldrb    r3, [r4, #FILM_OFF + 2]
    eor     r0, r0, r3
    eor     r0, r0, #FILM_SALT
    strb    r0, [r4, #FILM_SUM_OFF]
    bx      lr

@ film_init(r4 = 主记录)：标志或校验不对（出厂时空位里是残留）就把三组胶片号清零再封好。只改 r0、r3。
film_init:
    push    {lr}
    bl      film_valid
    cmp     r0, #0
    popne   {pc}
    strb    r0, [r4, #FILM_OFF]
    strb    r0, [r4, #FILM_OFF + 1]
    strb    r0, [r4, #FILM_OFF + 2]
    bl      film_seal
    pop     {pc}

@ select_film(r0 = 胶片号 1..FILMS)：
@ 理光正片 / 负片 / 高反差黑白 → 当前组色调写成原厂的 17 / 22 / 16（写函数的钩子顺带清掉这一组的胶片号）；
@ 拟合胶片 → 记上新胶片号，在"正在选胶片"标志下写 鲜艳 12 → 标准 11（V2–V5D 真机验证过的做法）。
select_film:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r5, r0
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    mov     r6, r1
    bl      is_recording                @ V11：录像预览时可以换卷，只有正在录制时不动（V2–V10 是录像模式一律不动）
    cmp     r0, #0
    bne     9f
    ldrb    r8, [r4, #0x1C0]
    cmp     r8, #2
    bhi     9f
    ldr     r7, =TONE_STORE0
    add     r7, r7, r8, lsl #5
    mov     r1, #TONE_STD
    cmp     r5, #1
    moveq   r1, #TONE_POSITIVE
    cmp     r5, #2
    moveq   r1, #TONE_NEGATIVE
    cmp     r5, #31
    moveq   r1, #TONE_HICON
    cmp     r1, #TONE_STD
    beq     5f
    mov     ip, r1                      @ V11：原厂模式也记上胶片号（1 / 2 / 31），标志下写色调，钩子不清
    bl      film_init                   @ （film_init / film_seal 只改 r0、r3，ip 保留）
    add     r0, r4, r8
    strb    r5, [r0, #FILM_OFF]
    bl      film_seal
    mov     r0, #SEL_FLAG
    strb    r0, [r4, #SEL_FLAG_OFF]
    mov     r0, r6
    mov     r1, ip
    blx     r7
    b       7f
5:  bl      film_init                   @ 和 V5D 一样（真机验证过）：先记胶片号、置标志，再写 12 → 11
    add     r0, r4, r8
    strb    r5, [r0, #FILM_OFF]
    bl      film_seal
    mov     r0, #SEL_FLAG
    strb    r0, [r4, #SEL_FLAG_OFF]
    mov     r0, r6
    mov     r1, #TONE_KICK
    blx     r7
    mov     r0, r6
    mov     r1, #TONE_STD
    blx     r7
7:  bl      user_rec
    cmp     r0, #0
    movne   r1, #0
    strbne  r1, [r0, #SEL_FLAG_OFF]
9:  pop     {r4, r5, r6, r7, r8, pc}

@ deselect_film()：回到标准、不带胶片。当前是拟合胶片：写 鲜艳 12 → 标准 11（钩子照常清胶片号）；原厂模式：直接写标准。
deselect_film:
    push    {r4, r5, r6, r7, r8, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    mov     r6, r1
    bl      is_recording                @ V11：录像预览时可以换卷，只有正在录制时不动（V2–V10 是录像模式一律不动）
    cmp     r0, #0
    bne     9f
    ldrb    r8, [r4, #0x1C0]
    cmp     r8, #2
    bhi     9f
    ldr     r7, =TONE_STORE0
    add     r7, r7, r8, lsl #5
    mov     r0, #0
    strb    r0, [r4, #SEL_FLAG_OFF]
    add     r2, r4, r8, lsl #1
    ldrb    r2, [r2, #0x1C2]
    cmp     r2, #TONE_STD
    bne     5f
    mov     r0, r6
    mov     r1, #TONE_KICK
    blx     r7
5:  mov     r0, r6
    mov     r1, #TONE_STD
    blx     r7
9:  pop     {r4, r5, r6, r7, r8, pc}

@ 原厂改色调时清掉这一组的胶片号（0x5327B3A4 / B3C4 / B3E4 的 strb r1,[r3,#0x1c2/4/6] → bl tone_store_hookN）。
@ 进 r3 = 主记录、r1 = 新色调；原样写色调；主记录 +0xF = 0x5A（我们自己在选）就不清。除记录字节外寄存器全部保持。
tone_store_hook0:
    strb    r1, [r3, #0x1C2]
    push    {r0, r2, r3, r4, lr}
    mov     r2, #0
    b       1f
tone_store_hook1:
    strb    r1, [r3, #0x1C4]
    push    {r0, r2, r3, r4, lr}
    mov     r2, #1
    b       1f
tone_store_hook2:
    strb    r1, [r3, #0x1C6]
    push    {r0, r2, r3, r4, lr}
    mov     r2, #2
1:  ldrb    r0, [r3, #SEL_FLAG_OFF]
    cmp     r0, #SEL_FLAG
    popeq   {r0, r2, r3, r4, pc}
    mov     r4, r3
    bl      film_init
    add     r3, r4, r2
    mov     r0, #0
    strb    r0, [r3, #FILM_OFF]
    bl      film_seal
    pop     {r0, r2, r3, r4, pc}

@ 恢复设置（拍摄设置部分）：0x5327A0FC 的 bl RESET_SHOOT → bl reset_hook。先跑原厂，再把 8 份记录的胶片号作废。
@ 收藏和质感设置不清（和 GR1 一样，恢复设置只管拍摄参数）。
reset_hook:
    push    {r4, r5, r6, lr}
    mov     r6, r0
    ldr     r3, =RESET_SHOOT
    blx     r3
    mov     r5, #4
1:  ldr     r4, [r6, r5]
    cmp     r4, #0
    movne   r0, #0
    strbne  r0, [r4, #FILM_MAGIC_OFF]
    strbne  r0, [r4, #SEL_FLAG_OFF]
    add     r5, r5, #4
    cmp     r5, #0x24
    blo     1b
    pop     {r4, r5, r6, pc}

@ ---------------------------------------------------------------------------
@ 胶片顺序和收藏

@ film_at(r0 = 显示位置) -> r0 = 胶片号。只改 r0、r1。
film_at:
    ldr     r1, =BASE + (film_order - blob_start)
    ldrb    r0, [r1, r0]
    bx      lr

@ pos_of(r0 = 胶片号) -> r0 = 显示位置 / -1。只改 r0–r2。
pos_of:
    ldr     r1, =BASE + (film_order - blob_start)
    mov     r2, #0
1:  ldrb    r3, [r1, r2]
    cmp     r3, r0
    moveq   r0, r2
    bxeq    lr
    add     r2, r2, #1
    cmp     r2, #FILMS
    blo     1b
    mvn     r0, #0
    bx      lr

@ fav_valid(r4 = 主记录) -> r0 = 1 / 0。只改 r0–r2、ip。
fav_valid:
    ldrb    r0, [r4, #FAV_MAGIC_OFF]
    cmp     r0, #FAV_MAGIC
    movne   r0, #0
    bxne    lr
    push    {lr}
    bl      fav_sum
    ldrb    r1, [r4, #FAV_SUM_OFF]
    cmp     r0, r1
    moveq   r0, #1
    movne   r0, #0
    pop     {pc}

@ fav_sum(r4 = 主记录) -> r0 = 七个字节异或 ^ FAV_SALT。只改 r0–r2、ip。
fav_sum:
    mov     r0, #FAV_SALT
    ldr     r1, =BASE + (fav_offs - blob_start)
    mov     r2, #FAV_BYTES
1:  ldrb    ip, [r1], #1
    ldrb    ip, [r4, ip]
    eor     r0, r0, ip
    subs    r2, r2, #1
    bne     1b
    bx      lr

@ fav_test(r0 = 胶片号) -> r0 = 1 有星 / 0
fav_test:
    push    {r4, r5, r6, lr}
    sub     r5, r0, #1
    cmp     r5, #FILMS
    bhs     8f
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    bl      fav_valid
    cmp     r0, #0
    beq     8f
    ldr     r1, =BASE + (fav_offs - blob_start)
    ldrb    r1, [r1, r5, lsr #3]
    ldrb    r1, [r4, r1]
    and     r2, r5, #7
    lsr     r1, r1, r2
    and     r0, r1, #1
    pop     {r4, r5, r6, pc}
8:  mov     r0, #0
    pop     {r4, r5, r6, pc}

@ fav_toggle(r0 = 胶片号)：加星 / 去星。空位里是残留（标志或校验不对）就先清零。
fav_toggle:
    push    {r4, r5, r6, lr}
    sub     r5, r0, #1
    cmp     r5, #FILMS
    bhs     9f
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    bl      fav_valid
    cmp     r0, #0
    bne     2f
    ldr     r1, =BASE + (fav_offs - blob_start)
    mov     r2, #FAV_BYTES
1:  ldrb    r3, [r1], #1
    strb    r0, [r4, r3]
    subs    r2, r2, #1
    bne     1b
2:  ldr     r1, =BASE + (fav_offs - blob_start)
    ldrb    r1, [r1, r5, lsr #3]
    ldrb    r3, [r4, r1]
    and     r2, r5, #7
    mov     r0, #1
    eor     r3, r3, r0, lsl r2
    strb    r3, [r4, r1]
    mov     r0, #FAV_MAGIC
    strb    r0, [r4, #FAV_MAGIC_OFF]
    bl      fav_sum
    strb    r0, [r4, #FAV_SUM_OFF]
9:  pop     {r4, r5, r6, pc}

@ fav_next(r0 = 起点位置, r1 = 步长 1 / FILMS-1) -> r0 = 往这个方向第一卷有星的位置（最后才回到起点自己）/ -1
fav_next:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, #FILMS
1:  add     r4, r4, r5
    cmp     r4, #FILMS
    subhs   r4, r4, #FILMS
    mov     r0, r4
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    movne   r0, r4
    popne   {r4, r5, r6, pc}
    subs    r6, r6, #1
    bne     1b
    mvn     r0, #0
    pop     {r4, r5, r6, pc}

@ fav_count(r0 = 当前位置) -> r0 = 收藏几卷，r1 = 当前是第几卷（按显示顺序；当前没星 → 0）
fav_count:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, #0
    mov     r6, #0
    mov     r7, #0
    mov     r8, #0
1:  mov     r0, r5
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    beq     2f
    add     r6, r6, #1
    cmp     r5, r4
    addls   r7, r7, #1
    moveq   r8, #1
2:  add     r5, r5, #1
    cmp     r5, #FILMS
    blo     1b
    mov     r0, r6
    cmp     r8, #0
    movne   r1, r7
    moveq   r1, #0
    pop     {r4, r5, r6, r7, r8, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 质感设置

@ tex_valid(r4 = 主记录) -> r0 = 1（V11 五项校验对）/ 2（V10 四项校验对：+0x57 还是 V7 漏光留下的旧值，暗角当 0）/ 0。
@ +0x57 = 0 时两种一样，返回 1。只改 r0–r2、ip。
tex_valid:
    ldrb    r0, [r4, #TEX_MAGIC_OFF]
    cmp     r0, #TEX_MAGIC
    movne   r0, #0
    bxne    lr
    push    {lr}
    bl      tex_sum
    ldrb    r1, [r4, #TEX_SUM_OFF]
    cmp     r0, r1
    moveq   r0, #1
    popeq   {pc}
    ldrb    r2, [r4, #0x57]             @ 去掉暗角那一项 = V10 的四项校验
    eor     r0, r0, r2
    cmp     r0, r1
    moveq   r0, #2
    movne   r0, #0
    pop     {pc}

@ tex_sum(r4 = 主记录) -> r0 = 五项档位异或 ^ TEX_SALT（V10 是四项；+0x57 = 0 时两者相同）。只改 r0–r2、ip。
tex_sum:
    mov     r0, #TEX_SALT
    ldr     r1, =BASE + (tex_offs - blob_start)
    mov     r2, #TEX_ITEMS
1:  ldrb    ip, [r1], #1
    ldrb    ip, [r4, ip]
    eor     r0, r0, ip
    subs    r2, r2, #1
    bne     1b
    bx      lr

@ tex_get(r0 = 项目) -> r0 = 档位（设置无效或越界 → 0 = 关 / 3:2）
tex_get:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    bl      tex_valid
    cmp     r0, #0
    beq     8f
    cmp     r0, #2                      @ V10 格式：暗角当关
    cmpeq   r5, #4
    beq     8f
    ldr     r1, =BASE + (tex_offs - blob_start)
    ldrb    r1, [r1, r5]
    ldrb    r0, [r4, r1]
    ldr     r2, =BASE + (tex_levels - blob_start)
    ldrb    r2, [r2, r5]
    cmp     r0, r2
    movhs   r0, #0
    pop     {r4, r5, r6, pc}
8:  mov     r0, #0
    pop     {r4, r5, r6, pc}

@ cam32() -> r0 = 1：机内静态画幅是 3:2（主记录 +0x4C2 = 0；原厂取值 0x53245260 读这个字节，调试命令 "3_2" 写 0、"1_1" 写 3）。
@ 没有主记录当 3:2。只改 r0–r3、ip。
cam32:
    push    {r4, lr}
    bl      user_rec
    cmp     r0, #0
    moveq   r0, #1
    popeq   {r4, pc}
    ldrb    r0, [r0, #CAM_ASPECT_OFF]
    cmp     r0, #0
    moveq   r0, #1
    movne   r0, #0
    pop     {r4, pc}

@ tex_eff(r0 = 项目) -> r0 = 实际生效的档位：同 tex_get，但机内画幅不是 3:2 时画幅（第 4 项）= 0。
tex_eff:
    push    {r4, lr}
    mov     r4, r0
    bl      tex_get
    cmp     r4, #3
    popne   {r4, pc}
    mov     r4, r0
    bl      cam32
    cmp     r0, #0
    movne   r0, r4
    pop     {r4, pc}

@ tex_step(r0 = 项目, r1 = +1 / -1)：这一项换到下一档 / 上一档（循环），写回主记录并封好。
tex_step:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r5, r0
    mov     r6, r1
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    bl      tex_valid
    cmp     r0, #2                      @ V11：V10 格式 → 清掉 +0x57，其余四项保留
    moveq   r0, #0
    strbeq  r0, [r4, #0x57]
    beq     2f
    cmp     r0, #0
    bne     2f
    ldr     r1, =BASE + (tex_offs - blob_start)
    mov     r2, #TEX_ITEMS
1:  ldrb    r3, [r1], #1
    strb    r0, [r4, r3]
    subs    r2, r2, #1
    bne     1b
2:  ldr     r1, =BASE + (tex_offs - blob_start)
    ldrb    r7, [r1, r5]
    ldrb    r0, [r4, r7]
    ldr     r2, =BASE + (tex_levels - blob_start)
    ldrb    r2, [r2, r5]
    cmp     r0, r2
    movhs   r0, #0
    adds    r0, r0, r6
    submi   r0, r2, #1
    cmp     r0, r2
    movhs   r0, #0
    strb    r0, [r4, r7]
    mov     r0, #TEX_MAGIC
    strb    r0, [r4, #TEX_MAGIC_OFF]
    bl      tex_sum
    strb    r0, [r4, #TEX_SUM_OFF]
9:  pop     {r4, r5, r6, r7, r8, pc}

@ ---------------------------------------------------------------------------
@ V8 挂点和诊断

@ l1_ok(r0 = 地址, r1 = 要写？) -> r0 = 1 / 0。查一级页表：段映射、可访问（要写的再查 APX = 0）。
@ 一级页表是静态的（0x53004000），粗页表（不是段）一律当不行。只改 r0–r3。
l1_ok:
    ldr     r2, =L1_TABLE
    lsr     r3, r0, #20
    ldr     r2, [r2, r3, lsl #2]
    and     r3, r2, #3
    cmp     r3, #2
    bne     8f
    ubfx    r3, r2, #10, #2             @ AP
    cmp     r3, #0
    beq     8f
    cmp     r1, #0
    beq     7f
    tst     r2, #0x8000                 @ APX = 1：只读
    bne     8f
7:  mov     r0, #1
    bx      lr
8:  mov     r0, #0
    bx      lr

@ vis_hook：原厂 SetVisible(视图, 可见) 入口（0x533AD3C0 的 ldrb r2,[r0,#0x9e] → b vis_hook）。
@ 对象是我们的视图、要设成不可见、现在可见、调用者不在我们自己的代码里 → 记调用者；
@ 菜单"应当开着"且打开不到 HEAL_MS：不藏，直接回到调用者（和原厂"值没变"时一样，SetVisible 没有返回值）；否则照办。
@ 入口时 r2、r3、ip 原厂没用（第一条就把 r2 覆盖了）；别的寄存器原样交回。
vis_hook:
    ldr     r2, [r0]
    ldr     r3, =BASE + (awww_vtable - blob_start)
    cmp     r2, r3
    bne     9f
    cmp     r1, #0
    bne     9f
    ldrb    r2, [r0, #VISIBLE_OFF]
    cmp     r2, #0
    beq     9f
    ldr     r3, =BASE
    cmp     lr, r3
    blo     1f
    ldr     r3, =BASE + (blob_end - blob_start)
    cmp     lr, r3
    blo     9f                          @ 我们自己在关
1:  push    {r0, r1, r4, r5, r6, lr}
    bl      heal_window
    cmp     r0, #0
    beq     5f
    pop     {r0, r1, r4, r5, r6, lr}     @ V15：不再记次数（字 5 给快门诊断）
    bx      lr                          @ 不藏
5:  pop     {r0, r1, r4, r5, r6, lr}
9:  ldrb    r2, [r0, #VISIBLE_OFF]      @ 原厂第一条
    ldr     pc, =VIS_CONT

@ route_hook：原厂消息路由 0x5316F3B8(仓库, 消息) 入口（movw r3,#0x13b → b route_hook）。每条消息先 heal 一下。寄存器原样交回。
@ （V8 在这里关菜单：真机证实菜单开着时快门消息根本到不了这里——按键先被菜单吞了。V9 改在按键入口关。）
route_hook:
    push    {r0, r1, r2, r3, ip, lr}
    bl      heal
    mov     r0, #1                      @ V11：加载页上 → 原厂安静了就换菜单
    bl      load_tick
    bl      void_tick                   @ V18：作废删除一张张推进；菜单关着时把待写入的编号写进清单
    pop     {r0, r1, r2, r3, ip, lr}
    movw    r3, #0x13b                  @ 原厂第一条
    ldr     pc, =ROUTE_CONT

@ refresh_hook：原厂界面控制器刷新（0x5316D0F0：查各画布要不要重画，要就重画、送显示）的入口，V10 新挂点。
@ r0 = 正在刷新的控制器。是取景控制器（= [LVC_SLOT]，它自己正在跑，所以一定还在）→ 遮幅视图不在就挂上；
@ 别的控制器（回放、原厂菜单等）什么都不做。全部寄存器原样交回，再做原厂第一条 mov ip, sp。
refresh_hook:
    push    {r0, r1, r2, r3, ip, lr}
    ldr     r1, =LVC_SLOT
    ldr     r1, [r1]
    cmp     r0, r1
    beq     3f
    ldr     r1, [r0]                    @ V11：拍完回显（原厂 QuickViewController，同一个刷新入口）也挂遮幅，跟着回显照片画（机主："直接画"）
    ldr     r2, =QV_VTABLE
    cmp     r1, r2
    beq     1f
    ldr     r2, =PB_VTABLE              @ V12：回放单张 → 挂胶片图标视图
    cmp     r1, r2
    ldrne   r2, =PBM_VTABLE             @ V25：回放录像也挂（录像画幅黑边）
    cmpne   r1, r2
    bne     2f
    bl      pb_ensure
    b       2f
1:  bl      mask_ensure
2:  pop     {r0, r1, r2, r3, ip, lr}
    mov     ip, sp
    ldr     pc, =REFRESH_CONT
3:  bl      roll_ensure                 @ V12：上着卷 → 片边视图（先挂，遮幅随后挪到它后面）
    ldr     r0, [sp]
    bl      roll_status                 @ V18：片边状态小图（电池、白平衡、裁切、微距），变了就重画
    ldr     r0, [sp]
    bl      mask_ensure                 @ 取景控制器：挂遮幅，记下"原厂刚刷新过"（V11 加载页用），加载页上只换点
    bl      lr_mark
    mov     r0, #0
    bl      load_tick
    pop     {r0, r1, r2, r3, ip, lr}
    mov     ip, sp
    ldr     pc, =REFRESH_CONT

@ heal()：菜单"应当开着"、打开不到 HEAL_MS 时：
@   根视图里找不到 → 新建、打开（读卡）；找到了但不可见 → 挪到最上层、重新显示（两样合计最多 HEAL_MAX 次）；
@   可见但不在根视图子表最后 → 挪上去。过了 HEAL_MS → 清"应当开着"。正在补救时再进来（重入）什么都不做。
heal:
    push    {r4, r5, r6, lr}
    bl      st_get
    tst     r0, #1
    beq     9f
    tst     r0, #2
    bne     9f
    mov     r4, r0
    mov     r5, r1
    bl      now_ms
    sub     r0, r0, r5
    ldr     r1, =HEAL_MS
    cmp     r0, r1
    bhs     8f                          @ 过了时间（或时钟倒退 / 上次开机留下的）
    bl      find_view
    cmp     r1, #0
    beq     9f                          @ 没有根视图：等下一条消息
    subs    r6, r0, #0
    beq     20f
    ldrb    r0, [r6, #VISIBLE_OFF]
    cmp     r0, #0
    beq     20f
    mov     r0, r6                      @ 开着：不在最上层就挪上去
    bl      is_top
    cmp     r0, #0
    bne     9f
    mov     r0, r6
    bl      bring_top
    mov     r0, r6
    bl      root_redraw
    b       9f
20: and     r0, r4, #0xFF00             @ 次数满了：不再补救
    cmp     r0, #HEAL_MAX << 8
    bhs     9f
    add     r0, r4, #0x100
    orr     r0, r0, #2                  @ 正在补救
    mov     r1, r5
    bl      st_set
    cmp     r6, #0
    bne     30f
    @ V18：DG_REATT 诊断字让给作废记录（DG_E0），不再记
    bl      find_view
    subs    r0, r1, #0
    beq     40f
    bl      attach
    subs    r6, r0, #0
    beq     40f
    mov     r0, r6
    bl      open_view
    b       40f
30: @ V18：DG_RESHOW 诊断字让给作废记录（DG_E1），不再记。被藏起来：挪到最上层、重新显示（页面还在，不读卡）
    mov     r0, r6
    bl      bring_top
    mov     r0, r6
    mov     r1, #1
    ldr     r3, =SET_VISIBLE
    blx     r3
    mov     r0, r6
    bl      root_redraw
40: bl      st_get                      @ 补救完：去掉"正在补救"（这期间被清掉了就不动）
    tst     r0, #1
    beq     9f
    bic     r0, r0, #2
    bl      st_set
    b       9f
8:  bl      st_clear
9:  pop     {r4, r5, r6, pc}

@ heal_window() -> r0 = 1：菜单"应当开着"且打开不到 HEAL_MS；否则 0。只改 r0–r3、ip。
heal_window:
    push    {r4, lr}
    bl      st_get
    tst     r0, #1
    moveq   r0, #0
    popeq   {r4, pc}
    mov     r4, r1
    bl      now_ms
    sub     r0, r0, r4
    ldr     r1, =HEAL_MS
    cmp     r0, r1
    movlo   r0, #1
    movhs   r0, #0
    pop     {r4, pc}

@ is_top(r0 = 视图) -> r0 = 1：它是根视图子表的最后一项。要先确认根视图在（find_view 找到过）。只改 r0–r3。
is_top:
    ldr     r1, =LVC_SLOT
    ldr     r1, [r1]
    ldr     r1, [r1, #ROOT_OFF]
    ldr     r2, [r1, #KIDS_BEGIN]
    ldr     r3, [r1, #KIDS_END]
    cmp     r3, r2
    bls     8f
    ldr     r3, [r3, #-4]
    cmp     r3, r0
    moveq   r0, #1
    bxeq    lr
8:  mov     r0, #0
    bx      lr

@ now_ms() -> r0 = 原厂毫秒时钟的低 32 位（自己对齐 8 字节的缓冲）。只改 r0–r3、ip。
now_ms:
    push    {r4, lr}
    mov     r4, sp
    sub     sp, sp, #16
    bic     sp, sp, #7
    mov     r0, #0
    str     r0, [sp]
    str     r0, [sp, #4]
    mov     r0, sp
    ldr     r3, =NOW_MS
    blx     r3
    ldr     r0, [sp]
    mov     sp, r4
    pop     {r4, pc}

@ st_get() -> r0 = 状态字（校验不对 = 0），r1 = 打开时刻。只改 r0–r3。
st_get:
    ldr     r3, =AW_RAM
    ldr     r0, [r3, #ST_FLAGS]
    ldr     r1, [r3, #ST_TOPEN]
    ldr     r2, [r3, #ST_CHK]
    eor     r2, r2, r0
    eor     r2, r2, r1
    ldr     r3, =ST_MAGIC
    cmp     r2, r3
    movne   r0, #0
    movne   r1, #0
    bx      lr

@ st_set(r0 = 状态字, r1 = 打开时刻) / st_clear()。只改 r0–r3。
st_clear:
    mov     r0, #0
    mov     r1, #0
st_set:
    ldr     r3, =AW_RAM
    str     r0, [r3, #ST_FLAGS]
    str     r1, [r3, #ST_TOPEN]
    ldr     r2, =ST_MAGIC
    eor     r2, r2, r0
    eor     r2, r2, r1
    str     r2, [r3, #ST_CHK]
    bx      lr

@ dg_base() -> r0 = 诊断区第 0 个字的地址（标志不对先整组清零）。只改 r0–r2。
dg_base:
    ldr     r0, =AW_RAM
    ldr     r1, [r0, #DG_MAGIC_OFF]
    ldr     r2, =DG_MAGIC
    cmp     r1, r2
    addeq   r0, r0, #DG
    bxeq    lr
    str     r2, [r0, #DG_MAGIC_OFF]
    add     r0, r0, #DG
    mov     r1, #0
    mov     r2, #16
1:  subs    r2, r2, #1
    str     r1, [r0, r2, lsl #2]
    bne     1b
    bx      lr

@ dg_inc(r0 = 第几个字)：加一。dg_put(r0 = 第几个字, r1 = 值)。key_log(r0 = 动作)：DG_KEY 左移 8 位放进来。只改 r0–r3。
dg_inc:
    push    {r4, lr}
    mov     r3, r0
    bl      dg_base
    ldr     r1, [r0, r3, lsl #2]
    add     r1, r1, #1
    str     r1, [r0, r3, lsl #2]
    pop     {r4, pc}
dg_put:
    push    {r1, lr}
    mov     r3, r0
    bl      dg_base
    pop     {r1, lr}
    str     r1, [r0, r3, lsl #2]
    bx      lr
dg_get:                                 @ V11：dg_get(r0 = 第几个字) -> r0 = 值
    push    {r4, lr}
    mov     r3, r0
    bl      dg_base
    ldr     r0, [r0, r3, lsl #2]
    pop     {r4, pc}
key_log:                                @ V23：DG_KEY 不再记（诊断字 14 给照片裁切记录），只留入口
    bx      lr

@ bring_top(r0 = 视图)：把视图挪到根视图子视图表的最后（最后加的画在最上层）。
bring_top:
    push    {r4, lr}
    mov     r4, r0
    bl      find_view
    cmp     r0, r4
    bne     9f
    ldr     r2, [r1, #KIDS_BEGIN]
    ldr     r3, [r1, #KIDS_END]
1:  cmp     r2, r3
    bhs     9f
    ldr     r0, [r2], #4
    cmp     r0, r4
    bne     1b
2:  cmp     r2, r3                      @ r2 = 我们后面那一格：后面的往前挪一格
    bhs     3f
    ldr     r0, [r2]
    str     r0, [r2, #-4]
    add     r2, r2, #4
    b       2b
3:  str     r4, [r3, #-4]
9:  pop     {r4, pc}

@ ---------------------------------------------------------------------------
@ V10 取景画面的画幅遮幅（机主 V9 真机："拍摄的预览界面，应该得有对应比例的预览效果，画幅裁切遮挡，可以用半透明遮幅效果"）
@ 取景根视图子表里常驻一个我们自己的视图（V10 放最前面；V11 放最后、AWWW 菜单之前，见 mask_ensure），只画两条遮幅，不接按键。原厂重画（src 分析见 reports/v10-onboard-prep.md）：
@   · 整屏：清成透明（0）→ 子视图按子表顺序画；
@   · 局部：先把"脏、而且 +0x40 = 1（上次画过）"的视图那块清成透明，再从根往下：脏的视图画，+0xA1 = 0 的视图（叶子）每轮都画。
@ 所以遮幅视图 +0xA1 = 0（每轮都画），画法是"遮幅区里还透明（透明度 0）的像素才写遮幅色（V10 半透明黑，V11 纯黑）"——原厂清出来的洞补上，
@ 已经画好的原厂图标、字、底板不动；原厂 DrawIcon 透明度 0 的像素不画、其余直接写，所以图标随后照常盖在遮幅上。
@ 画函数不调基类：自己清掉脏标志，+0x40 永远是 0 → 就算被标脏，原厂也不会先把这 720x480 整块清掉。
@ 只在拍照模式、质感"画幅"不是 3:2 时画；几何和成片一样（tex_fx10.c active_rect 按 720x480 算好的表）。
@ 限制：按 3:2 的取景画面算；机内画幅设成 1:1 等时取景本身已经变了，遮幅位置不对应（见文档）。

@ mask_find(r0 = 界面控制器) -> r0 = 它根视图子表里的遮幅视图 / 0，r1 = 根视图 / 0。V11：控制器由调用者给（取景 / 回显）。
mask_find:
    ldr     ip, =BASE + (mask_vtable - blob_start)
@ kind_find(r0 = 界面控制器, ip = 视图虚表)：同上，找这种虚表的视图（V12 回放图标视图也用）。
kind_find:
    movs    r1, r0
    beq     8f
    ldr     r1, [r1, #ROOT_OFF]
    cmp     r1, #0
    beq     8f
    ldr     r2, [r1, #KIDS_BEGIN]
    ldr     r3, [r1, #KIDS_END]
    cmp     r2, #0
    beq     9f
1:  cmp     r2, r3
    bhs     9f
    ldr     r0, [r2], #4
    cmp     r0, #0
    beq     1b
    ldr     r0, [r0]
    cmp     r0, ip
    bne     1b
    ldr     r0, [r2, #-4]
    bx      lr
8:  mov     r1, #0
9:  mov     r0, #0
    bx      lr

@ mask_ensure(r0 = 界面控制器)：根视图在、里面没有遮幅视图 → 新建（GroupView，叶子），加进子表，标脏（只它自己，局部重画）。
@ V11：遮幅放在根视图子表**最后**（AWWW 菜单视图在最后时放在它前面），每次取景刷新都核对一次位置。
@ 原因（机主真机照片 2026-11-28）：V10 放最前面（最先画），水平仪框、左上角图标组这些原厂视图画自己时先把自己那块清成透明，
@ 正好在遮幅画完之后 → 黑边上留下透明的洞。最后画就能把它们清出来的洞补上；只补透明像素，原厂图标照样露在黑边上面。
mask_ensure:
    push    {r4, r5, r6, lr}
    bl      mask_find
    subs    r4, r1, #0
    beq     9f
    subs    r6, r0, #0
    beq     4f
    bl      mask_place                  @ 已经有：只核对位置
    b       9f
4:
    mov     r0, #MASK_SIZE
    ldr     r3, =OP_NEW
    blx     r3
    subs    r6, r0, #0
    beq     9f
    sub     sp, sp, #8
    ldr     r3, =PAGE_H
    str     r3, [sp]
    mov     r0, r6
    mov     r1, #0
    mov     r2, #0
    ldr     r3, =PAGE_W
    ldr     ip, =GROUPVIEW_CTOR
    blx     ip
    add     sp, sp, #8
    ldr     r0, =BASE + (mask_vtable - blob_start)
    str     r0, [r6]
    mov     r0, #0
    str     r0, [r6, #MASK_DREW]        @ V11：还没画过遮幅
    strb    r0, [r6, #0xA1]             @ 叶子：局部重画每轮都画
    strb    r0, [r6, #0x40]
    mov     r0, r4                      @ 根视图->AddChild(遮幅)：加在最后
    mov     r1, r6
    ldr     r3, [r4]
    ldr     r3, [r3, #0x30]
    blx     r3
    bl      mask_place                  @ AWWW 菜单视图要留在最上层
    mov     r0, r6
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
9:  pop     {r4, r5, r6, pc}

@ mask_place(r4 = 根视图, r6 = 遮幅视图)：把遮幅挪到子表最后；挪完如果它前一个是 AWWW 菜单视图，两个对调（菜单永远最上层）。
@ 子表里没找到就什么都不做。只改 r0-r3、r5、ip。
mask_place:
    ldr     r2, [r4, #KIDS_BEGIN]
    ldr     r3, [r4, #KIDS_END]
    cmp     r2, #0
    bxeq    lr
    mov     r5, r2
1:  cmp     r5, r3
    bxhs    lr
    ldr     r0, [r5], #4
    cmp     r0, r6
    bne     1b
2:  cmp     r5, r3                      @ 后面的往前挪一格
    bhs     3f
    ldr     r0, [r5]
    str     r0, [r5, #-4]
    add     r5, r5, #4
    b       2b
3:  str     r6, [r3, #-4]
    sub     r1, r3, #8
    cmp     r1, r2
    bxlo    lr
    ldr     r0, [r1]
    cmp     r0, #0
    bxeq    lr
    ldr     r0, [r0]
    ldr     ip, =BASE + (awww_vtable - blob_start)
    cmp     r0, ip
    bxne    lr
    ldr     r0, [r1]
    str     r6, [r1]
    str     r0, [r3, #-4]
    bx      lr

@ mask_draw(r0 = 遮幅视图, r1 = 画布)：虚表 +0x4C。
mask_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r0, #0
    strb    r0, [r4, #0xA0]             @ 原厂基类画完也是先清这两个
    strb    r0, [r4, #0xA2]
    strb    r0, [r4, #0x40]
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
    beq     9f
    bl      find_view                   @ V11c：AWWW 菜单开着（不透明整页盖满屏幕）→ 遮幅这一遍不做，画了也看不见，
    cmp     r0, #0                      @ 打开 / 重画菜单时少一遍整屏遮幅（机主 V11b："开机按OK，或者等会按OK，又会闪"）
    ldrbne  r0, [r0, #VISIBLE_OFF]
    cmpne   r0, #0
    bne     9f
    ldrb    r0, [r5, #2]
    cmp     r0, #5
    bne     9f
    ldrh    r0, [r5, #0x1C]
    ldr     r2, =PAGE_W
    cmp     r0, r2
    blo     9f
    ldrh    r0, [r5, #0x1E]
    cmp     r0, #PAGE_H
    blo     9f
    ldr     r7, [r5, #8]
    cmp     r7, #0
    beq     9f
    ldrh    r8, [r5, #0x18]
    lsl     r8, r8, #2
    bl      is_movie
    cmp     r0, #0
    bne     60f                         @ V12：录像模式按录像画幅画（下面 60）
    bl      is_raw                      @ V11：RAW / RAW+JPEG 质感不生效 → 不画遮幅
    cmp     r0, #0
    bne     7f
    bl      cur_film                    @ V11：卸卷 / 原厂菜单里换的效果 → 出图不裁，取景也不画遮幅（机主 2026-11-28 同意"卸卷 = 原机"）
    cmp     r0, #0
    beq     7f
    mov     r0, #3                      @ 质感第 4 项：画幅（机内不是 3:2 → 0，不画遮幅）
    bl      tex_eff
    cmp     r0, #0
    beq     7f
    cmp     r0, #7
    bhi     7f
61: strb    r0, [r4, #MASK_DREW]        @ V11：记下这次画的是哪个画幅（录像 / 关掉时按它擦）；V12：录像 = 8 + 档位
    ldr     r1, =BASE + (mask_rects - blob_start)
    add     r1, r1, r0, lsl #3
    ldrh    r6, [r1]                    @ x0
    ldrh    r9, [r1, #2]                @ y0
    ldrh    r10, [r1, #4]               @ 宽
    ldrh    r1, [r1, #6]                @ 高
    add     r1, r9, r1                  @ y1
    add     r10, r6, r10                @ x1
    ldr     r3, =MASK_PIX
    mov     r4, #0                      @ y
1:  cmp     r4, r9
    blo     2f
    cmp     r4, r1
    bhs     2f
    mov     r0, r7                      @ 中间行：左边 0..x0、右边 x1..720
    mov     r2, r6
    bl      mask_fill
    add     r0, r7, r10, lsl #2
    ldr     r2, =PAGE_W
    sub     r2, r2, r10
    bl      mask_fill
    b       3f
2:  mov     r0, r7                      @ 上下遮幅：整行
    ldr     r2, =PAGE_W
    bl      mask_fill
3:  add     r7, r7, r8
    add     r4, r4, #1
    cmp     r4, #PAGE_H
    blo     1b
9:  pop     {r4, r5, r6, r7, r8, r9, r10, pc}

@ V12 录像模式：记下"正在录"的时刻（MOV 写文件头时用，见 mov_dims）；装了 AWWW 胶片、画幅不是 3:2 / 16:9 → 按录像框画
@ （mask_rects 第 8–15 项：1920x1080 裁切尺寸换算到屏上 720 宽的 16:9 画面；比 16:9 窄的只遮左右）。
60: bl      mov_seen
    bl      cur_film
    cmp     r0, #0
    beq     7f
    mov     r0, #3
    bl      tex_get
    cmp     r0, #0
    cmpne   r0, #4
    beq     7f
    cmp     r0, #7
    bhi     7f
    add     r0, r0, #8
    b       61b

@ V11：不该画（录像模式、画幅关掉、没装 AWWW 胶片）但上次画过 → 把上次那个画幅的遮幅区里"正好是半透明黑"的像素擦回透明。
@ 机主 V10 真机：开录像以后拍照时的遮幅还留在屏幕上（遮幅视图每轮都会被叫到，但画布不一定整块清空，旧像素就留下了）。
@ 只擦遮幅区、只擦 MASK_PIX 本身，不碰原厂图标。
7:  ldrb    r0, [r4, #MASK_DREW]
    cmp     r0, #0
    beq     9b
    cmp     r0, #15                     @ V12：录像框 8–15
    mov     r1, #0
    strb    r1, [r4, #MASK_DREW]
    bhi     9b
    ldr     r1, =BASE + (mask_rects - blob_start)
    add     r1, r1, r0, lsl #3
    ldrh    r6, [r1]                    @ x0
    ldrh    r9, [r1, #2]                @ y0
    ldrh    r10, [r1, #4]               @ 宽
    ldrh    r1, [r1, #6]                @ 高
    add     r1, r9, r1                  @ y1
    add     r10, r6, r10                @ x1
    ldr     r3, =MASK_PIX
    mov     r4, #0
1:  cmp     r4, r9
    blo     2f
    cmp     r4, r1
    bhs     2f
    mov     r0, r7
    mov     r2, r6
    bl      mask_unfill
    add     r0, r7, r10, lsl #2
    ldr     r2, =PAGE_W
    sub     r2, r2, r10
    bl      mask_unfill
    b       3f
2:  mov     r0, r7
    ldr     r2, =PAGE_W
    bl      mask_unfill
3:  add     r7, r7, r8
    add     r4, r4, #1
    cmp     r4, #PAGE_H
    blo     1b
    b       9b

@ ---------------------------------------------------------------------------
@ V12 回放胶片图标（读 + 显示）：reports/v11-plan.md 22.7。
@ 读：原厂读照片时每个 makernote 条目交给提取器 PB_EXTRACT(提取器, 条目, 4)，它按标签往照片信息表 ContentsMetaData（[提取器+0xC]）里填。
@   build_v13.py 把提取器虚表那一格换成 pb_extract：标签 0（makernote 第一项，必有）→ 胶片格清 0；标签 0x208 是我们写的
@   "AWWW" 1 胶片号 → 胶片格 = PB_MARK | 胶片号。别的原样交给原厂。原厂回放把这张的整张信息表拷进回放数据模型 +0x18C，胶片格跟着走。
@   完整版读取器什么标签都建条目；简版读取器有白名单（0x535D3D0C，不收 0x208）：0x535D3EDC 的 bl 换成 pb_filter，
@   多收 0x208（只是多建一个 30 字节的条目）。回放走哪种读取器两种都管用。
@ 显示：回放单张控制器刷新时（refresh_hook）在它根视图子表最后挂一个叶子视图（pb_vtable），每轮画：当前这张有胶片号 →
@   右边中间画 64x64 图标（不透明像素直接写）；换成没胶片的照片 / 换了胶片 → 先把上次画的图标像素（只擦和图标一样的像素）擦回透明。

@ pb_extract(r0 = 提取器, r1 = 条目, r2 = 种类)：虚表挂点，最后跳原厂。只改 r3、ip。
pb_extract:
    cmp     r2, #4
    bne     9f
    ldrh    r3, [r1, #4]
    cmp     r3, #0
    beq     1f
    movw    ip, #0x208
    cmp     r3, ip
    bne     9f
    push    {r4, r5}
    mov     r5, #0
    ldrh    r3, [r1, #6]
    cmp     r3, #7
    bne     5f
    ldr     r3, [r1, #8]
    cmp     r3, #MN_LEN
    bne     5f
    ldr     r4, [r1, #0x10]
    cmp     r4, #0
    beq     5f
    ldrb    r3, [r4]
    cmp     r3, #'A'
    bne     5f
    ldrb    r3, [r4, #1]
    cmp     r3, #'W'
    ldrbeq  r3, [r4, #2]
    cmpeq   r3, #'W'
    ldrbeq  r3, [r4, #3]
    cmpeq   r3, #'W'
    ldrbeq  r3, [r4, #4]
    cmpeq   r3, #MN_VER
    bne     5f
    ldrb    r3, [r4, #5]
    cmp     r3, #1
    blo     5f
    cmp     r3, #PB_FILMS
    bhi     5f
    ldr     r5, =PB_MARK
    orr     r5, r5, r3
5:  ldr     r3, [r0, #0xC]
    cmp     r3, #0
    strne   r5, [r3, #PB_KEY * 4]
    pop     {r4, r5}
    b       9f
1:  ldr     r3, [r0, #0xC]
    cmp     r3, #0
    movne   ip, #0
    strne   ip, [r3, #PB_KEY * 4]
9:  ldr     pc, =PB_EXTRACT

@ pb_filter(r0 = 读取器建项工厂, r1 = 标签)：0x208 → 1（收）；别的交给原厂白名单。
pb_filter:
    movw    ip, #0x208
    cmp     r1, ip
    moveq   r0, #1
    bxeq    lr
    ldr     pc, =PB_FILTER

@ pb_film() -> r0 = 回放当前这张的胶片号 1..PB_FILMS / 0。回放数据模型没构造过 = 0（不去构造它）。只改 r0–r3。
pb_film:
    ldr     r1, =PB_GUARD
    ldr     r1, [r1]
    tst     r1, #1
    moveq   r0, #0
    bxeq    lr
    ldr     r1, =PB_VALUE
    ldr     r1, [r1]
    bic     r2, r1, #0xFF
    ldr     r3, =PB_MARK
    cmp     r2, r3
    movne   r0, #0
    bxne    lr
    and     r0, r1, #0xFF
    cmp     r0, #PB_FILMS
    movhi   r0, #0
    bx      lr

@ pb_ensure(r0 = 回放单张控制器)：根视图在、里面没有图标视图 → 新建（GroupView，叶子），加在子表最后，标脏。已有 → 只核对位置。
pb_ensure:
    push    {r4, r5, r6, lr}
    ldr     ip, =BASE + (pb_vtable - blob_start)
    bl      kind_find
    subs    r4, r1, #0
    beq     9f
    subs    r6, r0, #0
    beq     4f
    bl      mask_place
    b       9f
4:  mov     r0, #MASK_SIZE
    ldr     r3, =OP_NEW
    blx     r3
    subs    r6, r0, #0
    beq     9f
    sub     sp, sp, #8
    ldr     r3, =PAGE_H
    str     r3, [sp]
    mov     r0, r6
    mov     r1, #0
    mov     r2, #0
    ldr     r3, =PAGE_W
    ldr     ip, =GROUPVIEW_CTOR
    blx     ip
    add     sp, sp, #8
    ldr     r0, =BASE + (pb_vtable - blob_start)
    str     r0, [r6]
    mov     r0, #0
    str     r0, [r6, #PB_DREW]
    strb    r0, [r6, #0xA1]
    strb    r0, [r6, #0x40]
    mov     r0, r4
    mov     r1, r6
    ldr     r3, [r4]
    ldr     r3, [r3, #0x30]
    blx     r3
    bl      mask_place
    mov     r0, #DG_S2 * 4 + 2          @ V17 诊断：回放单张新挂图标视图的次数（字 13 第 3 字节）
    bl      dg_binc
    mov     r0, r6
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
9:  pop     {r4, r5, r6, pc}

@ pb_draw(r0 = 图标视图, r1 = 画布)：虚表 +0x4C。画布检查同 mask_draw。
pb_draw:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r0, #0
    strb    r0, [r4, #0xA0]
    strb    r0, [r4, #0xA2]
    strb    r0, [r4, #0x40]
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
    beq     9f
    ldrb    r0, [r5, #2]
    cmp     r0, #5
    bne     9f
    ldrh    r0, [r5, #0x1C]
    ldr     r2, =PAGE_W
    cmp     r0, r2
    blo     9f
    ldrh    r0, [r5, #0x1E]
    cmp     r0, #PAGE_H
    blo     9f
    ldr     r7, [r5, #8]
    cmp     r7, #0
    beq     9f
    ldrh    r8, [r5, #0x18]
    lsl     r8, r8, #2
    mov     r0, r4                      @ V25：录像画幅黑边（先画，图标在上面）
    mov     r1, r7
    mov     r2, r8
    bl      pbm_mask
    bl      pb_film
    mov     r6, r0
    ldrb    r0, [r4, #PB_DREW]
    cmp     r0, #0
    cmpne   r0, r6
    beq     2f
    mov     r1, #0                      @ 换了 / 没了：先擦上次的
    bl      pb_blit
    mov     r0, #0
    strb    r0, [r4, #PB_DREW]
2:  cmp     r6, #0
    beq     9f
    mov     r0, #DG_S2 * 4 + 1          @ V17 诊断：画了胶片图标的次数（字 13 第 2 字节）
    bl      dg_binc
    mov     r0, r6
    mov     r1, #1
    bl      pb_blit
    strb    r6, [r4, #PB_DREW]
9:  pop     {r4, r5, r6, r7, r8, pc}

@ pb_blit(r0 = 胶片号 1..PB_FILMS, r1 = 1 画 / 0 擦, r7 = 画布像素, r8 = 行字节数)。
@ 图标像素 RGB565 → u32 R | G<<8 | B<<16 | 0xFF<<24（5 / 6 位补低位；V13 起 R 在低位，tools/emu_v13.py expand13）；0 = 透明，不动。
@ 擦：画布上正好等于这个图标像素的才写回 0。
pb_blit:
    push    {r4, r5, r6, r9, r10, lr}
    ldr     r2, =BASE + (pb_icons - blob_start)
    sub     r0, r0, #1
    add     r2, r2, r0, lsl #13
    mov     r9, #PB_Y
    mla     r9, r9, r8, r7
    add     r9, r9, #PB_X * 4
    mov     r10, #PB_W
1:  mov     r3, r9
    mov     r6, #PB_W
2:  ldrh    r4, [r2], #2
    cmp     r4, #0
    beq     4f
    ubfx    ip, r4, #11, #5             @ V13：画布 u32 = R | G<<8 | B<<16 | A<<24（同卡上页面）；V12 把 R 放在高位，真机颜色会反
    lsl     lr, ip, #3
    orr     lr, lr, ip, lsr #2
    mov     r5, #0xFF000000
    orr     r5, r5, lr
    ubfx    ip, r4, #5, #6
    lsl     lr, ip, #2
    orr     lr, lr, ip, lsr #4
    orr     r5, r5, lr, lsl #8
    and     ip, r4, #0x1F
    lsl     lr, ip, #3
    orr     lr, lr, ip, lsr #2
    orr     r5, r5, lr, lsl #16
    cmp     r1, #0
    strne   r5, [r3]
    bne     4f
    ldr     ip, [r3]
    cmp     ip, r5
    moveq   ip, #0
    streq   ip, [r3]
4:  add     r3, r3, #4
    subs    r6, r6, #1
    bne     2b
    add     r9, r9, r8
    subs    r10, r10, #1
    bne     1b
    pop     {r4, r5, r6, r9, r10, pc}

    .ltorg

@ mask_unfill(r0 = 像素, r2 = 个数, r3 = MASK_PIX)：正好等于 r3 的像素写回 0（透明）。只改 r0、r2、ip。
mask_unfill:
    cmp     r2, #0
    bxeq    lr
1:  ldr     ip, [r0]
    cmp     ip, r3
    moveq   ip, #0
    streq   ip, [r0]
    add     r0, r0, #4
    subs    r2, r2, #1
    bne     1b
    bx      lr

@ mask_fill(r0 = 像素, r2 = 个数, r3 = MASK_PIX)：透明度 0 的像素写 r3；V11.1：半透明（0 < a < 255）的原厂像素压到黑底上、变成不透明
@ （rgb·a/255，a = 255），这样遮幅区纯黑、水平仪 / 信息条底下不再透出取景（机主 V11 真机："不是纯黑，开水平仪还是有洞"）。
@ 不透明的原厂像素不动。只改 r0、r2、ip。
mask_fill:
    cmp     r2, #0
    bxeq    lr
    push    {r1, r4, r5}
1:  ldr     ip, [r0]
    tst     ip, #0xFF000000             @ V11c：透明（最多）和不透明这两种先判断，和 V11 一样快；半透明才往下算
    streq   r3, [r0]
    beq     2f
    cmp     ip, #0xFF000000
    bhs     2f
    lsr     r4, ip, #24
    mov     r5, #0xFF000000
    and     r1, ip, #0xFF
    mul     r1, r1, r4
    add     r1, r1, #128
    add     r1, r1, r1, lsr #8
    lsr     r1, r1, #8
    orr     r5, r5, r1
    ubfx    r1, ip, #8, #8
    mul     r1, r1, r4
    add     r1, r1, #128
    add     r1, r1, r1, lsr #8
    lsr     r1, r1, #8
    orr     r5, r5, r1, lsl #8
    ubfx    r1, ip, #16, #8
    mul     r1, r1, r4
    add     r1, r1, #128
    add     r1, r1, r1, lsr #8
    lsr     r1, r1, #8
    orr     r5, r5, r1, lsl #16
    str     r5, [r0]
2:  add     r0, r0, #4
    subs    r2, r2, #1
    bne     1b
    pop     {r1, r4, r5}
    bx      lr

    .ltorg

@ jpeg_hook：JpegEncodeMacroProcess::Execute 发编码请求前（0x535048E4 的 add r1,r1,#0xf8 → bl jpeg_hook）。
@ r4 = 编码配置。全部寄存器和标志原样交回，再做原厂那条 add。
jpeg_hook:
    push    {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}
    mrs     r5, apsr
    push    {r5, r6}
    mov     r0, r4
    bl      jpeg_tex
    pop     {r5, r6}
    msr     APSR_nzcvq, r5
    pop     {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}
    add     r1, r1, #0xF8               @ 原厂这一条
    bx      lr

@ V23 exif_w / exif_h：Exif 0xA002 / 0xA003 取值（0x535FFA40 / 0x535FFA74 的 bl 0x535D02E0(r0, r1, r2 = 值)）。
@ r2 = tex_exif_fix(诊断字, 时刻, r2, 0 / 1)，其余寄存器原样，再跳原厂。
exif_w:
    push    {r0, r1, r3, r4, r5, lr}
    mov     r4, #0
    b       1f
exif_h:
    push    {r0, r1, r3, r4, r5, lr}
    mov     r4, #1
1:  mov     r5, r2
    sub     sp, sp, #8
    mov     r0, sp
    ldr     r3, =NOW_MS
    blx     r3
    bl      dg_base
    ldr     r1, [sp]
    mov     r2, r5
    mov     r3, r4
    bl      tex_exif_fix
    mov     r2, r0
    add     sp, sp, #8
    pop     {r0, r1, r3, r4, r5, lr}
    ldr     pc, =EXIF_SET

@ jpeg_tex(r0 = 编码配置)：拍照（不是录像）、质感设置有效、至少一项不是"关 / 3:2"或者装着 800T / 400D 时：
@   job ← 配置、四项档位、本地时间、表、刷缓存回调、HDF 工作区（HDF 开着或要红晕才申请，用完释放）、
@   相机方向（时间戳开着才取）、当前时刻、防重复块、胶片号 → tex_run（src/tex_fx.c）；
@   诊断：DG_JCNT 加一，DG_JRES = 结果 | 耗时毫秒 << 16，DG_DIR = 方向。
jpeg_tex:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r10, sp
    sub     sp, sp, #JOB_ALL
    bic     sp, sp, #7
    mov     r4, sp
    mov     r5, r0
    bl      dg_base                     @ V23：先清裁切记录（记录永远只说最近一次编码）
    bl      tex_cr_clear
    bl      user_rec
    cmp     r0, #0
    beq     99f
    ldrb    r0, [r0, #0x44]             @ 录像不管
    cmp     r0, #0
    bne     99f
    mov     r0, r5                      @ V12 一卷 36 张：拍一张计一张（RAW 也算；回放编辑、同一张编两次不算）
    bl      roll_on_encode
    bl      is_raw                      @ V11：RAW / RAW+JPEG 不出质感（RAW 时这里编的是内嵌预览）
    cmp     r0, #0
    bne     99f
    mov     r0, #0
    mov     r1, #0
1:  str     r0, [r4, r1]
    add     r1, r1, #4
    cmp     r1, #JOB_ALL
    blo     1b
    str     r5, [r4, #JOB_CFG]
    mov     r6, #0                      @ r6 = 四项档位或起来
    mov     r7, #0
2:  mov     r0, r7
    bl      tex_eff                     @ V11：机内画幅不是 3:2 时画幅当 3:2（不裁）
    add     r1, r4, #JOB_GRAIN
    cmp     r7, #4                      @ V11：第 5 项暗角在 job +0x68（+0x14 起是时间）
    addeq   r1, r4, #JOB_VIG - 16
    str     r0, [r1, r7, lsl #2]
    orr     r6, r6, r0
    add     r7, r7, #1
    cmp     r7, #TEX_ITEMS
    blo     2b
    bl      cur_film
    cmp     r0, #0                      @ V11：没装 AWWW 胶片（原厂菜单里换的效果）→ 一律不出质感（机主 2026-11-28）
    beq     99f
    cmp     r0, #FILM_HALO_A
    cmpne   r0, #FILM_HALO_B
    movne   r8, #0                      @ r8 = 要红晕
    moveq   r8, #1
    str     r0, [r4, #JOB_FILM]
    orrs    r0, r6, r8
    beq     99f
    ldr     r3, =DT_INST                @ 本地时间
    blx     r3
    ldr     r0, [r0, #4]
    add     r1, r4, #JOB_TM
    ldr     r3, =LOCAL_TIME
    blx     r3
    add     r1, r4, #JOB_TM
    add     r2, r4, #JOB_YEAR
    ldrh    r0, [r1]
    str     r0, [r2]
    ldrb    r0, [r1, #2]
    str     r0, [r2, #4]
    ldrb    r0, [r1, #3]
    str     r0, [r2, #8]
    ldrb    r0, [r1, #4]
    str     r0, [r2, #12]
    ldrb    r0, [r1, #5]
    str     r0, [r2, #16]
    ldrb    r0, [r1, #6]
    str     r0, [r2, #20]
    ldrh    r0, [r1, #8]
    str     r0, [r2, #24]
    ldr     r0, =BASE + (tex_tables - blob_start)
    str     r0, [r4, #JOB_TAB]
    ldr     r0, =BASE + (tex_flush - blob_start)
    str     r0, [r4, #JOB_FLUSH]
    ldr     r0, =AW_RAM + E6_CHK
    str     r0, [r4, #JOB_E6]
    mov     r0, #0xFF                   @ 方向：时间戳开着才取
    str     r0, [r4, #JOB_DIR]
    ldr     r0, [r4, #JOB_GRAIN + 8]
    cmp     r0, #0
    beq     3f
    ldr     r3, =ORIENT_OBJ
    blx     r3
    cmp     r0, #0
    ldrne   r0, [r0]
    cmpne   r0, #0
    beq     3f
    ldr     r3, =ORIENT_GET
    blx     r3
    str     r0, [r4, #JOB_DIR]
3:  ldr     r0, =WORK_LEN               @ V11：任何一项开着都申请（颗粒预乘表、暗角表也放这里，tex_fx11.c）
    ldr     r3, =OP_NEW
    blx     r3
    str     r0, [r4, #JOB_WORK]
4:  add     r0, r4, #JOB_T0
    ldr     r3, =NOW_MS
    blx     r3
    ldr     r0, [r4, #JOB_T0]
    str     r0, [r4, #JOB_NOW]
    mov     r0, r4
    bl      tex_run
    ldr     r0, [r4, #JOB_CROP]         @ V23：真裁了 → 写裁切记录（原宽高、画幅、时刻）
    cmp     r0, #0
    beq     6f
    bl      dg_base
    ldr     r1, [r4, #JOB_CORIG]
    ldr     r2, [r4, #JOB_GRAIN + 12]   @ 画幅档位（job +0x10）
    ldr     r3, [r4, #JOB_NOW]
    bl      tex_cr_put
6:  add     r0, r4, #JOB_T1
    ldr     r3, =NOW_MS
    blx     r3
    ldr     r0, [r4, #JOB_WORK]
    cmp     r0, #0
    beq     5f
    ldr     r3, =OP_DELETE
    blx     r3
5:  mov     r0, #DG_JCNT
    bl      dg_inc
    ldr     r1, [r4, #JOB_T1]
    ldr     r2, [r4, #JOB_T0]
    sub     r1, r1, r2
    ldr     r2, =0xFFFF
    cmp     r1, r2
    movhi   r1, r2
    ldr     r2, [r4, #JOB_RES]
    bic     r2, r2, #0xFF000000
    bic     r2, r2, #0x00FF0000
    orr     r1, r2, r1, lsl #16
    mov     r0, #DG_JRES
    bl      dg_put
    @ V18：DG_DIR / DG_DFMT 两个诊断字让给作废记录（DG_PEND / DG_SFI），不再记
    @ V13：DG_DY / DG_DWH 两个诊断字让给按键过滤（src/v13_roll.s SW_MASK_OFF），不再记
99: mov     sp, r10
    pop     {r4, r5, r6, r7, r8, r9, r10, pc}

@ tex_flush(r0 = 地址, r1 = 长度)：原厂 DataCacheFlushAddr（写回 + 作废）。tex_fx.c 读像素前、写完后各刷一遍。
tex_flush:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r3, =DRAM_INST
    blx     r3
    mov     r1, r4
    mov     r2, r5
    ldr     r3, =CACHE_FLUSH
    blx     r3
    pop     {r4, r5, r6, pc}

    .ltorg

@ hex_put(r0 = 数, r1 = x | y << 16, r4 = 画布, r5 = 行字节数)：8 位十六进制
hex_put:
    push    {r6, r7, r8, lr}
    mov     r6, r0
    mov     r7, r1
    mov     r8, #28
1:  lsr     r0, r6, r8
    and     r0, r0, #15
    add     r0, r0, #OV_HEX
    mov     r1, r4
    mov     r2, r5
    mov     r3, r7
    bl      ov_blit_at
    add     r7, r7, #HEX_W
    subs    r8, r8, #4
    bpl     1b
    pop     {r6, r7, r8, pc}

@ diag_draw(r0 = 画布像素, r1 = 行字节数)：关于 → 本机信息 的信息框下面，4 行 x 4 个字（AW_RAM 的 16 个诊断字，顺序见 DG_*）。
    .equ DIAG_X,        252
    .equ DIAG_Y,        328
    .equ DIAG_DX,       8 * HEX_W + 12
    .equ DIAG_DY,       20
diag_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    bl      dg_base
    mov     r7, r0
    mov     r8, #0
1:  ldr     r0, [r7, r8, lsl #2]
    and     r1, r8, #3
    mov     r2, #DIAG_DX
    mul     r1, r1, r2
    add     r1, r1, #DIAG_X
    lsr     r2, r8, #2
    mov     r3, #DIAG_DY
    mul     r2, r2, r3
    add     r2, r2, #DIAG_Y
    orr     r1, r1, r2, lsl #16
    bl      hex_put
    add     r8, r8, #1
    cmp     r8, #16
    blo     1b
    pop     {r4, r5, r6, r7, r8, r9, r10, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ awww_draw(r0 = 视图, r1 = 画布)：虚表 +0x4C。可见、画布至少 720x480、32 位时，把页面游程直接解到画布上，再盖叠加图；最后调基类 Draw。
@ 卡上的文件可能坏：开头不是 "AWP1" 就不画；每一对都查边界，不满足就停，只会少画，不会写出画布。
awww_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
    beq     8f
    @ V18：DG_DRAW 诊断字让给拍摄文件信息诊断（DG_SFID），不再记
    ldr     r6, [r4, #PAGE_PTR]
    cmp     r6, #0
    beq     8f
    ldrb    r0, [r5, #2]
    cmp     r0, #5
    bne     8f
    ldrh    r0, [r5, #0x1C]
    ldr     r2, =PAGE_W
    cmp     r0, r2
    blo     8f
    ldrh    r0, [r5, #0x1E]
    cmp     r0, #PAGE_H
    blo     8f
    ldr     r7, [r5, #8]
    cmp     r7, #0
    beq     8f
    ldrh    r8, [r5, #0x18]
    lsl     r8, r8, #2
    cmp     r6, #FAV_PAGE
    beq     30f
    cmp     r6, #HINT_PAGE
    beq     10f
    cmp     r6, #COPY_PAGE
    beq     11f
    cmp     r6, #FAIL_PAGE
    beq     12f
    cmp     r6, #LOAD_PAGE
    beq     14f
    ldr     r0, [r6]
    ldr     r1, =AWP_MAGIC
    cmp     r0, r1
    bne     8f
    add     r0, r6, #4
    add     r1, r0, #AWP_DATA - 4
    ldr     ip, =PAGE_FILE
    add     ip, r6, ip
    b       20f
10: ldr     r0, =BASE + (hint_data - blob_start)
    ldr     ip, =BASE + (hint_end - blob_start)
    b       13f
11: ldr     r0, [r4, #V_COPY]           @ V10：拷贝页真的画出来了 → 下一个按键就可以开始拷
    cmp     r0, #1
    moveq   r0, #2
    streq   r0, [r4, #V_COPY]
    ldr     r0, =BASE + (copy_data - blob_start)
    ldr     ip, =BASE + (copy_end - blob_start)
    b       13f
12: ldr     r0, =BASE + (fail_data - blob_start)
    ldr     ip, =BASE + (fail_end - blob_start)
    b       13f
14: ldr     r0, =BASE + (load_data - blob_start)
    ldr     ip, =BASE + (load_end - blob_start)
13: add     r1, r0, #64
20: mov     r9, #PAGE_H
21: mov     r2, r7
    ldr     r3, =PAGE_W
22: add     r6, r1, #2
    cmp     r6, ip
    bhi     8f
    ldrb    r6, [r1], #1
    ldrb    r10, [r1], #1
    cmp     r6, #0
    beq     8f
    cmp     r6, r3
    bhi     8f
    ldr     r10, [r0, r10, lsl #2]
    sub     r3, r3, r6
23: subs    r6, r6, #4                  @ V11c：一次填 4 个（菜单成了叶子，每轮局部重画都画，填色要快）
    strhs   r10, [r2], #4
    strhs   r10, [r2], #4
    strhs   r10, [r2], #4
    strhs   r10, [r2], #4
    bhi     23b
    beq     25f
    add     r6, r6, #4                  @ 剩 1–3 个
24: str     r10, [r2], #4
    subs    r6, r6, #1
    bne     24b
25: cmp     r3, #0
    bne     22b
    add     r7, r7, r8
    subs    r9, r9, #1
    bne     21b
    ldr     r6, [r4, #PAGE_PTR]
    cmp     r6, #LOAD_PAGE              @ V11 加载页：游程画完再盖当前那一帧的三个点
    beq     15f
    cmp     r6, #SPECIAL_MAX            @ 固件里的页没有原色块
    bls     8f
@ V9：游程之后的原色块（x, y, w, h + w*h*3 字节 R,G,B），w 或 h = 0 结束；每块查边界和数据长度，不对就不画这块和后面的
40: add     r0, r1, #8
    cmp     r0, ip
    bhi     49f
    ldrh    r2, [r1]
    ldrh    r3, [r1, #2]
    ldrh    r6, [r1, #4]
    ldrh    r9, [r1, #6]
    mov     r1, r0
    cmp     r6, #0
    cmpne   r9, #0
    beq     49f
    add     r0, r2, r6
    ldr     r10, =PAGE_W
    cmp     r0, r10
    bhi     49f
    add     r0, r3, r9
    cmp     r0, #PAGE_H
    bhi     49f
    mul     r0, r6, r9
    add     r0, r0, r0, lsl #1
    add     r0, r1, r0
    cmp     r0, ip
    bhi     49f
    ldr     r7, [r5, #8]
    mla     r7, r3, r8, r7
    add     r7, r7, r2, lsl #2
41: mov     r2, r7
    mov     r3, r6
42: ldrb    r0, [r1], #1
    ldrb    r10, [r1], #1
    orr     r0, r0, r10, lsl #8
    ldrb    r10, [r1], #1
    orr     r0, r0, r10, lsl #16
    orr     r0, r0, #0xFF000000
    str     r0, [r2], #4
    subs    r3, r3, #1
    bne     42b
    add     r7, r7, r8
    subs    r9, r9, #1
    bne     41b
    b       40b
49: ldr     r0, [r5, #8]
    mov     r1, r8
    mov     r2, r4
    bl      ov_page
    b       8f
30: ldr     r0, [r5, #8]
    mov     r1, r8
    bl      ov_empty
    b       8f
15: ldr     r0, [r4, #V_LOAD]           @ 第几帧（1..3；别的值画第一帧）
    sub     r0, r0, #1
    cmp     r0, #3
    movhs   r0, #0
    ldr     r1, =DOTS_W * DOTS_H * 4
    mul     r0, r1, r0
    ldr     r1, =BASE + (dots_data - blob_start)
    add     r1, r1, r0
    ldr     r7, [r5, #8]
    ldr     r0, =DOTS_Y
    mla     r7, r0, r8, r7
    ldr     r0, =DOTS_X * 4
    add     r7, r7, r0
    mov     r9, #DOTS_H
16: mov     r2, r7
    mov     r3, #DOTS_W
17: ldr     r0, [r1], #4
    str     r0, [r2], #4
    subs    r3, r3, #1
    bne     17b
    add     r7, r7, r8
    subs    r9, r9, #1
    bne     16b
8:  mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, r9, r10, lr}
    ldr     pc, =VIEW_DRAW

@ ov_blit(r0 = 第几块, r1 = 画布像素, r2 = 一行字节数)：整块不透明地画到它自己的位置（src/awww8_overlay.bin）。
@ ov_blit_at：同上，r3 = x | y << 16 指定位置（-1 = 用块自己的位置）。
ov_blit:
    mvn     r3, #0
ov_blit_at:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     lr, r3
    cmp     r0, #OV_COUNT
    bhs     9f
    ldr     r4, =BASE + (ov_data - blob_start)
    add     r3, r4, #1024
    ldr     r3, [r3, r0, lsl #2]
    add     r3, r4, r3
    ldrh    r5, [r3]
    ldrh    r6, [r3, #2]
    cmn     lr, #1
    uxthne  r5, lr
    lsrne   r6, lr, #16
    ldrh    r7, [r3, #4]
    ldrh    r8, [r3, #6]
    add     r3, r3, #8
    mla     r9, r6, r2, r1
    add     r9, r9, r5, lsl #2
1:  mov     r10, r9
    mov     r5, r7
2:  ldrb    r6, [r3], #1
    ldrb    ip, [r3], #1
    cmp     r6, #0
    beq     9f
    cmp     r6, r5
    bhi     9f
    ldr     ip, [r4, ip, lsl #2]
    sub     r5, r5, r6
3:  str     ip, [r10], #4
    subs    r6, r6, #1
    bne     3b
    cmp     r5, #0
    bne     2b
    add     r9, r9, r2
    subs    r8, r8, #1
    bne     1b
9:  pop     {r4, r5, r6, r7, r8, r9, r10, pc}

@ ov_two(r0 = 0..99, r1 = 十位那组的第一块，r4 = 画布，r5 = 行字节数)
ov_two:
    push    {r6, r7, r8, lr}
    mov     r7, #0
1:  cmp     r0, #10
    subhs   r0, r0, #10
    addhs   r7, r7, #1
    bhs     1b
    mov     r6, r0
    add     r8, r1, #10
    add     r0, r1, r7
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    add     r0, r8, r6
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    pop     {r6, r7, r8, pc}

@ ov_page(r0 = 画布像素, r1 = 行字节数, r2 = 视图)：卡上的页画完之后盖的（页面自带顶栏、底栏和胶片页的页码）。
@ 收藏：盖收藏顶栏（收藏标签亮）和页码 kk / mm。胶片 / 收藏：星标、装卷标签（当前这卷 = 已装卷绿底，否则未装卷灰底）。
@ （V19 起关于页不再盖诊断数字；diag_draw 留着不调用）
ov_page:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, r2
    ldr     r7, [r6, #V_MSG]            @ V12：提示页 / 确认页上不盖星标、装卷标签
    cmp     r7, #0
    beq     11f
    cmp     r7, #MSG_VOID               @ V18：作废三页盖张数
    blo     12f
    cmp     r7, #MSG_VDONE
    bhi     9f
    mov     r0, r4
    mov     r1, r5
    mov     r2, r6
    bl      void_ov
    b       9f
12: cmp     r7, #MSG_LOAD               @ V13：装卷确认页盖待装那卷的卷盒
    bne     9f
    mov     r0, r4
    mov     r1, r5
    mov     r2, r6
    bl      dlg_ov
    b       9f
11:
    ldr     r7, [r6, #V_TAB]
    cmp     r7, #TAB_FAV
    bne     2f
    mov     r0, #OV_TAB_FAV
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    ldr     r0, [r6, #V_POS]
    bl      fav_count
    mov     r8, r0
    mov     r0, r1
    mov     r1, #OV_DIG
    bl      ov_two
    mov     r0, r8
    mov     r1, #OV_DIG + 20
    bl      ov_two
2:  cmp     r7, #TAB_FILM
    bhi     5f
    ldr     r0, [r6, #V_POS]
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    moveq   r0, #OV_STAR_OFF
    movne   r0, #OV_STAR_ON
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    ldr     r0, [r6, #V_POS]
    bl      film_at
    mov     r8, r0
    bl      cur_film
    cmp     r0, r8
    moveq   r0, #OV_BADGE_ON
    movne   r0, #OV_BADGE_OFF
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    b       9f
5:  cmp     r7, #TAB_CAM                @ V12 定稿
    bne     6f
    mov     r0, r4
    mov     r1, r5
    mov     r2, r6
    bl      cam_ov
    b       9f
6:  cmp     r7, #TAB_SD
    bne     7f
    mov     r0, r4
    mov     r1, r5
    mov     r2, r6
    bl      sd_ov
    b       9f
7:                                      @ V19：关于 → 本机信息 不再盖诊断数字（正式版，机主 2026-12-01）
9:  pop     {r4, r5, r6, r7, r8, pc}

@ ov_empty(r0 = 画布像素, r1 = 行字节数)：收藏空页（整页一块）
ov_empty:
    push    {r4, lr}
    mov     r2, r1
    mov     r1, r0
    mov     r0, #OV_FAV_EMPTY
    bl      ov_blit
    pop     {r4, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ V12 录像画幅（reports/v11-plan.md 22.1 / 22.3）。原厂 MOV 封装库 MP4FLib（Thumb、未优化编译）先把整个 moov 每个盒的大小算好
@ （大小方法 +0x28，从上往下递归，0x53130a04 / 0x53137c8c），再按顺序写（0x53138770：写大小、写盒名、调写方法 +0x30）。
@ 我们换掉三种盒的方法指针（各自建盒函数里的 movw/movt，tools/build_v13.py 改）：
@   · avcC 大小：原厂算完后，按画幅把 SPS 裁切窗口改成居中裁（src/mov12.c），盒大小换成新长度；同时记下这次的裁切尺寸（MV_OK）；
@   · avc1 大小：先清 MV_OK，原厂算（会算到 avcC），裁了就 +40（clap 干净孔径盒）；
@   · avc1 写：原厂写完（含子盒）后追加 clap；avcC 写：裁了就写新 avcC；tkhd 写：裁了、而且是 1920x1080 的视频轨，宽高改成裁后的。
@ 只在：录像模式、装了 AWWW 胶片、质感画幅不是 3:2 / 16:9、原厂正在录（或 8 秒内录过）时裁。SPS 不是原厂那种（已经裁过、不是 1920x1088）
@ 就整套不改。机主 2026-11-29 在 DaVinci Resolve、苹果里看过这种写法的样片：都居中、不变形。
    .equ MV_OK,         0x70            @ AW_RAM：这一轮 moov 的裁切尺寸（宽 | 高 << 16；0 = 不裁）
    .equ MV_CHK,        0x68            @ AW_RAM：最近一次看到"正在录"的时刻：校验（MV_MAGIC ^ 时刻）、时刻
    .equ MV_T,          0x6C
    .equ MV_MAGIC,      0x4157C1A9
    .equ MV_WIN_MS,     8000
    .equ MP4_AVCC_SIZE, 0x53135E31      @ 原厂方法（Thumb，地址带 1）
    .equ MP4_AVCC_WRITE,0x53135EB9
    .equ MP4_AVC1_SIZE, 0x53133D01
    .equ MP4_AVC1_WRITE,0x53133DE9
    .equ MP4_TKHD_WRITE,0x53131A55
    .equ MP4_PUT,       0x5313C9CD      @ 写字节（流, 指针, 长度）-> 0 成功
    .equ AVCC_TYPE,     0x61766343      @ 盒对象 +4 = 盒名（'avcC' 按大端读成的数）
    .equ AVCC_CAP,      128

@ mov_seen()：录像模式下原厂正在录 → 记下时刻。遮幅画函数每轮叫（录像模式才叫）。只改 r0-r3、ip。
mov_seen:
    push    {r4, lr}
    bl      rec_state
    cmp     r0, #0
    popeq   {r4, pc}
    bl      now_ms
    ldr     r1, =AW_RAM
    str     r0, [r1, #MV_T]
    ldr     r2, =MV_MAGIC
    eor     r2, r2, r0
    str     r2, [r1, #MV_CHK]
    pop     {r4, pc}

@ mov_dims() -> r0 = 裁切尺寸（宽 | 高 << 16）/ 0 = 不裁。
mov_dims:
    push    {r4, lr}
    bl      is_movie
    cmp     r0, #0
    beq     8f
    bl      cur_film                    @ 卸卷 = 原机
    cmp     r0, #0
    beq     8f
    bl      rec_state
    cmp     r0, #0
    bne     2f
    bl      now_ms                      @ 停录那一刻状态可能已经回 0：8 秒内录过也算
    ldr     r1, =AW_RAM
    ldr     r2, [r1, #MV_T]
    ldr     r3, [r1, #MV_CHK]
    ldr     ip, =MV_MAGIC
    eor     ip, ip, r2
    cmp     ip, r3
    bne     8f
    sub     r0, r0, r2
    ldr     r1, =MV_WIN_MS
    cmp     r0, r1
    bhs     8f
2:  mov     r0, #3                      @ 质感第 4 项：画幅档位（录像不看机内静态画幅）
    bl      tex_get
    cmp     r0, #7
    bhi     8f
    ldr     r1, =BASE + (mov_sizes - blob_start)
    ldr     r0, [r1, r0, lsl #2]
    pop     {r4, pc}
8:  mov     r0, #0
    pop     {r4, pc}

@ mov_avcc_new(r0 = avcC 盒对象, r1 = 输出（AVCC_CAP 字节）, r2 = 裁切尺寸) -> r0 = 新 avcC 长度 / 0
mov_avcc_new:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    movs    r6, r2
    beq     8f
    ldr     r0, [r4, #4]
    ldr     r1, =AVCC_TYPE
    cmp     r0, r1
    bne     8f
    ldr     r0, [r4, #0x34]
    ldr     r1, [r4, #0x38]
    cmp     r0, #0
    beq     8f
    sub     sp, sp, #8
    str     r5, [sp]
    mov     r2, #AVCC_CAP
    str     r2, [sp, #4]
    lsl     r2, r6, #16
    lsr     r2, r2, #16
    lsr     r3, r6, #16
    bl      mov_avcc_crop
    add     sp, sp, #8
    pop     {r4, r5, r6, pc}
8:  mov     r0, #0
    pop     {r4, r5, r6, pc}

@ avcC 大小方法（r0 = 盒对象）
mp4_avcc_size:
    push    {r4, r5, r6, lr}
    sub     sp, sp, #AVCC_CAP
    mov     r4, r0
    ldr     r3, =MP4_AVCC_SIZE
    blx     r3
    mov     r5, r0
    bl      mov_dims
    mov     r6, r0
    mov     r2, r0
    mov     r1, sp
    mov     r0, r4
    bl      mov_avcc_new
    cmp     r0, #0
    moveq   r6, #0
    addne   r0, r0, #8
    strne   r0, [r4]
    ldr     r1, =AW_RAM
    str     r6, [r1, #MV_OK]
    mov     r0, r5
    add     sp, sp, #AVCC_CAP
    pop     {r4, r5, r6, pc}

@ avcC 写方法（r0 = 流, r1 = 盒对象）
mp4_avcc_write:
    push    {r4, r5, r6, lr}
    sub     sp, sp, #AVCC_CAP
    mov     r5, r0
    mov     r4, r1
    ldr     r2, =AW_RAM
    ldr     r2, [r2, #MV_OK]
    mov     r1, sp
    mov     r0, r4
    bl      mov_avcc_new
    ldr     r1, [r4]
    sub     r1, r1, #8
    cmp     r0, #0                      @ 不裁（或算不出来）→ 原厂写
    beq     5f
    cmp     r0, r1                      @ 和大小那一步一致才写新的
    bne     5f
    mov     r2, r0
    mov     r1, sp
    mov     r0, r5
    ldr     r3, =MP4_PUT
    blx     r3
    b       9f
5:  mov     r0, r5
    mov     r1, r4
    ldr     r3, =MP4_AVCC_WRITE
    blx     r3
9:  add     sp, sp, #AVCC_CAP
    pop     {r4, r5, r6, pc}

@ mov_is1080(r4 = avc1 盒对象) -> Z = 1：宽 1920、高 1080（+0x54 / +0x56）。只改 r0、r1。
mov_is1080:
    ldrh    r0, [r4, #0x54]
    cmp     r0, #1920
    bxne    lr
    ldrh    r0, [r4, #0x56]
    ldr     r1, =1080
    cmp     r0, r1
    bx      lr

@ avc1 大小方法（r0 = 盒对象）
mp4_avc1_size:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     r1, =AW_RAM
    mov     r2, #0
    str     r2, [r1, #MV_OK]            @ 子盒 avcC 的大小那一步再置
    ldr     r3, =MP4_AVC1_SIZE
    blx     r3
    mov     r5, r0
    ldr     r1, =AW_RAM
    ldr     r2, [r1, #MV_OK]
    cmp     r2, #0
    beq     9f
    bl      mov_is1080
    movne   r2, #0
    strne   r2, [r1, #MV_OK]
    ldreq   r2, [r4]
    addeq   r2, r2, #40
    streq   r2, [r4]
9:  mov     r0, r5
    pop     {r4, r5, r6, pc}

@ avc1 写方法（r0 = 流, r1 = 盒对象）：原厂写完（含 avcC、colr）后追加 40 字节 clap（宽, 1, 高, 1, 0, 1, 0, 1 = 居中）
mp4_avc1_write:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    mov     r4, r1
    ldr     r3, =MP4_AVC1_WRITE
    blx     r3
    cmp     r0, #0
    bne     9f
    ldr     r1, =AW_RAM
    ldr     r6, [r1, #MV_OK]
    cmp     r6, #0
    beq     9f
    bl      mov_is1080
    movne   r0, #0
    bne     9f
    sub     sp, sp, #40
    mov     r0, #40
    rev     r0, r0
    str     r0, [sp]
    ldr     r0, =0x70616C63             @ "clap"
    str     r0, [sp, #4]
    lsl     r0, r6, #16
    lsr     r0, r0, #16
    rev     r0, r0
    str     r0, [sp, #8]
    lsr     r0, r6, #16
    rev     r0, r0
    str     r0, [sp, #16]
    mov     r0, #0x01000000             @ 大端 1
    str     r0, [sp, #12]
    str     r0, [sp, #20]
    str     r0, [sp, #28]
    str     r0, [sp, #36]
    mov     r0, #0
    str     r0, [sp, #24]
    str     r0, [sp, #32]
    mov     r0, r5
    mov     r1, sp
    mov     r2, #40
    ldr     r3, =MP4_PUT
    blx     r3
    add     sp, sp, #40
9:  pop     {r4, r5, r6, pc}

@ tkhd 写方法（r0 = 流, r1 = 盒对象）：裁了、而且是 1920x1080 的轨（+0x80 / +0x84，16.16）→ 宽高换成裁后的，再交原厂写
mp4_tkhd_write:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    mov     r4, r1
    ldr     r1, =AW_RAM
    ldr     r6, [r1, #MV_OK]
    cmp     r6, #0
    beq     5f
    ldr     r0, [r4, #0x80]
    cmp     r0, #(1920 << 16)
    bne     5f
    ldr     r0, [r4, #0x84]
    ldr     r1, =(1080 << 16)
    cmp     r0, r1
    bne     5f
    lsl     r0, r6, #16
    str     r0, [r4, #0x80]
    lsr     r0, r6, #16
    lsl     r0, r0, #16
    str     r0, [r4, #0x84]
5:  mov     r0, r5
    mov     r1, r4
    ldr     r3, =MP4_TKHD_WRITE
    blx     r3
    pop     {r4, r5, r6, pc}

@ ---------------------------------------------------------------------------
@ V25 录像机内回放（reports/v25-plan.md；机主 2026-12-04 诊断样片 R0009901–08）：
@ 相机回放按视频轨 tkhd 的宽高摆画面：宽不是 1920 → 横条花屏（9903 / 9905），高改小 → 自己裁、播放时跳（9907）；SPS 裁切、clap 都不看。
@ 电脑要 tkhd 裁后宽高（苹果 naturalSize、DaVinci），所以文件照 V12 写，改相机"读"：
@   · mp4_tkhd_read：tkhd 读方法（建盒函数 0x53131C4E 的 movw/movt，原 0x531318AD）原厂读完后，宽高正好是我们写的录像裁切尺寸
@     （mov_sizes 里非 0 的，整数）→ 盒对象里换回 1920x1080。V12 起录的画幅录像在相机里都按原厂 16:9 正常放。
@   · mv_set：录像厂商注释填值器（H264MakernoteEntryDataSetter 虚表 0x53D32718，原 0x5361BB4C）原厂填完 0x22A（原厂全 0 缓冲）后，
@     前 12 字节全 0、类型 7 → 录像模式 + 装了胶片 + 画幅是会裁的档：写 "AWWW" 版本 胶片号 质感五项（同照片 0x208，第 9 字节 = 画幅）。
@   · mv_extract：录像注释提取器（虚表 0x53D32968，原 0x5361E760；目标表 [提取器+0x10]）标签 0 清胶片格；0x22A 带 AWWW → 胶片格 =
@     PB_MMARK | 画幅，这一项不交原厂（原厂看不到我们的字节）。回放把整张表拷进回放数据模型 +0x18C（机主验：照片→录像时胶片图标消失）。
@   · 回放单张 / 回放录像（PlaybackMovieController 0x53B31F50）都挂 pb 视图；pb_draw 里 pbm_mask 按 mask_rects 第 8+画幅 项只填透明像素（纯黑），
@     换片 / 没有了按 PB_MDREW 擦。录像不画胶片图标（pb_film 只认 PB_MARK）。V25 之前录的录像没有标记，不画。
    .equ PBM_VTABLE,    0x53B31F50      @ PlaybackMovieController 虚表（RTTI 23PlaybackMovieController）
    .equ MV_SETTER,     0x5361BB4C      @ H264MakernoteEntryDataSetter +0x10 原厂填值
    .equ MV_SET_SLOT,   0x53D32718
    .equ MV_EXTRACT,    0x5361E760      @ PentaxMakernoteVideoMetaDataExtractor +0x10 原厂提取
    .equ MV_EXT_SLOT,   0x53D32968
    .equ MH_EXTRACT,    0x53617ED4      @ V26：PentaxMakernoteH264MetaDataExtractor +0x10 原厂提取（回放录像走这个）
    .equ MH_EXT_SLOT,   0x53D32218
    .equ MP4_TKHD_READ, 0x531318AD      @ tkhd 读方法（Thumb）
    .equ MV_TAG,        0x22A
    .equ PB_MMARK,      0x41575600      @ 录像格子 = "AWV" << 8 | 画幅（1..7，mov_sizes 非 0 的档）
    .equ PB_MDREW,      0xF1            @ pb 视图对象里：上次画的录像画幅（0 = 没画）

@ mv_crop_ok(r0 = 画幅档) -> Z 置位 = 不是会裁的档。只改 r1、r2。
mv_crop_ok:
    cmp     r0, #7
    bhi     8f
    cmp     r0, #0
    beq     8f
    ldr     r1, =BASE + (mov_sizes - blob_start)
    ldr     r2, [r1, r0, lsl #2]
    cmp     r2, #0
    bx      lr
8:  movs    r1, #0
    bx      lr

@ mp4_tkhd_read(盒的读方法，参数原样交原厂；r1 = 盒对象)：原厂读完，宽高（16.16，+0x80 / +0x84）= 我们的录像裁切尺寸 → 1920x1080。
mp4_tkhd_read:
    push    {r4, r5, r6, lr}
    mov     r4, r1
    ldr     ip, =MP4_TKHD_READ
    blx     ip
    mov     r5, r0
    cmp     r4, #0
    beq     9f
    ldr     r0, [r4, #0x80]
    ldr     r1, [r4, #0x84]
    orr     r2, r0, r1
    lsls    r2, r2, #16                 @ 有小数部分：不是我们写的
    bne     9f
    lsr     r0, r0, #16
    lsr     r1, r1, #16
    orr     r6, r0, r1, lsl #16
    ldr     r1, =BASE + (mov_sizes - blob_start)
    mov     r0, #0
1:  ldr     r2, [r1, r0, lsl #2]
    cmp     r2, #0                      @ 0 = 不裁的档
    beq     3f
    cmp     r2, r6
    beq     2f
3:  add     r0, r0, #1
    cmp     r0, #8
    blo     1b
    b       9f
2:  mov     r0, #(1920 << 16)
    str     r0, [r4, #0x80]
    ldr     r0, =(1080 << 16)
    str     r0, [r4, #0x84]
9:  mov     r0, r5
    pop     {r4, r5, r6, pc}

@ mv_aspect() -> r0 = 这条录像要记的画幅档（1..7）/ 0。主记录单例没构造 → 0（不去构造）。只改 r0–r3、ip。
mv_aspect:
    push    {r4, lr}
    ldr     r0, =UD_GUARD
    ldr     r0, [r0]
    tst     r0, #1
    beq     8f
    bl      is_movie
    cmp     r0, #0
    beq     8f
    bl      cur_film
    cmp     r0, #0
    beq     8f
    mov     r0, #3
    bl      tex_get
    mov     r4, r0
    bl      mv_crop_ok
    beq     8f
    mov     r0, r4
    pop     {r4, pc}
8:  mov     r0, #0
    pop     {r4, pc}

@ mv_set(r0 = 填值器, r1 = 条目)：虚表挂点。原厂先填，返回值原样交回。
mv_set:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r1
    ldr     ip, =MV_SETTER
    blx     ip
    mov     r5, r0
    ldrh    r1, [r4, #4]
    movw    r2, #MV_TAG
    cmp     r1, r2
    bne     9f
    ldrh    r1, [r4, #6]
    cmp     r1, #7
    bne     9f
    ldr     r1, [r4, #8]
    cmp     r1, #MN_OURS
    blo     9f
    ldr     r6, [r4, #0x10]
    cmp     r6, #0
    beq     9f
    mov     r1, #0
    mov     r2, #0
1:  ldrb    r3, [r6, r1]
    orr     r2, r2, r3
    add     r1, r1, #1
    cmp     r1, #MN_OURS
    blo     1b
    cmp     r2, #0                      @ 原厂有数据（机内编辑）：不动
    bne     9f
    bl      mv_aspect
    cmp     r0, #0
    beq     9f
    bl      cur_film
    strb    r0, [r6, #5]
    mov     r0, #'A'
    strb    r0, [r6]
    mov     r0, #'W'
    strb    r0, [r6, #1]
    strb    r0, [r6, #2]
    strb    r0, [r6, #3]
    mov     r0, #MN_VER
    strb    r0, [r6, #4]
    mov     r7, #0
2:  mov     r0, r7
    bl      tex_get
    add     r1, r6, r7
    strb    r0, [r1, #6]
    add     r7, r7, #1
    cmp     r7, #TEX_ITEMS
    blo     2b
9:  mov     r0, r5
    pop     {r4, r5, r6, r7, r8, pc}

@ V26：相机回放录像用的是 H264ContentsReadService（内容对象 +0x180 那张表，0x534F0F94 拷进回放信息 +0x18C），
@ 不是 V25 挂的 VideoContentsReadService（+0x15C，回放不用）。两个提取器的目标表都在 [提取器+0x10]，读法一样，只是交回的原厂函数不同。
    .macro MV_EXT stock
    cmp     r2, #4
    bne     9f
    ldrh    r3, [r1, #4]
    cmp     r3, #0
    beq     1f
    movw    ip, #MV_TAG
    cmp     r3, ip
    bne     9f
    push    {r0, r1, r2, r4, r5, lr}
    ldrh    r3, [r1, #6]
    cmp     r3, #7
    bne     8f
    ldr     r3, [r1, #8]
    cmp     r3, #MN_OURS
    blo     8f
    ldr     r4, [r1, #0x10]
    cmp     r4, #0
    beq     8f
    ldrb    r3, [r4]
    cmp     r3, #'A'
    ldrbeq  r3, [r4, #1]
    cmpeq   r3, #'W'
    ldrbeq  r3, [r4, #2]
    cmpeq   r3, #'W'
    ldrbeq  r3, [r4, #3]
    cmpeq   r3, #'W'
    ldrbeq  r3, [r4, #4]
    cmpeq   r3, #MN_VER
    bne     8f
    ldrb    r0, [r4, #9]                @ 质感第 4 项 = 画幅
    mov     r5, r0
    bl      mv_crop_ok
    beq     8f
    ldr     r0, [sp]
    ldr     r3, [r0, #0x10]
    cmp     r3, #0
    ldrne   ip, =PB_MMARK
    orrne   ip, ip, r5
    strne   ip, [r3, #PB_KEY * 4]
    pop     {r0, r1, r2, r4, r5, lr}
    mov     r0, #1
    bx      lr
8:  pop     {r0, r1, r2, r4, r5, lr}
    b       9f
1:  ldr     r3, [r0, #0x10]
    cmp     r3, #0
    movne   ip, #0
    strne   ip, [r3, #PB_KEY * 4]
9:  ldr     pc, =\stock
    .endm

@ mv_extract(r0 = 提取器, r1 = 条目, r2 = 种类)：虚表挂点。只改 r3、ip（交原厂时）；吞掉我们的 0x22A 时返回 1。
@ V25：PentaxMakernoteVideoMetaDataExtractor（虚表格 0x53D32968，原 0x5361E760）。
mv_extract:
    MV_EXT MV_EXTRACT
    .ltorg

@ V27：原厂逐项遍历 0x535C1B64 是经提取器的第二个基类（对象 +4）、第二张虚表 [+0xC] 调的（转接口 sub r0,#4; b 原厂提取），
@ 不经第一张虚表那一格——V25 / V26 挂在第一张虚表上，真机回放走不到（照片提取器只有一张虚表，所以照片一直对）。
@ 这里两个转接口：第二张虚表 +0xC 那一格改指这里，先减 4 回到整个对象，再进我们的读法。
mv_ext_thunk:                           @ Video 提取器第二张虚表 0x53D32984（原 0x5361EC18）
    sub     r0, r0, #4
    b       mv_extract
mh_ext_thunk:                           @ H264 提取器第二张虚表 0x53D32234（原 0x536183B4）——回放录像真正走的
    sub     r0, r0, #4
    b       mh_extract

@ mh_extract：同上，V26 PentaxMakernoteH264MetaDataExtractor（虚表格 0x53D32218，原 0x53617ED4）——相机回放录像真正走的这个。
mh_extract:
    MV_EXT MH_EXTRACT

@ pbm_asp() -> r0 = 回放当前这条录像的画幅（1..7）/ 0。只改 r0–r3。
pbm_asp:
    ldr     r1, =PB_GUARD
    ldr     r1, [r1]
    tst     r1, #1
    moveq   r0, #0
    bxeq    lr
    ldr     r1, =PB_VALUE
    ldr     r1, [r1]
    bic     r2, r1, #0xFF
    ldr     r3, =PB_MMARK
    cmp     r2, r3
    movne   r0, #0
    bxne    lr
    and     r0, r1, #0xFF
    push    {lr}
    bl      mv_crop_ok
    pop     {lr}
    moveq   r0, #0
    bx      lr

@ rect_paint(r0 = mask_rects 项, r1 = 0 填 / 1 擦, r2 = 画布像素, r3 = 行字节数)：框外整屏（PAGE_W x PAGE_H）填 / 擦 MASK_PIX。
rect_paint:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r5, r1
    mov     r7, r2
    mov     r8, r3
    ldr     r1, =BASE + (mask_rects - blob_start)
    add     r1, r1, r0, lsl #3
    ldrh    r6, [r1]                    @ x0
    ldrh    r9, [r1, #2]                @ y0
    ldrh    r10, [r1, #4]
    ldrh    r4, [r1, #6]
    add     r4, r9, r4                  @ y1
    add     r10, r6, r10                @ x1
    ldr     r3, =MASK_PIX
    mov     r1, #0
1:  cmp     r1, r9
    blo     2f
    cmp     r1, r4
    bhs     2f
    mov     r0, r7
    mov     r2, r6
    bl      7f
    add     r0, r7, r10, lsl #2
    ldr     r2, =PAGE_W
    sub     r2, r2, r10
    bl      7f
    b       3f
2:  mov     r0, r7
    ldr     r2, =PAGE_W
    bl      7f
3:  add     r7, r7, r8
    add     r1, r1, #1
    cmp     r1, #PAGE_H
    blo     1b
    pop     {r4, r5, r6, r7, r8, r9, r10, pc}
7:  cmp     r5, #0
    beq     mask_fill
    b       mask_unfill

@ pbm_mask(r0 = pb 视图, r1 = 画布像素, r2 = 行字节数)：录像画幅黑边。换了 / 没了先擦上次的。只改 r0–r3、ip。
pbm_mask:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r7, r1
    mov     r8, r2
    bl      pbm_asp
    mov     r6, r0
    ldrb    r5, [r4, #PB_MDREW]
    cmp     r5, #0
    cmpne   r5, r6
    beq     2f
    add     r0, r5, #8
    mov     r1, #1
    mov     r2, r7
    mov     r3, r8
    bl      rect_paint
2:  strb    r6, [r4, #PB_MDREW]
    cmp     r6, #0
    beq     9f
    add     r0, r6, #8
    mov     r1, #0
    mov     r2, r7
    mov     r3, r8
    bl      rect_paint
9:  pop     {r4, r5, r6, r7, r8, pc}

    .ltorg

    .ltorg

    .align 2
mov_sizes:                              @ 质感画幅档位 → 录像裁切尺寸（宽 | 高 << 16；1920x1080 里居中，宽高都是 4 的倍数）
    .word   0                           @ 3:2 = 片门全开（原机 16:9，机主定义）
    .word   1440 | (1080 << 16)         @ 4:3
    .word   1080 | (1080 << 16)         @ 1:1
    .word   1920 | (816 << 16)          @ 2.35:1（47:20）
    .word   0                           @ 16:9 = 原机
    .word   864 | (1080 << 16)          @ 4:5
    .word   924 | (1080 << 16)          @ 6:7
    .word   1920 | (708 << 16)          @ 65:24

@ 录像画幅：SPS 改写（src/mov12.c 编出来的，tools/build_v13.py 生成 src/mov12.inc，别手改）
    .p2align 4
    .include "mov12.inc"
    .include "gb12.inc"
    .include "roll20.inc"                 @ V20：片边合成（src/roll20.c，roll18.c 省计算量版，画面一样）
    .include "v18_roll.s"                 @ V12 一卷 36 张：状态、按键、DISP、片边视图（V18 版）
    .include "menu18.inc"                 @ V18：菜单动态部分 + 作废页张数（src/menu18.c）
    .include "jd12.inc"                   @ V12 定稿：缩略图 JPEG 解码（src/jd12.c）
    .include "gbx18.inc"                  @ V18：关机图对账（src/gbx18.c；名字存大写）
    .include "gb422.inc"                  @ V28：关机图 4:4:4 → 4:2:2（src/gb422.c）
    .p2align 2                            @ V28：gb422.inc 末尾是字节表，后面接代码先对齐
    .include "v28_menu.s"                 @ V28：v18_menu.s + 导入时 4:4:4 转 4:2:2
    .include "void18.inc"                 @ V18：作废清单（src/void18.c）
    .include "v18_void.s"                 @ V18：作废删除、Fn 指引、片边状态
    .include "v21_fnlist.s"               @ V21：开机 Fn 快捷说明框（上着卷不显示）
    .p2align 2

@ ---------------------------------------------------------------------------
@ 质感出图的计算部分：src/tex_fx.c 编出来的（tools/build_tex.py 生成 src/tex_fx.inc，别手改）
    .p2align 4
    .include "tex_fx23.inc"                @ V23：照片画幅真裁切（src/tex_fx23.c）；其余同 tex_fx22
    .p2align 2

@ ---------------------------------------------------------------------------
@ 只读数据
film_order:                             @ 52 卷的显示顺序（胶片号）：V10 按品牌，tools/build_v10.py 核对和 tools/film_order.py 的 ORDER10 一致
    .byte   1, 2, 31, 29, 30, 13, 12, 20, 28, 35, 9, 4, 22, 27, 14, 34
    .byte   16, 19, 15, 5, 21, 6, 8, 11, 3, 38, 7, 26, 40, 41, 24, 25
    .byte   18, 52, 33, 43, 42, 36, 10, 32, 44, 45, 39, 17, 37, 46, 23, 47
    .byte   48, 49, 50, 51
fav_offs:
    .byte   0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x3E, 0x3F
tex_offs:                               @ 颗粒、HDF 柔光、时间戳、画幅、V11 暗角（V8 去掉漏光后空出来的 +0x57）
    .byte   0x55, 0x56, 0x61, 0x62, 0x57
tex_levels:                             @ 每项几档（和卡上 S01A–D、S02A–D、S03A–C、S04A–H、S05A–D 对应）
    .byte   4, 4, 3, 8, 4
diag_bytes:                             @ V4D / V5D 诊断记录占的字节；标志 +0x76 放最后
    .byte   0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x37, 0x3D, 0x3E, 0x3F, 0x55, 0x56, 0x57
    .byte   0x61, 0x62, 0x63, 0x69, 0x6A, 0x6B, 0x75, 0x77, 0x76, 0

@ 虚表：GroupView（0x53C0A160）的 22 项拷贝，前面带 offset-to-top 和 typeinfo，+0x4C 换成 awww_draw。
    .align 2
    .word   0
    .word   0x53C0A1B8
awww_vtable:
    .word   0x53393C30, 0x53393C58, 0x533AC888, 0x533AD634
    .word   0x533AB3C4, 0x53390C2C, 0x533AB548, 0x533AD318
    .word   0x533AB3CC, 0x533AB4D4, 0x533AB5D8, 0x533AC120
    .word   0x533ABA64, 0x53393BE8, 0x533AB46C, 0x533ACE44
    .word   0x533AB484, 0x53393C88, 0x533AB48C
    .word   BASE + (awww_draw - blob_start)
    .word   0x533AB4CC, 0x533AB7D4

@ V10 遮幅视图的虚表：同上，+0x4C 换成 mask_draw
    .align 2
    .word   0
    .word   0x53C0A1B8
mask_vtable:
    .word   0x53393C30, 0x53393C58, 0x533AC888, 0x533AD634
    .word   0x533AB3C4, 0x53390C2C, 0x533AB548, 0x533AD318
    .word   0x533AB3CC, 0x533AB4D4, 0x533AB5D8, 0x533AC120
    .word   0x533ABA64, 0x53393BE8, 0x533AB46C, 0x533ACE44
    .word   0x533AB484, 0x53393C88, 0x533AB48C
    .word   BASE + (mask_draw - blob_start)
    .word   0x533AB4CC, 0x533AB7D4

pb_vtable:                              @ V12 回放图标视图：同 mask_vtable，+0x4C 画 = pb_draw
    .word   0x53393C30, 0x53393C58, 0x533AC888, 0x533AD634
    .word   0x533AB3C4, 0x53390C2C, 0x533AB548, 0x533AD318
    .word   0x533AB3CC, 0x533AB4D4, 0x533AB5D8, 0x533AC120
    .word   0x533ABA64, 0x53393BE8, 0x533AB46C, 0x533ACE44
    .word   0x533AB484, 0x53393C88, 0x533AB48C
    .word   BASE + (pb_draw - blob_start)
    .word   0x533AB4CC, 0x533AB7D4

@ V10 各画幅在 720x480 取景画面上的保留框 x0, y0, 宽, 高（tex_fx10.c active_rect 同一公式；tools/emu_v10.py 核对）
    .align 2
mask_rects:
    .hword  0, 0, 720, 480              @ 3:2
    .hword  40, 0, 640, 480             @ 4:3
    .hword  120, 0, 480, 480            @ 1:1
    .hword  0, 86, 720, 306             @ 2.35:1
    .hword  0, 38, 720, 404             @ 16:9
    .hword  168, 0, 384, 480            @ 4:5
    .hword  154, 0, 410, 480            @ 6:7
    .hword  0, 106, 720, 266            @ 65:24
@ V12 录像（档位 + 8；3:2、16:9 不画）：1920x1080 裁切尺寸（mov_sizes）换算到屏上 720 宽的 16:9 画面
    .hword  0, 0, 720, 480              @ 录像 3:2：不裁（不画）
    .hword  90, 0, 540, 480             @ 录像 4:3（1440x1080，只遮左右）
    .hword  158, 0, 404, 480            @ 录像 1:1（1080x1080，只遮左右）
    .hword  0, 86, 720, 306             @ 录像 2.35:1（1920x816，16:9 画面居中）
    .hword  0, 0, 720, 480              @ 录像 16:9：不裁（不画）
    .hword  198, 0, 324, 480            @ 录像 4:5（864x1080，只遮左右）
    .hword  186, 0, 346, 480            @ 录像 6:7（924x1080，只遮左右）
    .hword  0, 106, 720, 266            @ 录像 65:24（1920x708，16:9 画面居中）

    .align 2
hint_data:
    .incbin "awww10_hint.bin"        @ V10：提示页 / 正在拷进相机 / 没能拷进相机（tools/make_hint.py --v10）
hint_end:
    .align 2
copy_data:
    .incbin "awww10_copy.bin"
copy_end:
    .align 2
fail_data:
    .incbin "awww10_fail.bin"
fail_end:
    .align 2
load_data:
    .incbin "awww11_loading.bin"     @ V11：开机加载页（tools/make_hint.py --v11）
load_end:
    .align 2
dots_data:
    .incbin "awww11_dots.bin"        @ V11：三个点 3 帧 x 48x14（tools/design_loading11b.py --fw）
    .align 2
page_names:                             @ V10：卡上全部页面的名字（拷进相机用）
    .include "awww19_names.inc"
    .align 2
ov_data:
    .incbin "awww19_overlay.bin"
    .p2align 2
roll_art:                               @ V18 片边素材（tools/make_roll18.py → src/roll18_art.bin）
    .incbin "roll18_art.bin"
    .align 2
menu_art:                               @ V18：菜单动态部分的素材（tools/make_menu18.py → src/menu18_art.bin）
    .incbin "menu18_art.bin"
menu_art_end:
roll_art_end:
    .align 2
pb_icons:                               @ V12 回放胶片图标：胶片 1..PB_FILMS，每卷 64x64 u16
    .incbin "pb_icons12.bin"
    .p2align 4
tex_tables:                             @ 颗粒纹理 + 查找表（tools/tex_model.py 生成）
    .incbin "tex_tables23.bin"
    .align 2
awww_note:                              @ V19：给拆包的人看的一段话（机主 2026-12-01 原话 + 英文），纯数据，程序不读
    .incbin "awww19_note.txt"
    .align 2
blob_end:

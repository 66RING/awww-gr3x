@ AWWW 菜单：入口（取景按键）+ 视图（挂在取景根视图下面的一个子视图）。
@ 入口：原厂 0x53222838 的 `bl 0x5320C844`（取景画面专用按键处理，只在当前界面 0x08000000 /
@       0x08000002 时才会走到）改成 `bl awww_on_action`；不处理的按键原样尾调用 0x5320C844。
@ 只用原厂机制：GroupView 构造、AddChild（虚表 +0x30）、SetVisible、View::Draw。
@ 本文件只在仿真里跑；还不是上机构建。地址全部来自 GR IIIx 1.60 RTOS。
@
@ 视图对象 = GroupView（0xF0 字节）+ 我们自己的字段：
@   +0xF0  页面指针（卡上 RnnA.AWP 整个文件读进来的缓冲区：256 色调色板 + 逐行游程，格式见 tools/make_pages.py）；
@          = HINT_PAGE 时画固件里的提示页（同样的游程，16 色调色板）
@          = FAV_PAGE 时画"收藏还空着"的提示（固件里的叠加图拼成）
@ 虚表 = GroupView 虚表的一份拷贝，只把 +0x4C（Draw）换成 awww_draw。
@ 收藏（2026-11-25）：顶部标签 收藏 / 胶片 / 质感 / 关于，ADJ 在收藏和胶片之间切；↑ 给当前这卷加星 / 去星。
@   收藏记在主记录的对齐空位（tools/rec_spare_scan.py：原厂读档修正和恢复设置都不碰）：
@   +0x1D/+0x1E/+0x1F/+0x35/+0x36 = 35 卷的星（第 n 卷 = 第 (n-1)/8 个字节的 (n-1)%8 位），+0x37 = 0x5F，
@   +0x3D = 五个字节异或 ^ 0x6B；对不上就当没有收藏。按胶片号记，以后改显示顺序不影响。恢复设置不清收藏。
@   收藏页 = 只在加了星的卷之间翻（按原来的显示顺序），页码换成"第几卷 / 收藏几卷"。
@   顶栏、底栏、星、收藏页码都是固件里的叠加图（tools/make_overlays.py），卡上的胶片页不用改。

    .syntax unified
    .arm
    .text

    .equ BASE,          0x54100000      @ 仿真里代码装载地址（离调用点 0x53222838 在 bl 的 ±32MB 内）；上机时换成真正的空闲区地址
    .equ OP_NEW,        0x536AF2A8
    .equ GROUPVIEW_CTOR,0x53393CB4      @ (this, x, y, w, [sp]=h)
    .equ SET_VISIBLE,   0x533AD3C0      @ (view, 0/1)
    .equ VIEW_DRAW,     0x533AB9BC      @ 基类 Draw(view, surface)：清脏标志、画子视图
    .equ PAGE_W,        720
    .equ PAGE_H,        480
    .equ OBJ_SIZE,      0x100
    .equ PAGE_PTR,      0xF0
    .include "awww_pages.inc"          @ PAGE_FILE：卡上每页文件的固定大小
    .equ AWP_MAGIC,     0x31505741      @ "AWP1"
    .equ AWP_DATA,      4 + 256 * 4     @ 游程从这里开始
    .equ LIVE_HANDLER,  0x5320C844      @ 原厂取景按键处理(ActionModel, 动作号) -> 1 = 已处理
    .equ LVC_SLOT,      0x55063918      @ 控制器仓库 0x55063914 +4 = LiveViewController
    .equ ROOT_OFF,      0x15C           @ LiveViewController 视图数组第 0 项 = 根视图（Canvas）
    .equ RES_GET,       0x53627BDC      @ 返回 Resource 单例；res = [单例 + 4]
    .equ EXISTS,        0x5362E684      @ (res, 路径, 0) -> 1/0；第三个参数为 0 时不打日志
    .equ TRY_LOAD,      0x5362DAA0      @ (res, 路径, 大小) -> 缓冲区 / 0；失败会打断言日志，所以先查 EXISTS
    .equ FREE_BYTES,    0x5362D478      @ (res, 缓冲区)
    .equ ACT_FN,        0x16            @ Fn 按下（ActionModel 动作号）
    .equ ACT_DISP,      0x36            @ DISP 按下
    .equ ACT_LEFT,      0x20            @ ← 按下
    .equ ACT_RIGHT,     0x23            @ → 按下
    .equ ACT_OK,        0x32            @ OK 按下
    .equ ACT_UP,        0x1A            @ ↑ 按下
    .equ ACT_ADJ_L,     0x0B            @ ADJ 左 / 按 / 右
    .equ ACT_ADJ_P,     0x0E
    .equ ACT_ADJ_R,     0x10
    .equ USERDATA_GET,  0x5320B31C      @ 返回用户设置对象（函数内静态单例 0x55063F30）；主记录 = [对象 + 4]
    .equ TONE_STORE0,   0x5327B394      @ (对象, 色调)：写组 No0 的色调再"全部生效"；No1/No2 依次 +0x20
    .equ RESET_SHOOT,   0x5326CC40      @ 恢复设置里"拍摄设置"那一部分（8 份记录逐字段恢复默认）
    .equ FILM_OFF,      5               @ 影子色调（和 src/film_tone.s 一致）：主记录 +5/+6/+7 = 三组的胶片号
    .equ FILM_MAGIC_OFF,0xD
    .equ FILM_SUM_OFF,  0xE
    .equ FILM_MAGIC,    0xA7
    .equ FILM_SALT,     0x3C
    .equ TONE_STD,      11
    .equ TONE_POSITIVE, 17
    .equ TONE_NEGATIVE, 22
    .equ TONE_HICON,    16
    .equ NEEDS_DISPLAY, 0x533AD308      @ 视图没脏时标脏（置 +0xA0 并通知父视图）
    .equ FILMS,         35              @ 1–35 卷（31 = 高反差黑白；32–35 = 2026-11-25 补的四卷）
    .equ PATH_DIGIT,    9               @ "C:\AWWW\R" 之后两位胶片号
    .equ ST_POS,        12
    .equ ST_OPEN,       0
    .equ ST_VIEW,       4
    .equ ST_PAGE,       8
    .equ ST_SELECTING,  16              @ 1 = 正在选胶片：写色调钩子不清胶片号
    .equ TONE_KICK,     12              @ 选胶片时先过一下的色调（鲜艳），让"色调变了"一定发生，取景和图标都会重算
    .equ HINT_PAGE,     1               @ "页面指针"的特殊值：提示页（固件里，游程编码，画时直接解到画布，不分配、不释放）
    .equ FAV_PAGE,      2               @ "页面指针"的特殊值：收藏还空着（固件里的叠加图）；<= FAV_PAGE 的都不释放
    .equ ST_TAB,        20              @ 0 = 胶片页，1 = 收藏页（只在内存里，开关机回到胶片页）
    .equ FAV_MAGIC_OFF, 0x37
    .equ FAV_SUM_OFF,   0x3D
    .equ FAV_MAGIC,     0x5F
    .equ FAV_SALT,      0x6B
    .include "awww_overlay.inc"

blob_start:

@ ---------------------------------------------------------------------------
@ awww_on_action(r0 = ActionModel, r1 = 动作号) -> r0（1 = 已处理）
@ 没打开：只认 Fn 按下。读当前胶片页 C:\AWWW\RnnA.AWP；卡上没有（或没插卡）就打开提示页，
@ 提示"把 AWWW 文件夹拷回 SD 卡根目录"。胶片的调色数据在固件里，和卡无关。
@ 打开时先跳到当前选中的那一卷（没有选中就停在上次看的位置）。
@ 打开后：← / → 按显示顺序换胶片（循环；提示页上不动）；OK 选中这一卷并关闭；DISP 关闭；其余按键全部吞掉。
awww_on_action:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r6, =BASE + (awww_state - blob_start)
    ldr     r0, [r6, #ST_OPEN]
    cmp     r0, #0
    bne     20f
    cmp     r5, #ACT_FN
    bne     90f
    bl      cur_film                    @ 当前选中的胶片号 / 0
    cmp     r0, #0
    beq     5f
    ldr     r1, =BASE + (film_order - blob_start)              @ 胶片号 → 显示位置
    mov     r2, #0
3:  ldrb    r3, [r1, r2]
    cmp     r3, r0
    streq   r2, [r6, #ST_POS]
    beq     5f
    add     r2, r2, #1
    cmp     r2, #FILMS
    blo     3b
5:  ldr     r0, [r6, #ST_TAB]           @ 收藏页：当前这卷没星就往后找第一卷有星的；一卷都没有 → 收藏空页
    cmp     r0, #0
    beq     6f
    ldr     r0, [r6, #ST_POS]
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    bne     6f
    ldr     r0, [r6, #ST_POS]
    mov     r1, #1
    bl      fav_next
    cmp     r0, #0
    movlt   r8, #FAV_PAGE
    blt     7f
    str     r0, [r6, #ST_POS]
6:  ldr     r0, [r6, #ST_POS]
    bl      load_film                   @ r0 = 页面 / 0
    subs    r8, r0, #0
    moveq   r8, #HINT_PAGE              @ 卡上没有 AWWW 文件或读失败：显示提示页
7:  ldr     r0, =LVC_SLOT
    ldr     r0, [r0]
    cmp     r0, #0
    beq     80f
    ldr     r0, [r0, #ROOT_OFF]         @ 根视图
    cmp     r0, #0
    beq     80f
    ldr     r1, [r6, #ST_VIEW]
    cmp     r1, #0
    beq     10f
    ldr     r2, [r1, #4]                @ 视图还挂在这个根视图上？
    cmp     r2, r0
    bne     10f
    str     r8, [r1, #PAGE_PTR]
    mov     r0, r1
    b       15f
10: mov     r1, r8
    bl      awww_attach
    cmp     r0, #0
    beq     80f
    str     r0, [r6, #ST_VIEW]
15: str     r8, [r6, #ST_PAGE]
    mov     r1, #1
    ldr     r3, =SET_VISIBLE
    blx     r3
    mov     r0, #1
    str     r0, [r6, #ST_OPEN]
    pop     {r4, r5, r6, r7, r8, pc}

20: cmp     r5, #ACT_DISP               @ 打开中
    beq     40f
    ldr     r0, [r6, #ST_PAGE]
    cmp     r0, #HINT_PAGE              @ 提示页上 ← / → / OK / ↑ / ADJ 不动
    beq     30f
    cmp     r5, #ACT_ADJ_L              @ ADJ：收藏页 ↔ 胶片页
    cmpne   r5, #ACT_ADJ_P
    cmpne   r5, #ACT_ADJ_R
    beq     60f
    cmp     r0, #FAV_PAGE               @ 收藏空页上只认 ADJ 和 DISP
    beq     30f
    cmp     r5, #ACT_UP                 @ ↑：这一卷加星 / 去星
    beq     70f
    cmp     r5, #ACT_OK                 @ OK：选中这一卷，然后关闭
    bne     25f
    ldr     r0, [r6, #ST_POS]
    ldr     r1, =BASE + (film_order - blob_start)
    ldrb    r0, [r1, r0]
    bl      select_film
    b       40f
25:
    cmp     r5, #ACT_RIGHT
    moveq   r7, #1
    beq     50f
    cmp     r5, #ACT_LEFT
    moveq   r7, #FILMS - 1              @ 往回一格 = 往前 FILMS-1 格
    beq     50f
30: mov     r0, #1                      @ 其他键吞掉
    pop     {r4, r5, r6, r7, r8, pc}

40: ldr     r4, [r6, #ST_VIEW]          @ DISP：关闭
    mov     r0, r4
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
    mov     r0, #0
    str     r0, [r4, #PAGE_PTR]         @ 先摘掉页面，再释放
    ldr     r1, [r6, #ST_PAGE]
    cmp     r1, #FAV_PAGE               @ 提示页 / 收藏空页不是从卡上读的，不释放
    bls     45f
    bl      res_get
    ldr     r1, [r6, #ST_PAGE]
    ldr     r3, =FREE_BYTES
    blx     r3
45: mov     r0, #0
    str     r0, [r6, #ST_PAGE]
    str     r0, [r6, #ST_OPEN]
    b       30b

50: ldr     r0, [r6, #ST_TAB]
    cmp     r0, #0
    bne     55f
    ldr     r0, [r6, #ST_POS]           @ 胶片页 ← / →：新位置 = (位置 + r7) mod FILMS
    add     r0, r0, r7
    cmp     r0, #FILMS
    subhs   r0, r0, #FILMS
    bl      goto_pos                    @ 读不到就停在当前页
    b       30b
55: ldr     r0, [r6, #ST_POS]           @ 收藏页 ← / →：往这个方向找下一卷有星的
    mov     r1, r7
    bl      fav_next
    cmp     r0, #0
    blt     66f                         @ 一卷都没有了（刚去掉最后一颗星）→ 收藏空页
    ldr     r1, [r6, #ST_POS]
    cmp     r0, r1
    beq     30b
    bl      goto_pos
    b       30b

60: ldr     r0, [r6, #ST_TAB]           @ ADJ：换标签
    eor     r0, r0, #1
    str     r0, [r6, #ST_TAB]
    cmp     r0, #0
    bne     62f
    ldr     r0, [r6, #ST_PAGE]          @ → 胶片页：在收藏空页上就读回停留的那一卷，否则原页重画（标签变了）
    cmp     r0, #FAV_PAGE
    bne     61f
    ldr     r0, [r6, #ST_POS]
    bl      goto_pos
    cmp     r0, #0
    bne     30b
    mov     r0, #HINT_PAGE              @ 卡被拔了：提示页
    bl      set_page
    b       30b
61: bl      redraw
    b       30b
62: ldr     r0, [r6, #ST_POS]           @ → 收藏页：这一卷有星就留在这里，否则往后找；一卷都没有 → 收藏空页
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    bne     61b
    ldr     r0, [r6, #ST_POS]
    mov     r1, #1
    bl      fav_next
    cmp     r0, #0
    blt     66f
    bl      goto_pos
    cmp     r0, #0
    bne     30b
66: mov     r0, #FAV_PAGE
    bl      set_page
    b       30b

70: ldr     r0, [r6, #ST_POS]           @ ↑：加星 / 去星，只重画（收藏页上去了星也留在这一页，再按 ↑ 可以加回来）
    bl      film_at
    bl      fav_toggle
    bl      redraw
    b       30b

80: cmp     r8, #FAV_PAGE               @ 没找到根视图：卡上读来的页面要释放，然后交还原厂
    bls     90f
    bl      res_get
    mov     r1, r8
    ldr     r3, =FREE_BYTES
    blx     r3
90: mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, lr}
    ldr     pc, =LIVE_HANDLER           @ 尾调用原厂取景按键处理

@ load_film(r0 = 显示位置 0..FILMS-1) -> r0 = 页面缓冲 / 0
@ 位置查显示顺序表得到胶片号 nn，读 C:\AWWW\RnnA.AWP（定长 PAGE_FILE）；先 Exists（不打日志），再 TryLoadBytes。
load_film:
    push    {r4, r5, r6, lr}
    ldr     r1, =BASE + (film_order - blob_start)
    ldrb    r0, [r1, r0]                @ 胶片号 1..31
    mov     r2, #'0'
10: cmp     r0, #10                     @ 拆成两位十进制
    subhs   r0, r0, #10
    addhs   r2, r2, #1
    bhs     10b
    add     r0, r0, #'0'
    ldr     r4, =BASE + (page_path - blob_start)
    strb    r2, [r4, #PATH_DIGIT]
    strb    r0, [r4, #PATH_DIGIT + 1]
    bl      res_get
    subs    r5, r0, #0
    beq     8f
    mov     r1, r4
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    beq     8f
    mov     r0, r5
    mov     r1, r4
    ldr     r2, =PAGE_FILE
    ldr     r3, =TRY_LOAD
    blx     r3
    pop     {r4, r5, r6, pc}
8:  mov     r0, #0
    pop     {r4, r5, r6, pc}

@ user_rec() -> r0 = 用户设置主记录 / 0；r1 = 用户设置对象
user_rec:
    push    {r4, lr}
    ldr     r3, =USERDATA_GET
    blx     r3
    mov     r1, r0
    cmp     r0, #0
    ldrne   r0, [r0, #4]
    pop     {r4, pc}

@ cur_film() -> r0 = 当前组选中的胶片号 1..35 / 0。
@ 胶片（3..30、32..35）：当前组色调 = 标准且影子胶片号有效；理光正片 / 负片 / 高反差黑白：当前组色调就是原厂的那个模式。
cur_film:
    push    {r4, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    ldrb    r0, [r4, #0x44]             @ 录像：不管
    cmp     r0, #0
    bne     8f
    ldrb    r1, [r4, #0x1C0]            @ 当前组
    cmp     r1, #2
    bhi     8f
    add     r2, r4, r1, lsl #1
    ldrb    r2, [r2, #0x1C2]            @ 这一组的色调
    mov     r0, #1
    cmp     r2, #TONE_POSITIVE
    popeq   {r4, pc}
    mov     r0, #2
    cmp     r2, #TONE_NEGATIVE
    popeq   {r4, pc}
    mov     r0, #31
    cmp     r2, #TONE_HICON
    popeq   {r4, pc}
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
    cmp     r0, #31                     @ 31 是原厂高反差模式，不会记成影子胶片号
    popne   {r4, pc}
8:  mov     r0, #0
    pop     {r4, pc}

@ film_valid(r4 = 主记录) -> r0 = 1 / 0：标志字节和校验都对。只改 r0、r3。
film_valid:
    ldrb    r0, [r4, #FILM_MAGIC_OFF]
    cmp     r0, #FILM_MAGIC
    movne   r0, #0
    bxne    lr
    ldrb    r0, [r4, #FILM_OFF]
    ldrb    r3, [r4, #FILM_OFF + 1]
    eor     r0, r0, r3
    ldrb    r3, [r4, #FILM_OFF + 2]
    eor     r0, r0, r3
    eor     r0, r0, #FILM_SALT
    ldrb    r3, [r4, #FILM_SUM_OFF]
    cmp     r0, r3
    moveq   r0, #1
    movne   r0, #0
    bx      lr

@ select_film(r0 = 胶片号 1..35)：选中。
@ 理光正片 / 负片 / 高反差黑白 → 当前组色调写成原厂的正片 17 / 负片 22 / 高反差 16；
@ 拟合的胶片（3..30、32..35）→ 当前组色调写成标准 11，再把胶片号记进主记录 +5+组（影子色调）。
@ 写色调用原厂的写函数（会"全部生效"把色调推给相机；它在改过的固件里同时清掉这一组的胶片号，见 tone_store_hook）。
@ 拟合的胶片：先写 TONE_KICK（清掉旧胶片号），记上新胶片号，再在"正在选胶片"标志下写回标准。这样即使原来就是标准，
@ 相机也一定看到一次色调变化（取景参数、取景图标都会重算），而重算时新胶片号已经在了。
select_film:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r5, r0
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    mov     r6, r1                      @ 用户设置对象
    ldrb    r0, [r4, #0x44]
    cmp     r0, #0
    bne     9f
    ldrb    r8, [r4, #0x1C0]            @ r8 = 当前组
    cmp     r8, #2
    bhi     9f
    ldr     r7, =TONE_STORE0
    add     r7, r7, r8, lsl #5          @ r7 = 组 k 的写函数 = TONE_STORE0 + 0x20·k
    mov     r1, #TONE_STD
    cmp     r5, #1
    moveq   r1, #TONE_POSITIVE
    cmp     r5, #2
    moveq   r1, #TONE_NEGATIVE
    cmp     r5, #31
    moveq   r1, #TONE_HICON
    cmp     r1, #TONE_STD
    beq     5f
    mov     r0, r6                      @ 原厂三种模式：直接写
    blx     r7
    b       9f
5:  mov     r0, r6
    mov     r1, #TONE_KICK
    blx     r7
    bl      film_init
    add     r0, r4, r8
    strb    r5, [r0, #FILM_OFF]
    bl      film_seal
    ldr     r1, =BASE + (awww_state - blob_start)
    mov     r0, #1
    str     r0, [r1, #ST_SELECTING]
    mov     r0, r6
    mov     r1, #TONE_STD
    blx     r7
    ldr     r1, =BASE + (awww_state - blob_start)
    mov     r0, #0
    str     r0, [r1, #ST_SELECTING]
9:  pop     {r4, r5, r6, r7, r8, pc}

@ film_init(r4 = 主记录)：标志字节或校验不对（出厂时空位里是栈上的残留）就把三组胶片号清零再封好。只改 r0、r3。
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

@ ---------------------------------------------------------------------------
@ 原厂改色调时清掉这一组的胶片号（三处：0x5327B3A4 / B3C4 / B3E4 的 strb r1,[r3,#0x1c2/4/6] → bl tone_store_hookN）。
@ 进 r3 = 主记录、r1 = 新色调；原样写色调，再把这一组的胶片号清零、重写校验。除了这一组的记录字节，寄存器全部保持。
@ 调用点所在函数已经把 lr 压栈（push {fp, ip, lr, pc}），bl 改 lr 没关系。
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
1:  ldr     r0, =BASE + (awww_state - blob_start)
    ldr     r0, [r0, #ST_SELECTING]     @ AWWW 自己在选胶片：不清
    cmp     r0, #0
    popne   {r0, r2, r3, r4, pc}
    mov     r4, r3
    bl      film_init
    add     r3, r4, r2
    mov     r0, #0
    strb    r0, [r3, #FILM_OFF]
    bl      film_seal
    pop     {r0, r2, r3, r4, pc}

@ 恢复设置（拍摄设置部分）：0x5327A0FC 的 bl RESET_SHOOT → bl reset_hook。先跑原厂，再把 8 份记录的胶片号作废。
@ 进 r0 = 用户设置对象。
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
    add     r5, r5, #4
    cmp     r5, #0x24
    blo     1b
    pop     {r4, r5, r6, pc}

@ ---------------------------------------------------------------------------
@ 换页和收藏
@ film_at(r0 = 显示位置) -> r0 = 胶片号。只改 r0、r1。
film_at:
    ldr     r1, =BASE + (film_order - blob_start)
    ldrb    r0, [r1, r0]
    bx      lr

@ set_page(r0 = 新页面 / HINT_PAGE / FAV_PAGE)：换上、标脏重画，最后释放旧页（特殊值不释放；新旧相同不释放）。
set_page:
    push    {r4, r5, r6, lr}
    ldr     r6, =BASE + (awww_state - blob_start)
    ldr     r4, [r6, #ST_VIEW]
    ldr     r5, [r6, #ST_PAGE]
    str     r0, [r4, #PAGE_PTR]
    str     r0, [r6, #ST_PAGE]
    cmp     r0, r5
    moveq   r5, #0
    mov     r0, r4
    ldr     r3, =NEEDS_DISPLAY          @ 让原厂重画这个视图
    blx     r3
    cmp     r5, #FAV_PAGE
    bls     9f
    bl      res_get
    mov     r1, r5
    ldr     r3, =FREE_BYTES
    blx     r3
9:  pop     {r4, r5, r6, pc}

@ redraw()：只标脏重画（标签、星变了）
redraw:
    push    {r4, lr}
    ldr     r0, =BASE + (awww_state - blob_start)
    ldr     r0, [r0, #ST_VIEW]
    ldr     r3, =NEEDS_DISPLAY
    blx     r3
    pop     {r4, pc}

@ goto_pos(r0 = 显示位置) -> r0 = 1 换好了 / 0 读不到（停在原页）
goto_pos:
    push    {r4, lr}
    mov     r4, r0
    bl      load_film
    cmp     r0, #0
    popeq   {r4, pc}
    bl      set_page
    ldr     r0, =BASE + (awww_state - blob_start)
    str     r4, [r0, #ST_POS]
    mov     r0, #1
    pop     {r4, pc}

@ fav_valid(r4 = 主记录) -> r0 = 1 / 0：标志和校验都对。只改 r0、r1、r2。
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

@ fav_sum(r4 = 主记录) -> r0 = 五个字节异或 ^ FAV_SALT。只改 r0、r1、r2。
fav_sum:
    mov     r0, #FAV_SALT
    ldr     r1, =BASE + (fav_offs - blob_start)
    mov     r2, #5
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

@ fav_toggle(r0 = 胶片号)：加星 / 去星。空位里是出厂残留（标志或校验不对）就先清零。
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
    mov     r2, #5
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

@ res_get() -> r0 = Resource 对象（[单例 + 4]），可能为 0
res_get:
    push    {r4, lr}
    ldr     r3, =RES_GET
    blx     r3
    cmp     r0, #0
    ldrne   r0, [r0, #4]
    pop     {r4, pc}

    .ltorg
    .align 2
awww_state:
    .word   0, 0, 0, 0, 0, 0            @ 打开标志、视图、页面、当前显示位置、正在选胶片、标签（0 胶片 / 1 收藏）
film_order:                             @ 35 卷的显示顺序（胶片号）：理光 → 正片 → 负片，和 tools/film_order.py 一致
    .byte   1, 2, 31, 29, 30, 13, 12, 20, 28, 16, 19, 15, 5, 21, 6, 8
    .byte   11, 3, 35, 9, 4, 22, 23, 27, 17, 7, 26, 14, 10, 24, 25, 18
    .byte   32, 33, 34
fav_offs:                               @ 收藏的 5 个字节在主记录里的位置（对齐空位）
    .byte   0x1D, 0x1E, 0x1F, 0x35, 0x36
    .align 2
page_path:
    .asciz  "C:\\AWWW\\R01A.AWP"
    .align 2

@ ---------------------------------------------------------------------------
@ awww_attach(r0 = 根视图, r1 = 页面像素) -> r0 = AWWW 视图（隐藏状态）
@ 第一次打开 AWWW 时调用一次。
awww_attach:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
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
    adr     r0, awww_vtable
    str     r0, [r6]                    @ 换成我们的虚表
    str     r5, [r6, #PAGE_PTR]
    mov     r0, r4                      @ 根视图->AddChild(视图)：加在子视图表末尾 = 最上层
    mov     r1, r6
    ldr     r3, [r4]
    ldr     r3, [r3, #0x30]
    blx     r3
    mov     r0, r6                      @ 默认隐藏
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
9:  mov     r0, r6
    pop     {r4, r5, r6, pc}

@ ---------------------------------------------------------------------------
@ awww_draw(r0 = 视图, r1 = 画布)：虚表 +0x4C。
@ 可见、而且画布至少 720x480、32 位时，把页面的游程直接解到画布上（不另外解出整页）；最后照常调基类 View::Draw。
@ 卡上的文件可能坏：开头不是 "AWP1" 就不画；每一对都查"没读出文件尾、个数 1..这一行剩下的像素"，
@ 不满足就停，所以只会少画，不会写出画布。
awww_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    ldrb    r0, [r4, #0x9E]             @ 可见？
    cmp     r0, #0
    beq     8f
    ldr     r6, [r4, #PAGE_PTR]         @ 有页面？
    cmp     r6, #0
    beq     8f
    ldrb    r0, [r5, #2]                @ 32 位画布？
    cmp     r0, #5
    bne     8f
    ldrh    r0, [r5, #0x1C]             @ 有效宽高够大？
    ldr     r2, =PAGE_W
    cmp     r0, r2
    blo     8f
    ldrh    r0, [r5, #0x1E]
    cmp     r0, #PAGE_H
    blo     8f
    ldr     r7, [r5, #8]                @ 画布像素
    cmp     r7, #0
    beq     8f
    ldrh    r8, [r5, #0x18]             @ 一行的像素数（缓冲宽）
    lsl     r8, r8, #2
    cmp     r6, #FAV_PAGE
    beq     30f
    cmp     r6, #HINT_PAGE
    beq     10f
    ldr     r0, [r6]                    @ 卡上的页：查文件头
    ldr     r1, =AWP_MAGIC
    cmp     r0, r1
    bne     8f
    add     r0, r6, #4                  @ r0 = 调色板
    add     r1, r0, #AWP_DATA - 4       @ r1 = 游程
    ldr     ip, =PAGE_FILE
    add     ip, r6, ip                  @ ip = 文件尾
    b       20f
10: ldr     r0, =BASE + (hint_data - blob_start)      @ 提示页：调色板 16 项
    add     r1, r0, #64
    ldr     ip, =BASE + (hint_end - blob_start)
20: mov     r9, #PAGE_H
21: mov     r2, r7                      @ 这一行的起点
    ldr     r3, =PAGE_W                 @ 这一行还剩几个像素
22: add     r6, r1, #2                  @ 还有一对可读？
    cmp     r6, ip
    bhi     8f
    ldrb    r6, [r1], #1                @ 个数
    ldrb    r10, [r1], #1               @ 调色板下标
    cmp     r6, #0
    beq     8f
    cmp     r6, r3
    bhi     8f
    ldr     r10, [r0, r10, lsl #2]
    sub     r3, r3, r6
23: str     r10, [r2], #4
    subs    r6, r6, #1
    bne     23b
    cmp     r3, #0
    bne     22b
    add     r7, r7, r8
    subs    r9, r9, #1
    bne     21b
    ldr     r6, [r4, #PAGE_PTR]         @ 卡上的页整页画完：盖上顶栏、底栏、星（收藏页再盖页码）
    cmp     r6, #HINT_PAGE
    beq     8f
    ldr     r0, [r5, #8]
    mov     r1, r8
    bl      ov_page
    b       8f
30: ldr     r0, [r5, #8]                @ 收藏空页：顶栏 + 中间提示 + 底栏
    mov     r1, r8
    bl      ov_empty
8:  mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, r9, r10, lr}
    ldr     pc, =VIEW_DRAW              @ 尾调用基类

    .ltorg

@ ---------------------------------------------------------------------------
@ 叠加图（src/awww_overlay.bin，格式见 tools/make_overlays.py）
@ ov_blit(r0 = 第几块, r1 = 画布像素, r2 = 一行字节数)：整块不透明地画到它自己的位置。
@ 每对都查"个数 1..这一行剩下的像素"，不满足就停。
ov_blit:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    cmp     r0, #OV_COUNT
    bhs     9f
    ldr     r4, =BASE + (ov_data - blob_start)
    add     r3, r4, #1024
    ldr     r3, [r3, r0, lsl #2]
    add     r3, r4, r3
    ldrh    r5, [r3]                    @ x
    ldrh    r6, [r3, #2]                @ y
    ldrh    r7, [r3, #4]                @ 宽
    ldrh    r8, [r3, #6]                @ 高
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

@ ov_two(r0 = 0..99, r1 = 十位那组的第一块，r4 = 画布，r5 = 行字节数)：十位、个位两块（个位那组紧跟在后面 10 块）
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

@ ov_page(r0 = 画布像素, r1 = 行字节数)：卡上胶片页画完之后盖的
ov_page:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r6, =BASE + (awww_state - blob_start)
    ldr     r0, [r6, #ST_TAB]
    cmp     r0, #0
    moveq   r0, #OV_TAB_FILM
    movne   r0, #OV_TAB_FAV
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    mov     r0, #OV_BOTTOM
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    ldr     r0, [r6, #ST_POS]
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    moveq   r0, #OV_STAR_OFF
    movne   r0, #OV_STAR_ON
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    ldr     r0, [r6, #ST_TAB]
    cmp     r0, #0
    beq     9f
    ldr     r0, [r6, #ST_POS]           @ 收藏页：页码 = 第几卷 / 收藏几卷
    bl      fav_count
    mov     r7, r0
    mov     r0, r1
    mov     r1, #OV_DIG
    bl      ov_two
    mov     r0, r7
    mov     r1, #OV_DIG + 20
    bl      ov_two
9:  pop     {r4, r5, r6, r7, r8, pc}

@ ov_empty(r0 = 画布像素, r1 = 行字节数)：收藏空页
ov_empty:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, #OV_TAB_FAV
    mov     r0, r6
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    mov     r0, #OV_FAV_EMPTY
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    mov     r0, #OV_BOT_EMPTY
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    pop     {r4, r5, r6, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 虚表：GroupView（0x53C0A160）的 22 项拷贝，前面带 offset-to-top 和 typeinfo，+0x4C 换成 awww_draw。
    .align 2
    .word   0
    .word   0x53C0A1B8                  @ GroupView 的 typeinfo（dynamic_cast 时按 GroupView 处理）
awww_vtable:
    .word   0x53393C30, 0x53393C58, 0x533AC888, 0x533AD634
    .word   0x533AB3C4, 0x53390C2C, 0x533AB548, 0x533AD318
    .word   0x533AB3CC, 0x533AB4D4, 0x533AB5D8, 0x533AC120
    .word   0x533ABA64, 0x53393BE8, 0x533AB46C, 0x533ACE44
    .word   0x533AB484, 0x53393C88, 0x533AB48C
    .word   BASE + (awww_draw - blob_start)        @ +0x4C Draw
    .word   0x533AB4CC, 0x533AB7D4

@ ---------------------------------------------------------------------------
@ 提示页数据（tools/make_hint.py 生成）
    .align 2
hint_data:
    .incbin "awww_hint.bin"
hint_end:
    .align 2
ov_data:
    .incbin "awww_overlay.bin"

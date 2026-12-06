@ V28（机主 2026-12-05：后加的关机图机内预览看得到、真关机不显示——原厂关机解码器不认 4:4:4（只认 4:2:0 / 4:2:2），机主电脑转成 4:2:2 后真机正常）：v18_menu.s 复制来（那份不动），只改 sd_import：
@   gb_extract 抠出的 720x480 是 baseline 4:4:4 → gb422_run（src/gb422.c）转成 4:2:2（质量 92，和机主真机验证过的文件同结构）再写机内、做缩略图；
@   别的采样、转失败、内存不够 → 和 V27 一样原样写。以下是 V18 的说明。
@ V18：src/v13_menu.s 复制来（V13–V17 那份不动）：关开关时卷拍了一半 → 作废确认（void_ask），关菜单时放掉删除队列。
@ V12 定稿（reports/v11-plan.md 22.11 / 22.11.1）：六个标签（AWWW相机 · 收藏 · 胶片 · 质感 · 关机画面 · 关于），由 src/v13_film.s 并进来。
@   · 标签号（V_TAB）沿用：收藏 0 / 胶片 1 / 质感 2 / 关于 3，新加 AWWW相机 4（TAB_CAM）、关机画面 5（TAB_SD）；
@     ADJ 按显示顺序走（tab_order / tab_rank）。打开默认胶片页（attach 里 V_TAB = TAB_FILM，不变）。
@   · AWWW相机：四项 相机开关 / 当前胶卷 / 怎么拍 / 拍摄规则（卡上页 C0<项+1><A..D>）。开关从质感页挪过来（质感回到五行）；
@     关开关时卷拍了一半 → 确认页 C01C（V_MSG = 2，msg_key 里 OK = 关）。当前胶卷：C02A 没上卷 / C02B 上着卷 / C02C 拍满 / C02D 开关没开；
@     C02B / C02C 上盖卷盒（KnnA.CAN，menu_blocks），C02B 再盖张数、片条、状态（menu_cam）。C02A / C02C 按 OK → 胶片页（去上卷）。
@   · 关机画面：卡上 AWWW_SHUTDOWN\（原厂列目录只给 8.3 短名：AWWW_S~1，见 22.11.2）里的 JPG，打开菜单时对账、导入机内：
@     I:\AWWW\GB.IDX（src/gbx.c 的 Idx）、GBss.JPG（关机图，gb_extract 抠出的 720x480）、GBss.THM（缩略图，AWC1 300x200，jd_thumb）。
@     卡上没有这个文件夹 → 机内的不动。选择画面 ←→ 选、OK 配置：把 GBss.JPG 拷成 I:\AWWW\GOODBYE.JPG（原厂 = 写 "NONE"），
@     关机那条路（gb_draw，已验证）不改。页：G01A 选择（底栏有 OK）/ G01B 看的就是已配置那张 / G01C 机内没有图 / G02A 怎么导入 / G03A 注意事项。
@   · 读卷盒、缩略图：先放掉旧页，再 TryLoad → 拷进 operator new 的缓冲 → 放掉，然后才读页面：原厂小内存池里同时只有一页（池子多大不知道）。

    .equ TAB_CAM,       4
    .equ TAB_SD,        5
    .equ TABS,          6
    .equ CAM_ITEMS,     4
    .equ SD_ITEMS,      3
    .equ V_CITEM,       0x11C           @ AWWW相机页当前项 0..3
    .equ V_CAN,         0x120           @ 卷盒缓冲（operator new，CAN_FILE 字节；关菜单时放）
    .equ V_CANF,        0x124           @ 缓冲里是哪一卷（0 = 没有）
    .equ V_SITEM,       0x128           @ 关机画面页当前项 0..2
    .equ V_SIDX,        0x12C           @ 选择画面正在看第几项（0 = 原厂，1..张数）
    .equ V_GBX,         0x130           @ 机内已导入表（operator new，GBX_BYTES；关菜单时放）
    .equ V_THM,         0x134           @ 缩略图缓冲（operator new，THM_FILE；关菜单时放）
    .equ V_THMS,        0x138           @ 缓冲里是哪个槽（0 = 没有）
    .equ V_SYNC,        0x13C           @ 最近一次对账结果（诊断：gbx_merge 返回值 | 状态 << 16）
    .equ V_FPOS,        0x140           @ V13：胶片页的位置 + 1（离开胶片页时记、回来时恢复；收藏页和胶片页共用 V_POS，22.12 第 1 条）
    .equ V_DLG,         0x144           @ V13：装卷确认页 = 胶片号 | 选择 << 8（0 装 / 1 不装）
    .equ MSG_LOAD,      3               @ V13：V_MSG = 3 装卷确认页（D0<1 胶片 / 2 收藏><A 装 / B 不装>）
    .equ GBX_BYTES,     1212            @ sizeof(Idx)（tools/gbx_ref.py 核对）
    .equ GBX_N,         4
    .equ GBX_CONF,      8
    .equ GBX_E,         12
    .equ GBX_ENT,       60              @ sizeof(Ent)：名字 52 + 大小 4 + 槽、ok、2 空
    .equ GE_SIZE,       52
    .equ GE_SLOT,       56
    .equ GE_OK,         57
    .equ GBX_MAX,       20
    .equ THM_W,         300
    .equ THM_H,         200
    .equ THM_X,         312             @ 缩略图在页面上的位置（tools/design_cam13.py 选择画面的框里）
    .equ THM_Y,         140
    .equ THM_FILE,      4 + 8 + THM_W * THM_H * 3 + 8
    .equ DE_ATTR,       0x0D            @ 原厂列目录一项：+0 名字 13 字节、+0x0D 属性、+0x10 大小（22.11.2 实测）
    .equ DE_SIZE,       0x10
    .equ DE_BYTES,      0x80
    .equ FS_OPEN,       0x74            @ 资源对象的文件系统对象（[res + 0x38]）虚表里
    .equ FS_READ,       0x78
    .equ FS_CLOSE,      0x7C
    .equ MN_ART_SIZE,   menu_art_end - menu_art

@ ---------------------------------------------------------------------------
@ 标签

@ tab_step(r0 = 视图, r1 = +1 / -1)：按显示顺序换到下一个 / 上一个标签（只改 V_TAB）。
tab_step:
    ldr     r2, [r0, #V_TAB]
    cmp     r2, #TABS
    movhs   r2, #TAB_FILM
    ldr     r3, =BASE + (tab_rank - blob_start)
    ldrb    r2, [r3, r2]
    adds    r2, r2, r1
    movmi   r2, #TABS - 1
    cmp     r2, #TABS
    movhs   r2, #0
    ldr     r3, =BASE + (tab_order - blob_start)
    ldrb    r1, [r3, r2]
                                        @ 落到 tab_set
@ tab_set(r0 = 视图, r1 = 新标签)：V13：离开胶片页记下位置（V_FPOS = V_POS + 1），进胶片页恢复（收藏页会把 V_POS 改成有星那卷）。
tab_set:
    ldr     r2, [r0, #V_TAB]
    cmp     r2, #TAB_FILM
    ldreq   r3, [r0, #V_POS]
    addeq   r3, r3, #1
    streq   r3, [r0, #V_FPOS]
    str     r1, [r0, #V_TAB]
    cmp     r1, #TAB_FILM
    bxne    lr
    ldr     r3, [r0, #V_FPOS]
    subs    r3, r3, #1
    bxlt    lr
    cmp     r3, #FILMS
    strlo   r3, [r0, #V_POS]
    bx      lr

    .ltorg

@ ---------------------------------------------------------------------------
@ AWWW相机

@ cam_state(r0 = 1 可以读文件 / 0 画面路径) -> r0 = 0 开关没开 / 1 没上卷 / 2 上着卷没拍满 / 3 拍满，r1 = 胶片号，r2 = 张数，r3 = 待过片
cam_state:
    push    {r4, lr}
    bl      roll_get
    mov     r4, r0
    ubfx    r1, r4, #8, #8
    ubfx    r2, r4, #16, #8
    and     r3, r4, #RF_WAIT
    lsr     r3, r3, #2
    tst     r4, #RF_SW
    moveq   r0, #0
    beq     9f
    push    {r1, r2, r3}
    mov     r0, r4
    bl      rl_live
    pop     {r1, r2, r3}
    cmp     r0, #0
    moveq   r0, #1
    beq     9f
    cmp     r2, #RL_FULL
    movhs   r0, #3
    movlo   r0, #2
9:  pop     {r4, pc}

    .ltorg

@ cam_name(r0 = 视图) -> r0 = 页名。当前胶卷上着卷 → 先把卷盒读进 V_CAN（can_ensure）。
cam_name:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     r5, [r4, #V_CITEM]
    cmp     r5, #CAM_ITEMS
    movhs   r5, #0
    strhs   r5, [r4, #V_CITEM]
    mov     r0, #1
    bl      cam_state
    mov     r6, r0
    cmp     r5, #1
    beq     2f
    cmp     r6, #0
    movne   r6, #1                      @ 别的项：开关 关 A / 开 B
    b       5f
2:  cmp     r6, #2
    blo     3f
    mov     r0, r4
    bl      can_ensure                  @ r1 = 胶片号（cam_state 给的）
3:  cmp     r6, #0                      @ 当前胶卷：0 → D，1 → A，2 → B，3 → C
    moveq   r6, #3
    subne   r6, r6, #1
5:  add     r0, r6, #'A'
    lsl     r0, r0, #24
    add     r1, r5, #'1'
    orr     r0, r0, r1, lsl #16
    ldr     r1, =('C' | ('0' << 8))
    orr     r0, r0, r1
    pop     {r4, r5, r6, pc}

@ cam_key(r0 = 视图, r1 = 动作)：AWWW相机页的按键（ADJ、DISP、提示页 on_key 已处理）。
cam_key:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r6, [r4, #V_CITEM]
    cmp     r5, #ACT_UP
    bne     1f
    subs    r6, r6, #1
    movlt   r6, #CAM_ITEMS - 1
    b       7f
1:  cmp     r5, #ACT_DOWN
    bne     2f
    add     r6, r6, #1
    cmp     r6, #CAM_ITEMS
    movhs   r6, #0
    b       7f
2:  cmp     r6, #0
    bne     4f
    cmp     r5, #ACT_RIGHT              @ 相机开关：←→ 开 / 关；关的时候卷拍了一半 → 确认页
    cmpne   r5, #ACT_LEFT
    bne     9f
    mov     r0, #1
    bl      roll_get
    tst     r0, #RF_SW
    bne     3f
    bl      roll_on
    b       8f
3:  bl      rl_mid
    cmp     r0, #0
    bne     31f
    bl      roll_off
    b       8f
31: mov     r0, r4                      @ V18：没拍满关开关 = 作废（确认页 C01C）
    mov     r1, #0
    bl      void_ask
    b       9f
4:  cmp     r6, #1                      @ 当前胶卷：没上卷 / 拍满 → OK 去胶片页上卷
    cmpeq   r5, #ACT_OK
    bne     9f
    mov     r0, #1
    bl      cam_state
    cmp     r0, #1
    cmpne   r0, #3
    bne     9f
    mov     r0, r4
    mov     r1, #TAB_FILM
    bl      tab_set
    b       8f
7:  str     r6, [r4, #V_CITEM]
8:  mov     r0, r4
    bl      show_tab
9:  pop     {r4, r5, r6, pc}

    .ltorg

@ cam_ov(r0 = 画布, r1 = 行字节数, r2 = 视图)：当前胶卷上着卷 → 卷盒；没拍满再盖张数、片条、状态。
cam_ov:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    lsr     r5, r1, #2
    mov     r6, r2
    ldr     r0, [r6, #V_CITEM]
    cmp     r0, #1
    bne     9f
    mov     r0, #0
    bl      cam_state
    cmp     r0, #2
    blo     9f
    mov     r7, r0                      @ r7 = 状态，r8 = 张数，r9 = 待过片，r10 = 胶片号
    mov     r8, r2
    mov     r9, r3
    mov     r10, r1
    ldr     r0, [r6, #V_CANF]
    cmp     r0, r10
    bne     1f
    ldr     r2, [r6, #V_CAN]
    cmp     r2, #0
    beq     1f
    mov     r0, r4
    mov     r1, r5
    ldr     r3, =CAN_FILE
    bl      menu_blocks
1:  cmp     r7, #2
    bne     9f
    sub     sp, sp, #8
    str     r8, [sp]
    str     r9, [sp, #4]
    mov     r0, r4
    mov     r1, r5
    ldr     r2, =BASE + (menu_art - blob_start)
    ldr     r3, =MN_ART_SIZE
    bl      menu_cam
    add     sp, sp, #8
9:  pop     {r4, r5, r6, r7, r8, r9, r10, pc}

    .ltorg

@ ---------------------------------------------------------------------------- V13 装卷确认（机主 2026-11-30，22.12 第 2、12 条）
@ AWWW相机开着、卷不是拍了一半：胶片页 / 收藏页按 OK → 确认页 D0<1 胶片 / 2 收藏><A 选中「装」/ B 选中「不装」>，
@ 上面盖这一卷的卷盒 + 品牌片名（KnnA.CAN，位置和「当前胶卷」页一样）。←→ 换选择；OK：装 → 上卷（从第 1 张），跳 AWWW相机「当前胶卷」；
@ 不装 → 回原页。DISP、↑↓、ADJ = 不装（回原页，不关菜单）。

@ dlg_open(r0 = 视图, r1 = 胶片号)
dlg_open:
    push    {r4, lr}
    mov     r4, r0
    str     r1, [r4, #V_DLG]
    bl      can_ensure
    mov     r0, r4
    bl      dlg_show
    pop     {r4, pc}

@ dlg_show(r0 = 视图)：按 V_TAB / V_DLG 读确认页换上（读不到 → show_msg 按原页重显，V_MSG 留 0）
dlg_show:
    mov     r2, #0
    str     r2, [r0, #V_MSG]
    ldr     r1, [r0, #V_TAB]
    cmp     r1, #TAB_FAV
    moveq   r1, #'2'
    movne   r1, #'1'
    ldr     r2, [r0, #V_DLG]
    ubfx    r2, r2, #8, #1
    add     r2, r2, #'A'
    ldr     r3, =('D' | ('0' << 8))
    orr     r3, r3, r1, lsl #16
    orr     r1, r3, r2, lsl #24
    mov     r2, #MSG_LOAD
    b       show_msg

@ dlg_key(r0 = 视图, r1 = 动作) -> r0 = 1（确认页上的键全归这里；松开类不管）
dlg_key:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    cmp     r5, #ACT_LEFT
    cmpne   r5, #ACT_RIGHT
    bne     1f
    ldr     r0, [r4, #V_DLG]
    eor     r0, r0, #0x100
    str     r0, [r4, #V_DLG]
    mov     r0, r4
    bl      dlg_show
    b       9f
1:  cmp     r5, #ACT_OK
    cmpne   r5, #ACT_DISP
    cmpne   r5, #ACT_UP
    cmpne   r5, #ACT_DOWN
    cmpne   r5, #ACT_ADJ_L
    cmpne   r5, #ACT_ADJ_P
    cmpne   r5, #ACT_ADJ_R
    bne     9f
    mov     r0, #0
    str     r0, [r4, #V_MSG]
    ldr     r6, [r4, #V_DLG]
    cmp     r5, #ACT_OK
    tsteq   r6, #0x100
    bne     5f
    and     r6, r6, #0xFF               @ 装：选用这一卷 + 上卷，跳 AWWW相机「当前胶卷」
    bl      cur_film
    cmp     r0, r6
    movne   r0, r6
    blne    select_film
    mov     r0, r6
    bl      roll_start
    mov     r0, r4
    mov     r1, #TAB_CAM
    bl      tab_set
    mov     r0, #1
    str     r0, [r4, #V_CITEM]
5:  mov     r0, r4
    bl      show_tab
9:  mov     r0, #1
    pop     {r4, r5, r6, pc}

@ dlg_ov(r0 = 画布, r1 = 行字节数, r2 = 视图)：确认页上盖待装那卷的卷盒 + 片名
dlg_ov:
    ldr     r3, [r2, #V_DLG]
    and     r3, r3, #0xFF
    cmp     r3, #0
    bxeq    lr
    ldr     r12, [r2, #V_CANF]
    cmp     r12, r3
    bxne    lr
    ldr     r2, [r2, #V_CAN]
    cmp     r2, #0
    bxeq    lr
    lsr     r1, r1, #2
    ldr     r3, =CAN_FILE
    b       menu_blocks

    .ltorg

@ can_ensure(r0 = 视图, r1 = 胶片号)：V_CAN 里不是这一卷就读 ?:\AWWW\KnnA.CAN（先机内后卡）拷进去。读之前放掉视图上的旧页。
can_ensure:
    push    {r4, r5, r6, r7, lr}
    sub     sp, sp, #20
    mov     r4, r0
    mov     r5, r1
    sub     r0, r5, #1
    cmp     r0, #FILMS
    bhs     9f
    ldr     r0, [r4, #V_CANF]          @ 已经是这一卷 → 不读
    cmp     r0, r5
    bne     1f
    ldr     r0, [r4, #V_CAN]
    cmp     r0, #0
    bne     9f
1:  mov     r0, #0
    str     r0, [r4, #V_CANF]
    mov     r0, r4
    bl      page_drop
    ldr     r0, [r4, #V_CAN]
    cmp     r0, #0
    bne     2f
    ldr     r0, =CAN_FILE
    ldr     r3, =OP_NEW
    blx     r3
    str     r0, [r4, #V_CAN]
    cmp     r0, #0
    beq     9f
2:  ldr     r0, =0x415C3A49             @ "I:\A"
    str     r0, [sp]
    ldr     r0, =0x5C575757             @ "WWW\"
    str     r0, [sp, #4]
    mov     r0, r5                      @ "Knn" + "A"
    bl      two_dig
    lsl     r0, r0, #8
    orr     r0, r0, #'K'
    orr     r0, r0, #('A' << 24)
    str     r0, [sp, #8]
    ldr     r0, =0x4E41432E             @ ".CAN"
    str     r0, [sp, #12]
    mov     r0, #0
    str     r0, [sp, #16]
    ldr     r0, [r4, #V_CAN]
    mov     r1, sp
    ldr     r2, =CAN_FILE
    mov     r3, #1
    bl      file_into
    cmp     r0, #0
    strne   r5, [r4, #V_CANF]
9:  add     sp, sp, #20
    pop     {r4, r5, r6, r7, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 关机画面

@ sd_count(r0 = 视图) -> r0 = 菜单里显示的张数（没有表 = 0）
sd_count:
    ldr     r0, [r0, #V_GBX]
    cmp     r0, #0
    bxeq    lr
    b       gbx_count

@ sd_conf(r0 = 视图) -> r0 = 已配置的槽（0 原厂），r1 = 它是第几张（0 = 原厂 / 不在表里）
sd_conf:
    push    {r4, lr}
    ldr     r4, [r0, #V_GBX]
    cmp     r4, #0
    moveq   r0, #0
    moveq   r1, #0
    beq     9f
    ldr     r1, [r4, #GBX_CONF]
    cmp     r1, #0
    moveq   r0, #0
    beq     9f
    mov     r0, r4
    bl      gbx_pos_of_slot
    mov     r1, r0
    ldr     r0, [r4, #GBX_CONF]
    cmp     r1, #0
    moveq   r0, #0
9:  pop     {r4, pc}

@ sd_ent(r0 = 视图, r1 = 第几张 1..) -> r0 = 表项地址 / 0
sd_ent:
    push    {r4, lr}
    ldr     r4, [r0, #V_GBX]
    cmp     r4, #0
    cmpne   r1, #0
    moveq   r0, #0
    beq     9f
    mov     r0, r4
    bl      gbx_at
    cmp     r0, #GBX_MAX
    movhs   r0, #0
    bhs     9f
    mov     r1, #GBX_ENT
    mla     r0, r1, r0, r4
    add     r0, r0, #GBX_E
9:  pop     {r4, pc}

    .ltorg

@ sd_name(r0 = 视图) -> r0 = 页名。选择画面看的是某一张 → 先把它的缩略图读进 V_THM（thm_ensure）。
sd_name:
    push    {r4, r5, r6, r7, lr}
    mov     r4, r0
    ldr     r5, [r4, #V_SITEM]
    cmp     r5, #SD_ITEMS
    movhs   r5, #0
    strhs   r5, [r4, #V_SITEM]
    ldr     r0, =('G' | ('0' << 8) | ('2' << 16) | ('A' << 24))
    cmp     r5, #1
    beq     9f
    ldr     r0, =('G' | ('0' << 8) | ('3' << 16) | ('A' << 24))
    cmp     r5, #2
    beq     9f
    mov     r0, r4
    bl      sd_count
    subs    r6, r0, #0
    ldreq   r0, =('G' | ('0' << 8) | ('1' << 16) | ('C' << 24))
    beq     9f
    ldr     r7, [r4, #V_SIDX]
    cmp     r7, r6
    movhi   r7, #0
    str     r7, [r4, #V_SIDX]
    mov     r0, r4
    bl      sd_conf
    mov     r6, r1                      @ r6 = 已配置的是第几张（0 原厂）
    cmp     r7, #0
    beq     5f
    mov     r0, r4
    mov     r1, r7
    bl      sd_ent
    cmp     r0, #0
    beq     5f
    ldrb    r1, [r0, #GE_SLOT]
    mov     r0, r4
    bl      thm_ensure
5:  ldr     r0, =('G' | ('0' << 8) | ('1' << 16) | ('A' << 24))
    cmp     r7, r6
    addeq   r0, r0, #(1 << 24)          @ 看的就是已配置那张 → G01B（底栏没有 OK）
9:  pop     {r4, r5, r6, r7, pc}

@ sd_key(r0 = 视图, r1 = 动作)
sd_key:
    push    {r4, r5, r6, r7, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r6, [r4, #V_SITEM]
    cmp     r5, #ACT_UP
    bne     1f
    subs    r6, r6, #1
    movlt   r6, #SD_ITEMS - 1
    b       7f
1:  cmp     r5, #ACT_DOWN
    bne     2f
    add     r6, r6, #1
    cmp     r6, #SD_ITEMS
    movhs   r6, #0
    b       7f
2:  cmp     r6, #0
    bne     9f
    mov     r0, r4
    bl      sd_count
    subs    r7, r0, #0                  @ r7 = 张数
    beq     9f
    ldr     r6, [r4, #V_SIDX]
    cmp     r5, #ACT_RIGHT
    bne     3f
    add     r6, r6, #1
    cmp     r6, r7
    movhi   r6, #0
    b       6f
3:  cmp     r5, #ACT_LEFT
    bne     4f
    subs    r6, r6, #1
    movlt   r6, r7
    b       6f
4:  cmp     r5, #ACT_OK
    bne     9f
    mov     r0, r4
    bl      sd_conf
    cmp     r1, r6                      @ 已经是配置的那张：不重写
    beq     9f
    mov     r0, r4
    mov     r1, r6
    bl      sd_config
    b       8f
6:  str     r6, [r4, #V_SIDX]
    b       8f
7:  str     r6, [r4, #V_SITEM]
8:  mov     r0, r4
    bl      show_tab
9:  pop     {r4, r5, r6, r7, pc}

    .ltorg

@ sd_ov(r0 = 画布, r1 = 行字节数, r2 = 视图)：左栏第一行小字（第 N 张 / 原厂）；选择画面再盖计数、缩略图、文件名、配置状态。
sd_ov:
    push    {r4, r5, r6, r7, r8, r9, lr}
    sub     sp, sp, #28
    mov     r4, r0
    lsr     r5, r1, #2
    mov     r6, r2
    mov     r0, r6
    bl      sd_conf
    mov     r7, r1                      @ r7 = 已配置的是第几张（0 原厂）
    ldr     r8, [r6, #V_SITEM]
    str     r7, [sp]                    @ menu_sd_left(画布, 行宽, 素材, 大小, conf, sel)
    cmp     r8, #0
    moveq   r0, #1
    movne   r0, #0
    str     r0, [sp, #4]
    mov     r0, r4
    mov     r1, r5
    ldr     r2, =BASE + (menu_art - blob_start)
    ldr     r3, =MN_ART_SIZE
    bl      menu_sd_left
    cmp     r8, #0
    bne     9f
    mov     r0, r6                      @ 选择画面
    bl      sd_count
    add     r8, r0, #1                  @ r8 = 项数（含原厂）
    ldr     r9, [r6, #V_SIDX]
    cmp     r9, r8
    movhs   r9, #0
    mov     r0, #0
    str     r0, [sp, #12]               @ 名字
    str     r0, [sp, #16]               @ 名字长
    str     r0, [sp, #20]               @ 缩略图
    str     r0, [sp, #24]               @ 缩略图大小
    cmp     r9, #0
    beq     5f
    mov     r0, r6
    mov     r1, r9
    bl      sd_ent
    cmp     r0, #0
    beq     5f
    str     r0, [sp, #12]
    mov     r1, #0
1:  ldrb    r2, [r0, r1]
    cmp     r2, #0
    beq     2f
    add     r1, r1, #1
    cmp     r1, #GE_SIZE
    blo     1b
2:  str     r1, [sp, #16]
    ldrb    r1, [r0, #GE_SLOT]
    ldr     r2, [r6, #V_THMS]
    cmp     r1, r2
    bne     5f
    ldr     r2, [r6, #V_THM]
    cmp     r2, #0
    beq     5f
    str     r2, [sp, #20]
    ldr     r2, =THM_FILE
    str     r2, [sp, #24]
5:  str     r9, [sp]                    @ menu_sd(画布, 行宽, 素材, 大小, idx, total, conf, name, nlen, thumb, tsize)
    str     r8, [sp, #4]
    str     r7, [sp, #8]
    mov     r0, r4
    mov     r1, r5
    ldr     r2, =BASE + (menu_art - blob_start)
    ldr     r3, =MN_ART_SIZE
    bl      menu_sd
9:  add     sp, sp, #28
    pop     {r4, r5, r6, r7, r8, r9, pc}

    .ltorg

@ thm_ensure(r0 = 视图, r1 = 槽)：V_THM 里不是这个槽就读 I:\AWWW\GBss.THM 拷进去（读之前放掉旧页）。
thm_ensure:
    push    {r4, r5, r6, lr}
    sub     sp, sp, #24
    mov     r4, r0
    mov     r5, r1
    ldr     r0, [r4, #V_THMS]          @ 已经是这个槽 → 不读
    cmp     r0, r5
    bne     1f
    ldr     r0, [r4, #V_THM]
    cmp     r0, #0
    bne     9f
1:  mov     r0, #0
    str     r0, [r4, #V_THMS]
    mov     r0, r4
    bl      page_drop
    ldr     r0, [r4, #V_THM]
    cmp     r0, #0
    bne     2f
    ldr     r0, =THM_FILE
    ldr     r3, =OP_NEW
    blx     r3
    str     r0, [r4, #V_THM]
    cmp     r0, #0
    beq     9f
2:  mov     r0, sp
    mov     r1, r5
    ldr     r2, =0x4D48542E             @ ".THM"
    bl      gb_slot_path
    ldr     r0, [r4, #V_THM]
    mov     r1, sp
    ldr     r2, =THM_FILE
    mov     r3, #0
    bl      file_into
    cmp     r0, #0
    strne   r5, [r4, #V_THMS]
9:  add     sp, sp, #24
    pop     {r4, r5, r6, pc}

    .ltorg

@ sd_config(r0 = 视图, r1 = 第几项 0 原厂 / 1..)：配置关机画面。成功才改表、写 GB.IDX。
sd_config:
    push    {r4, r5, r6, r7, r8, lr}
    sub     sp, sp, #24
    mov     r4, r0
    mov     r5, r1
    ldr     r8, [r4, #V_GBX]
    cmp     r8, #0
    beq     9f
    bl      res_get
    subs    r6, r0, #0
    beq     9f
    cmp     r5, #0
    bne     2f
    ldr     r0, =0x454E4F4E             @ 原厂：GOODBYE.JPG 写 "NONE"（gb_draw 看大小不对就用原厂图）
    str     r0, [sp]
    mov     r0, r6
    ldr     r1, =BASE + (gb_path - blob_start)
    mov     r2, sp
    mov     r3, #4
    ldr     ip, =WRITE_LOCKED
    blx     ip
    cmp     r0, #0
    beq     9f
    mov     r7, #0
    b       5f
2:  mov     r0, r4
    mov     r1, r5
    bl      sd_ent
    cmp     r0, #0
    beq     9f
    ldrb    r7, [r0, #GE_SLOT]          @ r7 = 槽
    mov     r0, sp
    mov     r1, r7
    ldr     r2, =0x47504A2E             @ ".JPG"
    bl      gb_slot_path
    mov     r0, r4
    bl      page_drop                   @ 读关机图（最多 GB_MAX）之前放掉页面
    mov     r0, r6
    mov     r1, sp
    mov     r2, #0
    ldr     r3, =GB_SIZE
    blx     r3
    mov     r5, r0
    ldr     r1, =GB_MIN
    cmp     r5, r1
    blo     9f
    ldr     r1, =GB_MAX
    cmp     r5, r1
    bhi     9f
    mov     r0, r6
    mov     r1, sp
    mov     r2, r5
    ldr     r3, =TRY_LOAD
    blx     r3
    subs    r8, r0, #0
    beq     9f
    mov     r0, r6
    ldr     r1, =BASE + (gb_path - blob_start)
    mov     r2, r8
    mov     r3, r5
    ldr     ip, =WRITE_LOCKED
    blx     ip
    mov     r5, r0
    mov     r0, r6
    mov     r1, r8
    ldr     r3, =FREE_BYTES
    blx     r3
    cmp     r5, #0
    beq     9f
    ldr     r8, [r4, #V_GBX]
5:  str     r7, [r8, #GBX_CONF]
    mov     r0, r6
    mov     r1, r8
    bl      idx_write
9:  add     sp, sp, #24
    pop     {r4, r5, r6, r7, r8, pc}

    .ltorg

@ idx_write(r0 = Resource, r1 = 表) -> r0 = Write 的结果
idx_write:
    mov     r2, r1
    ldr     r1, =BASE + (gbx_path - blob_start)
    ldr     r3, =GBX_BYTES
    ldr     ip, =WRITE_LOCKED
    bx      ip

@ gb_slot_path(r0 = 24 字节缓冲, r1 = 槽 1..20, r2 = 扩展名 4 字节) -> "I:\AWWW\GBss.ext"
gb_slot_path:
    push    {r4, r5, lr}
    mov     r4, r0
    mov     r5, r2
    ldr     r2, =0x415C3A49             @ "I:\A"
    str     r2, [r4]
    ldr     r2, =0x5C575757             @ "WWW\"
    str     r2, [r4, #4]
    mov     r0, r1
    bl      two_dig
    lsl     r0, r0, #16
    ldr     r2, =0x4247                 @ "GB"
    orr     r0, r0, r2
    str     r0, [r4, #8]
    str     r5, [r4, #12]
    mov     r0, #0
    str     r0, [r4, #16]
    pop     {r4, r5, pc}

@ two_dig(r0 = 0..99) -> r0 = 两位十进制 ASCII（十位在低字节）。只改 r0–r2。
two_dig:
    mov     r1, #'0'
1:  cmp     r0, #10
    subhs   r0, r0, #10
    addhs   r1, r1, #1
    bhs     1b
    add     r0, r0, #'0'
    orr     r0, r1, r0, lsl #8
    bx      lr

    .ltorg

@ ---------------------------------------------------------------------------
@ 文件小工具

@ page_drop(r0 = 视图)：视图上挂着读来的页 → 放掉（页面指针清 0）。读别的文件之前用，保证小内存池里同时只有一块。
page_drop:
    ldr     r1, [r0, #PAGE_PTR]
    cmp     r1, #SPECIAL_MAX
    bxls    lr
    mov     r1, #0
    b       set_page

    .ltorg

@ file_into(r0 = 目标缓冲, r1 = 路径（可改的盘符 I:）, r2 = 大小, r3 = 1：机内读不到再读卡) -> r0 = 1 / 0。
@ 文件大小必须正好是 r2（GetFileSize 核对）；TryLoad → 拷进目标 → 放掉。
file_into:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, r2
    mov     r8, r3
    bl      res_get
    subs    r7, r0, #0
    beq     8f
1:  mov     r0, r7
    mov     r1, r5
    mov     r2, #0
    ldr     r3, =GB_SIZE
    blx     r3
    cmp     r0, r6
    bne     5f
    mov     r0, r7
    mov     r1, r5
    mov     r2, r6
    ldr     r3, =TRY_LOAD
    blx     r3
    cmp     r0, #0
    beq     5f
    mov     r1, r0
    push    {r1}
    mov     r0, r4
    mov     r2, r6
    bl      mem_copy
    pop     {r1}
    mov     r0, r7
    ldr     r3, =FREE_BYTES
    blx     r3
    mov     r0, #1
    pop     {r4, r5, r6, r7, r8, pc}
5:  cmp     r8, #0
    beq     8f
    ldrb    r0, [r5]
    cmp     r0, #'I'
    bne     8f
    mov     r0, #'C'
    strb    r0, [r5]
    b       1b
8:  mov     r0, #0
    pop     {r4, r5, r6, r7, r8, pc}

@ mem_copy(r0 = 目标, r1 = 源, r2 = 字节数)。只改 r0–r3。
mem_copy:
    orr     r3, r0, r1
    tst     r3, #3
    bne     2f
1:  cmp     r2, #4
    blo     2f
    ldr     r3, [r1], #4
    str     r3, [r0], #4
    sub     r2, r2, #4
    b       1b
2:  cmp     r2, #0
    bxeq    lr
3:  ldrb    r3, [r1], #1
    strb    r3, [r0], #1
    subs    r2, r2, #1
    bne     3b
    bx      lr

@ mem_zero(r0 = 地址, r1 = 字节数)。只改 r0–r2。
mem_zero:
    mov     r2, #0
1:  subs    r1, r1, #1
    bxlo    lr
    strb    r2, [r0], #1
    b       1b

@ str_put(r0 = 目标, r1 = 源 0 结尾) -> r0 = 目标里 0 的位置。只改 r0–r2。
str_put:
1:  ldrb    r2, [r1], #1
    strb    r2, [r0]
    cmp     r2, #0
    bxeq    lr
    add     r0, r0, #1
    b       1b

    .ltorg

@ dir_open(r0 = 路径) -> r0 = 句柄 / 0。原厂资源对象的文件系统对象：[res + 0x38] 虚表 +0x74(fs, 路径, &句柄, &错误) → 1 成功。
dir_open:
    push    {r4, r5, lr}
    sub     sp, sp, #12
    mov     r4, r0
    bl      res_get
    cmp     r0, #0
    beq     8f
    ldr     r5, [r0, #0x38]
    cmp     r5, #0
    beq     8f
    mov     r0, #0
    str     r0, [sp]
    str     r0, [sp, #4]
    mov     r0, r5
    mov     r1, r4
    mov     r2, sp
    add     r3, sp, #4
    ldr     ip, [r5]
    ldr     ip, [ip, #FS_OPEN]
    blx     ip
    cmp     r0, #0
    ldrne   r0, [sp]
    b       9f
8:  mov     r0, #0
9:  add     sp, sp, #12
    pop     {r4, r5, pc}

@ dir_read(r0 = 句柄, r1 = DE_BYTES 字节的项) -> r0 = 1 读到 / 0 完了
dir_read:
    push    {r4, r5, r6, lr}
    sub     sp, sp, #8
    mov     r4, r0
    mov     r6, r1
    bl      res_get
    cmp     r0, #0
    beq     8f
    ldr     r5, [r0, #0x38]
    cmp     r5, #0
    beq     8f
    mov     r0, r6
    mov     r1, #DE_BYTES
    bl      mem_zero
    mov     r0, #0
    str     r0, [sp]
    mov     r0, r5
    mov     r1, r4
    mov     r2, r6
    mov     r3, sp
    ldr     ip, [r5]
    ldr     ip, [ip, #FS_READ]
    blx     ip
    cmp     r0, #0
    movne   r0, #1
    b       9f
8:  mov     r0, #0
9:  add     sp, sp, #8
    pop     {r4, r5, r6, pc}

@ dir_close(r0 = 句柄)
dir_close:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    bl      res_get
    cmp     r0, #0
    beq     9f
    ldr     r5, [r0, #0x38]
    cmp     r5, #0
    beq     9f
    mov     r0, r5
    mov     r1, r4
    mov     r2, #0
    ldr     ip, [r5]
    ldr     ip, [ip, #FS_CLOSE]
    blx     ip
9:  pop     {r4, r5, r6, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 打开菜单时：读机内表、和卡上 AWWW_SHUTDOWN\ 对账、导入新图

@ sd_open(r0 = 视图)：open_pages 里、读页之前调。V_GBX 没有就分配；读 I:\AWWW\GB.IDX（不对就清空）；对账；
@ 选择画面从已配置那张开始看。
sd_open:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     r0, [r4, #V_GBX]
    cmp     r0, #0
    bne     1f
    ldr     r0, =GBX_BYTES
    ldr     r3, =OP_NEW
    blx     r3
    str     r0, [r4, #V_GBX]
    cmp     r0, #0
    beq     9f
1:  ldr     r5, [r4, #V_GBX]
    mov     r0, r4
    bl      page_drop
    mov     r0, r5
    ldr     r1, =BASE + (gbx_path - blob_start)
    ldr     r2, =GBX_BYTES
    mov     r3, #0
    bl      file_into
    cmp     r0, #0
    beq     2f
    mov     r0, r5
    ldr     r1, =GBX_BYTES
    bl      gbx_valid
    cmp     r0, #0
    bne     3f
2:  mov     r0, r5
    bl      gbx_clear
3:  mov     r0, r4
    bl      sd_sync
    mov     r0, r4
    bl      sd_conf
    str     r1, [r4, #V_SIDX]
9:  pop     {r4, r5, r6, pc}

@ sd_sync(r0 = 视图)：卡上根目录找 AWWW_S~n / AWWWSHUT 文件夹 → 列出 JPG（按名字取前 20）→ gbx_merge 和 V_GBX 对账 →
@ 新的逐张导入 → 卡上没了的槽在机内写 "NONE"（腾地方）→ 配置的那张没了：GOODBYE.JPG 写 "NONE" → 写 GB.IDX、换进 V_GBX。
@ 没有卡 / 没有文件夹 / 表一样：什么都不写。V_SYNC = 结果（诊断）。
    .equ SY_PATH,       0               @ 栈上：文件夹路径 "C:\AWWW_SHUTDOWN" / "C:\AWWW_S~1"（20）
    .equ SY_FILE,       20              @ 文件路径（32：长名文件夹 17 + 名字 12 + 0 = 30）
    .equ SY_ENT,        52              @ 目录项（DE_BYTES）
    .equ SY_TODO,       52 + DE_BYTES   @ 待导入下标（GBX_MAX，对齐 4 → 20）
    .equ SY_SIZE,       52 + DE_BYTES + 24
sd_sync:
    push    {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub     sp, sp, #SY_SIZE
    sub     sp, sp, #4
    mov     r4, r0
    mov     r11, #0x10000               @ 状态：1 = 没找到文件夹
    ldr     r10, [r4, #V_GBX]
    cmp     r10, #0
    beq     90f
    add     r0, sp, #SY_PATH            @ V18（机主真机：卡是 exFAT，关机图找不到）：exFAT 没有 8.3 短名，根目录里这一项名字是空的、
    ldr     r1, =BASE + (gb_long_dir - blob_start)  @ 短名路径打不开，长名路径 C:\AWWW_SHUTDOWN 能开（tools/emu_dir18_probe.py）→ 先试长名
    bl      str_put
    add     r0, sp, #SY_PATH
    bl      dir_open
    subs    r5, r0, #0
    beq     0f
    bl      dir_close
    b       21f
0:  ldr     r0, =0x005C3A43             @ "C:\"（FAT32 卡：长名路径打不开，根目录里找短名 AWWW_S~n / AWWWSHUT）
    str     r0, [sp, #SY_PATH]
    add     r0, sp, #SY_PATH
    bl      dir_open
    subs    r5, r0, #0
    beq     90f
    mov     r6, #0                      @ r6 = 找到了
1:  mov     r0, r5
    add     r1, sp, #SY_ENT
    bl      dir_read
    cmp     r0, #0
    beq     2f
    ldrb    r0, [sp, #SY_ENT + DE_ATTR]
    tst     r0, #0x10
    beq     1b
    add     r0, sp, #SY_ENT
    mov     r1, #13
    bl      gbx_is_dir
    cmp     r0, #0
    beq     1b
    mov     r0, #0
    strb    r0, [sp, #SY_ENT + 12]
    add     r0, sp, #SY_PATH + 3
    add     r1, sp, #SY_ENT
    bl      str_put
    mov     r6, #1
2:  mov     r0, r5
    bl      dir_close
    cmp     r6, #0
    beq     90f
21: mov     r11, #0x20000               @ 2 = 列不出来 / 内存不够
    ldr     r0, =GBX_BYTES
    ldr     r3, =OP_NEW
    blx     r3
    subs    r9, r0, #0                  @ r9 = 新表
    beq     90f
    bl      gbx_clear
    add     r0, sp, #SY_PATH
    bl      dir_open
    subs    r5, r0, #0
    beq     80f
3:  mov     r0, r5
    add     r1, sp, #SY_ENT
    bl      dir_read
    cmp     r0, #0
    beq     4f
    ldrb    r0, [sp, #SY_ENT + DE_ATTR]
    tst     r0, #0x18                   @ 目录、卷标不要
    bne     3b
    mov     r0, #0
    strb    r0, [sp, #SY_ENT + 12]
    add     r0, sp, #SY_ENT
    mov     r1, #13
    bl      gbx_is_jpg
    cmp     r0, #0
    beq     3b
    mov     r0, r9
    add     r1, sp, #SY_ENT
    mov     r2, #13
    ldr     r3, [sp, #SY_ENT + DE_SIZE]
    bl      gbx_insert
    b       3b
4:  mov     r0, r5
    bl      dir_close
    mov     r0, r9
    mov     r1, r10
    add     r2, sp, #SY_TODO
    bl      gbx_merge
    mov     r8, r0                      @ r8 = 待导入个数 | 0x100 配置没了 | 0x200 一样
    mov     r11, #0x30000               @ 3 = 一样，不写
    tst     r8, #0x200
    bne     80f
    mov     r11, #0x40000               @ 4 = 写了
    and     r7, r8, #0xFF
    mov     r6, #0
5:  cmp     r6, r7                      @ 逐张导入
    bhs     6f
    add     r0, sp, #SY_TODO
    ldrb    r0, [r0, r6]
    mov     r1, #GBX_ENT
    mla     r0, r1, r0, r9
    add     r0, r0, #GBX_E
    add     r1, sp, #SY_PATH
    add     r2, sp, #SY_FILE
    bl      sd_import
    add     r6, r6, #1
    b       5b
6:  mov     r0, r10                     @ 卡上没了的槽：机内两个文件写 "NONE"
    mov     r1, r9
    bl      sd_drop_old
    tst     r8, #0x100
    beq     7f
    bl      res_get
    cmp     r0, #0
    beq     7f
    ldr     r1, =0x454E4F4E
    str     r1, [sp, #SY_FILE]
    ldr     r1, =BASE + (gb_path - blob_start)
    add     r2, sp, #SY_FILE
    mov     r3, #4
    ldr     ip, =WRITE_LOCKED
    blx     ip
7:  mov     r0, r10                     @ 新表换进 V_GBX，写 GB.IDX
    mov     r1, r9
    ldr     r2, =GBX_BYTES
    bl      mem_copy
    bl      res_get
    cmp     r0, #0
    beq     80f
    mov     r1, r10
    bl      idx_write
    cmp     r0, #0
    orreq   r11, r11, #0x100000         @ 写表失败
80: mov     r0, r9
    ldr     r3, =OP_DELETE
    blx     r3
90: ubfx    r8, r8, #0, #16
    cmp     r11, #0x30000
    orrhs   r11, r11, r8
    str     r11, [r4, #V_SYNC]
    add     sp, sp, #4
    add     sp, sp, #SY_SIZE
    pop     {r4, r5, r6, r7, r8, r9, r10, r11, pc}

    .ltorg
gb_long_dir:
    .asciz  "C:\\AWWW_SHUTDOWN"
    .p2align 2

@ sd_import(r0 = 新表里的项, r1 = 文件夹路径, r2 = 32 字节缓冲)：卡上那张读进来（≤ GB_MAX 整个读；更大的读开头 GB_HEAD 找内嵌预览），
@ gb_extract →（V28：4:4:4 先转 4:2:2）写 I:\AWWW\GBss.JPG；再解成缩略图写 GBss.THM。关机图写成了 → ok = 1（缩略图失败不算：菜单里画占位图）。
sd_import:
    push    {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub     sp, sp, #28
    mov     r11, #0                     @ V28：r11 = 转好的 4:2:2（operator new，GB_MAX）；0 = 用 r8（原厂缓冲）
    mov     r4, r0
    mov     r5, r2
    mov     r0, #0
    strb    r0, [r4, #GE_OK]
    mov     r0, r5
    bl      str_put
    mov     r1, #'\\'
    strb    r1, [r0], #1
    mov     r1, r4
    bl      str_put
    bl      res_get
    subs    r10, r0, #0
    beq     9f
    ldr     r6, [r4, #GE_SIZE]          @ r6 = 文件总长
    ldr     r0, =GB_MIN
    cmp     r6, r0
    blo     9f
    mov     r7, r6
    ldr     r0, =GB_MAX
    cmp     r7, r0
    ldrhi   r7, =GB_HEAD                @ r7 = 读多少
    mov     r0, r10
    mov     r1, r5
    mov     r2, r7
    ldr     r3, =TRY_LOAD
    blx     r3
    subs    r8, r0, #0
    beq     9f
    mov     r0, r8
    mov     r1, r7
    mov     r2, r6
    bl      gb_extract
    mov     r9, r0                      @ r9 = 关机图长度
    ldr     r1, =GB_MIN
    cmp     r9, r1
    blo     8f
    ldr     r1, =GB_MAX
    cmp     r9, r1
    bhi     8f
    mov     r0, r8                      @ V28：4:4:4 → 4:2:2
    mov     r1, r9
    bl      gb422_need
    cmp     r0, #0
    beq     3f
    bl      gb422_work_bytes
    ldr     r3, =OP_NEW
    blx     r3
    subs    r7, r0, #0                  @ r7 = 工作区（读多少用完了）
    beq     3f
    ldr     r0, =GB_MAX
    ldr     r3, =OP_NEW
    blx     r3
    subs    r11, r0, #0
    beq     2f
    str     r7, [sp]                    @ gb422_run(jpeg, n, out, cap, work)
    mov     r0, r8
    mov     r1, r9
    mov     r2, r11
    ldr     r3, =GB_MAX
    bl      gb422_run
    mov     r6, r0                      @ r6 = 转好的长度（文件总长用完了）
2:  mov     r0, r7
    ldr     r3, =OP_DELETE
    blx     r3
    cmp     r11, #0
    beq     3f
    ldr     r1, =GB_MIN
    cmp     r6, r1
    blo     1f
    ldr     r1, =GB_MAX
    cmp     r6, r1
    bls     4f
1:  mov     r0, r11                     @ 转失败：放掉，原样写
    ldr     r3, =OP_DELETE
    blx     r3
    mov     r11, #0
    b       3f
4:  mov     r0, r10                     @ 转好了：原缓冲先放掉，换成转好的
    mov     r1, r8
    ldr     r3, =FREE_BYTES
    blx     r3
    mov     r8, r11
    mov     r9, r6
3:  mov     r0, sp
    ldrb    r1, [r4, #GE_SLOT]
    ldr     r2, =0x47504A2E             @ ".JPG"
    bl      gb_slot_path
    mov     r0, r10
    mov     r1, sp
    mov     r2, r8
    mov     r3, r9
    ldr     ip, =WRITE_LOCKED
    blx     ip
    cmp     r0, #0
    beq     8f
    mov     r0, #1
    strb    r0, [r4, #GE_OK]
    mov     r0, r8                      @ 缩略图
    mov     r1, r9
    ldrb    r2, [r4, #GE_SLOT]
    bl      thm_make
8:  cmp     r11, #0                     @ V28：转好的那份是 operator new 的
    movne   r0, r11
    ldrne   r3, =OP_DELETE
    bne     7f
    mov     r0, r10
    mov     r1, r8
    ldr     r3, =FREE_BYTES
7:  blx     r3
9:  add     sp, sp, #28
    pop     {r4, r5, r6, r7, r8, r9, r10, r11, pc}

    .ltorg

@ thm_make(r0 = 关机图 JPEG, r1 = 长度, r2 = 槽)：jd_thumb 解成 300x200 → AWC1 文件写 I:\AWWW\GBss.THM。
@ 工作区（jd_work_bytes，约 860 KB）和输出（THM_FILE）用 operator new，用完放掉；分配不到就不做。
thm_make:
    push    {r4, r5, r6, r7, r8, lr}
    sub     sp, sp, #32
    mov     r4, r0
    mov     r5, r1
    mov     r6, r2
    ldr     r0, =THM_FILE
    ldr     r3, =OP_NEW
    blx     r3
    subs    r7, r0, #0
    beq     9f
    bl      jd_work_bytes
    ldr     r3, =OP_NEW
    blx     r3
    subs    r8, r0, #0
    beq     7f
    str     r8, [sp, #4]                @ jd_thumb(jpeg, n, rgb, ow, oh, work)
    mov     r0, #THM_H
    str     r0, [sp]
    mov     r0, r4
    mov     r1, r5
    add     r2, r7, #12
    ldr     r3, =THM_W
    bl      jd_thumb
    mov     r5, r0
    mov     r0, r8
    ldr     r3, =OP_DELETE
    blx     r3
    cmp     r5, #0
    beq     7f
    ldr     r0, =0x31435741             @ "AWC1"
    str     r0, [r7]
    ldr     r0, =THM_X | (THM_Y << 16)
    str     r0, [r7, #4]
    ldr     r0, =THM_W | (THM_H << 16)
    str     r0, [r7, #8]
    ldr     r0, =THM_FILE - 8
    add     r0, r7, r0
    mov     r1, #0
    str     r1, [r0]
    str     r1, [r0, #4]
    add     r0, sp, #8
    mov     r1, r6
    ldr     r2, =0x4D48542E             @ ".THM"
    bl      gb_slot_path
    bl      res_get
    cmp     r0, #0
    beq     7f
    add     r1, sp, #8
    mov     r2, r7
    ldr     r3, =THM_FILE
    ldr     ip, =WRITE_LOCKED
    blx     ip
7:  mov     r0, r7
    ldr     r3, =OP_DELETE
    blx     r3
9:  add     sp, sp, #32
    pop     {r4, r5, r6, r7, r8, pc}

    .ltorg

@ sd_drop_old(r0 = 旧表, r1 = 新表)：旧表里用着、新表里不用了的槽 → 机内 GBss.JPG / GBss.THM 写 "NONE"（腾地方）。
sd_drop_old:
    push    {r4, r5, r6, r7, r8, lr}
    sub     sp, sp, #32
    mov     r4, r0
    mov     r5, r1
    mov     r6, #0                      @ r6 = 新表用着的槽（位图）
    ldr     r7, [r5, #GBX_N]
    mov     r0, #0
1:  cmp     r0, r7
    bhs     2f
    mov     r1, #GBX_ENT
    mla     r1, r0, r1, r5
    ldrb    r1, [r1, #GBX_E + GE_SLOT]
    mov     r2, #1
    orr     r6, r6, r2, lsl r1
    add     r0, r0, #1
    b       1b
2:  ldr     r7, [r4, #GBX_N]
    cmp     r7, #GBX_MAX
    movhi   r7, #GBX_MAX
    mov     r8, #0
3:  cmp     r8, r7
    bhs     9f
    mov     r1, #GBX_ENT
    mla     r1, r8, r1, r4
    ldrb    r1, [r1, #GBX_E + GE_SLOT]
    add     r8, r8, #1
    sub     r0, r1, #1
    cmp     r0, #GBX_MAX
    bhs     3b
    mov     r2, #1
    tst     r6, r2, lsl r1
    bne     3b
    push    {r1}
    add     r0, sp, #12
    ldr     r2, =0x47504A2E             @ ".JPG"
    bl      gb_slot_path
    add     r0, sp, #12
    bl      none_write
    pop     {r1}
    add     r0, sp, #8
    ldr     r2, =0x4D48542E             @ ".THM"
    bl      gb_slot_path
    add     r0, sp, #8
    bl      none_write
    b       3b
9:  add     sp, sp, #32
    pop     {r4, r5, r6, r7, r8, pc}

@ none_write(r0 = 路径)：写 4 字节 "NONE"
none_write:
    push    {r4, lr}
    sub     sp, sp, #8
    mov     r4, r0
    ldr     r0, =0x454E4F4E
    str     r0, [sp]
    bl      res_get
    cmp     r0, #0
    beq     9f
    mov     r1, r4
    mov     r2, sp
    mov     r3, #4
    ldr     ip, =WRITE_LOCKED
    blx     ip
9:  add     sp, sp, #8
    pop     {r4, pc}

    .ltorg

@ menu_free(r0 = 视图)：关菜单时放掉卷盒、缩略图、表的缓冲（下次打开再分配、再读）
menu_free:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, #V_CAN
    bl      1f
    mov     r5, #V_THM
    bl      1f
    mov     r5, #V_GBX
    bl      1f
    mov     r0, #0
    str     r0, [r4, #V_CANF]
    str     r0, [r4, #V_THMS]
    mov     r0, r4                      @ V18：删除队列（没删完的留在 VOID.DAT，下次打开接着删）
    bl      vq_free
    pop     {r4, r5, r6, pc}
1:  push    {lr}
    ldr     r0, [r4, r5]
    mov     r1, #0
    str     r1, [r4, r5]
    cmp     r0, #0
    ldrne   r3, =OP_DELETE
    blxne   r3
    pop     {pc}

    .ltorg
    .p2align 2
tab_order:                              @ 显示顺序 → 标签号：AWWW相机 · 收藏 · 胶片 · 质感 · 关机画面 · 关于
    .byte   TAB_CAM, TAB_FAV, TAB_FILM, TAB_TEX, TAB_SD, TAB_ABOUT
tab_rank:                               @ 标签号 → 显示顺序
    .byte   1, 2, 3, 5, 0, 4
gbx_path:
    .asciz  "I:\\AWWW\\GB.IDX"
    .p2align 2

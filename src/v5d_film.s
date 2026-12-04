@ V5D：在诊断版 V4D 上只改一处——DISP 关卡后，把同一次按键随后的"松开"动作 0x37（长按时先来 0x38）也吞掉。
@ 依据（V4D 真机色块，视频 IMG_5414）：DISP 关卡后紧跟一条 0x37 交给了原厂（标志 0x0B：卡已隐藏），原厂在 0x37 上切显示模式；
@ 同理 OK 每按一次也是 0x32 + 松开 0x35。诊断记录和卡上色块照留，继续查开机按 OK 卡闪一下的问题。
    .syntax unified
    .arm
    .text

    .equ BASE,          0x540B5600
    .equ OP_NEW,        0x536AF2A8
    .equ GROUPVIEW_CTOR,0x53393CB4
    .equ SET_VISIBLE,   0x533AD3C0
    .equ VIEW_DRAW,     0x533AB9BC
    .equ NEEDS_DISPLAY, 0x533AD308      @ 视图没脏时标脏（置 +0xA0 并通知父视图）
    .equ LIVE_HANDLER,  0x5320C844
    .equ LVC_SLOT,      0x55063918
    .equ ROOT_OFF,      0x15C
    .equ KIDS_BEGIN,    0xC
    .equ KIDS_END,      0x10
    .equ ACT_DISP,      0x36
    .equ ACT_OK,        0x32
    .equ VISIBLE_OFF,   0x9E
    .equ PAGE_W,        720
    .equ PAGE_H,        480
    .equ OBJ_SIZE,      0x100
    .equ USERDATA_GET,  0x5320B31C      @ 用户设置对象；主记录 = [对象 + 4]
    .equ TONE_STORE0,   0x5327B394      @ (对象, 色调)：写组 No0 的色调再"全部生效"；No1/No2 依次 +0x20
    .equ RESET_SHOOT,   0x5326CC40
    .equ FILM_OFF,      5
    .equ FILM_MAGIC_OFF,0xD
    .equ FILM_SUM_OFF,  0xE
    .equ SEL_FLAG_OFF,  0xF
    .equ SEL_FLAG,      0x5A
    .equ FILM_MAGIC,    0xA7
    .equ FILM_SALT,     0x3C
    .equ THE_FILM,      5               @ Kodak Portra 400
    .equ TONE_STD,      11
    .equ TONE_KICK,     12
    .equ EAT_OFF,       0x2F            @ 主记录空位：= EAT_MAGIC 表示"刚用 DISP 关了卡，吞掉这次按键的松开"
    .equ EAT_MAGIC,     0xE7
    .equ ACT_DISP_UP,   0x37            @ DISP 松开（ActionModel 0x532234F8：松开且 +4 = 1）
    .equ ACT_DISP_LONG, 0x38            @ DISP 长按
    .equ DIAG_SEQ_OFF,  0x75
    .equ DIAG_MAGIC_OFF,0x76
    .equ DIAG_SLOT_OFF, 0x77
    .equ DIAG_MAGIC,    0xD4
    .equ DIAG_X,        448
    .equ DIAG_Y,        344
    .equ DIAG_ROW,      20
    .equ DIAG_GROUP,    84
    .equ DIAG_PITCH,    9
    .equ DIAG_W,        7
    .equ DIAG_H,        14

blob_start:

@ awww_on_action(r0 = ActionModel, r1 = 动作号) -> r0（1 = 已处理）
@ 诊断版：判断前先记下"根视图在不在、找没找到我们的卡、卡的可见标志、胶片是否生效"，判断后连同"做了什么"写进诊断记录。
@ 做法和 V3 逐条相同，只多了记录；卡打开时被吞掉的按键会让卡重画一次，好把最新记录显示出来。
@ 标志字节：bit0 根视图在、bit1 找到卡、bit2 卡可见、bit3 胶片生效；高 4 位 = 做了什么：
@   0 交给原厂，1 DISP 关卡，2 OK 选用/取消，3 打开中吞掉，4 重新显示已有的卡，5 新建卡并显示，6 吞掉 DISP 关卡后的长按 / 松开（这一条标志低 4 位为 0）
awww_on_action:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    bl      user_rec                    @ 刚用 DISP 关了卡：这次按键的长按 / 松开吞掉，别的动作先清标志再照常处理
    cmp     r0, #0
    beq     5f
    ldrb    r1, [r0, #EAT_OFF]
    cmp     r1, #EAT_MAGIC
    bne     5f
    cmp     r5, #ACT_DISP_LONG
    beq     4f
    mov     r1, #0
    strb    r1, [r0, #EAT_OFF]
    cmp     r5, #ACT_DISP_UP
    bne     5f
4:  mov     r0, r5
    mov     r1, #0x60
    bl      diag_log
    mov     r0, #1
    pop     {r4, r5, r6, r7, r8, pc}
5:  bl      find_view
    mov     r6, r0
    mov     r7, #0
    cmp     r1, #0
    orrne   r7, r7, #1
    cmp     r6, #0
    beq     1f
    orr     r7, r7, #2
    ldrb    r0, [r6, #VISIBLE_OFF]
    cmp     r0, #0
    orrne   r7, r7, #4
1:  bl      film_active
    cmp     r0, #0
    orrne   r7, r7, #8
    tst     r7, #4
    beq     10f
    cmp     r5, #ACT_DISP               @ 打开中：DISP 关闭，OK 选用 / 取消，其余吞掉
    bne     25f
    mov     r0, r5
    orr     r1, r7, #0x10
    bl      diag_log
    mov     r0, r6
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
    bl      user_rec                    @ 记下"吞掉这次 DISP 的松开"
    cmp     r0, #0
    movne   r1, #EAT_MAGIC
    strbne  r1, [r0, #EAT_OFF]
    b       30f
25: cmp     r5, #ACT_OK
    bne     28f
    tst     r7, #8
    bne     26f
    bl      select_film
    b       27f
26: bl      deselect_film
27: mov     r8, #0x20
    b       29f
28: mov     r8, #0x30
29: mov     r0, r5
    orr     r1, r7, r8
    bl      diag_log
    mov     r0, r6                      @ 重画（换卡 / 刷新诊断色块）
    ldr     r3, =NEEDS_DISPLAY
    blx     r3
30: mov     r0, #1
    pop     {r4, r5, r6, r7, r8, pc}

10: cmp     r5, #ACT_OK                 @ 没打开：只认 OK（取景画面原厂对 OK 无动作）
    bne     90f
    mov     r8, #0x40
    cmp     r6, #0
    bne     20f
    bl      find_view
    subs    r0, r1, #0
    beq     90f
    bl      attach
    subs    r6, r0, #0
    beq     90f
    mov     r8, #0x50
20: mov     r0, r5
    orr     r1, r7, r8
    bl      diag_log
    mov     r0, r6
    mov     r1, #1
    ldr     r3, =SET_VISIBLE
    blx     r3
    b       30b

90: mov     r0, r5
    mov     r1, r7
    bl      diag_log
    mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, lr}
    ldr     pc, =LIVE_HANDLER

@ ---------------------------------------------------------------------------
@ 诊断记录：放在主记录里原厂从不读写的对齐空位（tools/rec_spare_scan.py 扫出来的），6 条循环，每条 3 字节 = 动作号、标志、序号。
@ +0x75 = 下一个序号，+0x76 = 诊断标记 0xD4（不对就整组清零），+0x77 = 下一条写到第几格（0..5）。
@ diag_log(r0 = 动作号, r1 = 标志)。保留 r4–r11。
diag_log:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    mov     r6, r1
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    ldrb    r0, [r4, #DIAG_MAGIC_OFF]
    cmp     r0, #DIAG_MAGIC
    beq     2f
    mov     r0, #0
    ldr     r2, =BASE + (diag_offs - blob_start)
    mov     r1, #6
1:  ldrb    r3, [r2], #1
    add     r3, r4, r3
    strb    r0, [r3]
    strb    r0, [r3, #1]
    strb    r0, [r3, #2]
    subs    r1, r1, #1
    bne     1b
    strb    r0, [r4, #DIAG_SLOT_OFF]
    mov     r0, #1
    strb    r0, [r4, #DIAG_SEQ_OFF]
    mov     r0, #DIAG_MAGIC
    strb    r0, [r4, #DIAG_MAGIC_OFF]
2:  ldrb    r0, [r4, #DIAG_SEQ_OFF]
    add     r1, r0, #1
    strb    r1, [r4, #DIAG_SEQ_OFF]
    ldrb    r2, [r4, #DIAG_SLOT_OFF]
    cmp     r2, #6
    movhs   r2, #0
    add     r1, r2, #1
    cmp     r1, #6
    movhs   r1, #0
    strb    r1, [r4, #DIAG_SLOT_OFF]
    ldr     r3, =BASE + (diag_offs - blob_start)
    ldrb    r3, [r3, r2]
    add     r3, r4, r3
    strb    r5, [r3]
    strb    r6, [r3, #1]
    strb    r0, [r3, #2]
9:  pop     {r4, r5, r6, pc}

@ diag_draw(r1 = 画布像素起点, r2 = 行跨度（字节）, r3 = 卡的调色板)：卡右下角画 6 行色块，最上一行是最新一条。
@ 每行三组 8 位（高位在左）：动作号、标志、序号；1 = 绿，0 = 灰。最新一行左边加一个橙块。
diag_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    mov     r9, r1
    mov     r10, r2
    mov     r11, r3
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    ldrb    r0, [r4, #DIAG_MAGIC_OFF]
    cmp     r0, #DIAG_MAGIC
    bne     9f
    ldr     ip, [r11, #4]               @ 橙色 = 调色板第 1 项
    mov     r2, #DIAG_X - 16
    mov     r7, #DIAG_Y
    bl      diag_block
    mov     r5, #0
1:  ldrb    r0, [r4, #DIAG_SLOT_OFF]
    add     r0, r0, #11
    sub     r0, r0, r5
2:  cmp     r0, #6
    subhs   r0, r0, #6
    bhs     2b
    ldr     r1, =BASE + (diag_offs - blob_start)
    ldrb    r1, [r1, r0]
    add     r6, r4, r1
    mov     r0, #DIAG_ROW
    mul     r7, r5, r0
    add     r7, r7, #DIAG_Y
    mov     r8, #0
3:  ldrb    r0, [r6, r8]
    mov     r1, #DIAG_GROUP
    mul     r2, r8, r1
    add     r2, r2, #DIAG_X
    mov     r3, #0x80
4:  tst     r0, r3
    ldrne   ip, [r11, #8]               @ 绿 = 第 2 项
    ldreq   ip, [r11, #32]              @ 灰 = 第 8 项
    bl      diag_block
    add     r2, r2, #DIAG_PITCH
    lsrs    r3, r3, #1
    bne     4b
    add     r8, r8, #1
    cmp     r8, #3
    blo     3b
    add     r5, r5, #1
    cmp     r5, #6
    blo     1b
9:  pop     {r4, r5, r6, r7, r8, r9, r10, r11, pc}

@ diag_block：在 (x = r2, y = r7) 画 DIAG_W × DIAG_H 的实心块，颜色 ip；画布 r9、跨度 r10。只改 lr 以外不动别的寄存器。
diag_block:
    push    {r0, r1, r3, lr}
    mla     r0, r7, r10, r9
    add     r0, r0, r2, lsl #2
    mov     r1, #DIAG_H
5:  mov     r3, #DIAG_W
    mov     lr, r0
6:  str     ip, [lr], #4
    subs    r3, r3, #1
    bne     6b
    add     r0, r0, r10
    subs    r1, r1, #1
    bne     5b
    pop     {r0, r1, r3, pc}

diag_offs:
    .byte   0x1D, 0x35, 0x3D, 0x55, 0x61, 0x69
    .align  2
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

@ attach(r0 = 根视图) -> r0 = 新视图（隐藏）/ 0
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

@ ---------------------------------------------------------------------------
@ 主记录和影子胶片号

@ user_rec() -> r0 = 主记录 / 0，r1 = 用户设置对象
user_rec:
    push    {r4, lr}
    ldr     r3, =USERDATA_GET
    blx     r3
    mov     r1, r0
    cmp     r0, #0
    ldrne   r0, [r0, #4]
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

@ film_init(r4 = 主记录)：标志或校验不对（出厂时空位里是栈上的残留）就把三组胶片号清零再封好。只改 r0、r3。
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

@ film_active() -> r0 = 1：当前组登记的是标准、不是录像、胶片号有效且 = 这一卷。
film_active:
    push    {r4, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    ldrb    r0, [r4, #0x44]
    cmp     r0, #0
    bne     8f
    ldrb    r1, [r4, #0x1C0]
    cmp     r1, #2
    bhi     8f
    add     r2, r4, r1, lsl #1
    ldrb    r2, [r2, #0x1C2]
    cmp     r2, #TONE_STD
    bne     8f
    bl      film_valid
    cmp     r0, #0
    beq     8f
    add     r2, r4, r1
    ldrb    r0, [r2, #FILM_OFF]
    cmp     r0, #THE_FILM
    moveq   r0, #1
    movne   r0, #0
    pop     {r4, pc}
8:  mov     r0, #0
    pop     {r4, pc}

@ select_film()：当前组记上这卷胶片，再在"正在选胶片"标志下用原厂写函数写 鲜艳 12 → 标准 11，
@ 让相机一定看到一次色调变化（取景参数重算时新胶片号已经在了）。写完重新取主记录再清标志。
select_film:
    push    {r4, r5, r6, r7, r8, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    mov     r6, r1
    ldrb    r0, [r4, #0x44]
    cmp     r0, #0
    bne     9f
    ldrb    r8, [r4, #0x1C0]
    cmp     r8, #2
    bhi     9f
    ldr     r7, =TONE_STORE0
    add     r7, r7, r8, lsl #5
    bl      film_init
    add     r0, r4, r8
    mov     r1, #THE_FILM
    strb    r1, [r0, #FILM_OFF]
    bl      film_seal
    mov     r0, #SEL_FLAG
    strb    r0, [r4, #SEL_FLAG_OFF]
    mov     r0, r6
    mov     r1, #TONE_KICK
    blx     r7
    mov     r0, r6
    mov     r1, #TONE_STD
    blx     r7
    bl      user_rec
    cmp     r0, #0
    movne   r1, #0
    strbne  r1, [r0, #SEL_FLAG_OFF]
9:  pop     {r4, r5, r6, r7, r8, pc}

@ deselect_film()：当前组胶片号清零、封好，再写 鲜艳 12 → 标准 11（不带标志，钩子照常清）。
deselect_film:
    push    {r4, r5, r6, r7, r8, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    mov     r6, r1
    ldrb    r8, [r4, #0x1C0]
    cmp     r8, #2
    bhi     9f
    ldr     r7, =TONE_STORE0
    add     r7, r7, r8, lsl #5
    bl      film_init
    add     r0, r4, r8
    mov     r1, #0
    strb    r1, [r0, #FILM_OFF]
    strb    r1, [r4, #SEL_FLAG_OFF]
    bl      film_seal
    mov     r0, r6
    mov     r1, #TONE_KICK
    blx     r7
    mov     r0, r6
    mov     r1, #TONE_STD
    blx     r7
9:  pop     {r4, r5, r6, r7, r8, pc}

@ 原厂改色调时清掉这一组的胶片号（0x5327B3A4 / B3C4 / B3E4 的 strb r1,[r3,#0x1c2/4/6] → bl tone_store_hookN）。
@ 进 r3 = 主记录、r1 = 新色调；原样写色调；主记录 +0xF = 0x5A（我们自己在选）就不清。除记录字节外寄存器全部保持。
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
@ awww_draw(r0 = 视图, r1 = 画布)：虚表 +0x4C。按"这卷选没选"挑一张卡，游程解到画布上（检查同 V1），再调基类 Draw。
awww_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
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
    bl      film_active
    cmp     r0, #0
    ldreq   r0, =BASE + (off_data - blob_start)
    ldreq   ip, =BASE + (off_end - blob_start)
    ldrne   r0, =BASE + (on_data - blob_start)
    ldrne   ip, =BASE + (on_end - blob_start)
    add     r1, r0, #64
    mov     r9, #PAGE_H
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
    cmp     r10, #16
    bhs     8f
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
    ldr     r1, [r5, #8]                @ 诊断色块画在卡上面
    mov     r2, r8
    mov     r3, r0
    bl      diag_draw
8:  mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, r9, r10, lr}
    ldr     pc, =VIEW_DRAW

    .ltorg
    .align 2
    .word   0
    .word   0x53C0A1B8                  @ GroupView 的 typeinfo
awww_vtable:                            @ GroupView（0x53C0A160）虚表 22 项的拷贝，+0x4C 换成 awww_draw
    .word   0x53393C30, 0x53393C58, 0x533AC888, 0x533AD634
    .word   0x533AB3C4, 0x53390C2C, 0x533AB548, 0x533AD318
    .word   0x533AB3CC, 0x533AB4D4, 0x533AB5D8, 0x533AC120
    .word   0x533ABA64, 0x53393BE8, 0x533AB46C, 0x533ACE44
    .word   0x533AB484, 0x53393C88, 0x533AB48C
    .word   BASE + (awww_draw - blob_start)
    .word   0x533AB4CC, 0x533AB7D4
    .align 2
off_data:
    .incbin "v2_off.bin"
off_end:
    .align 2
on_data:
    .incbin "v2_on.bin"
on_end:
    .align 2

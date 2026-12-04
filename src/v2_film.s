@ 第二版上机构建（V2）：一卷胶片（Kodak Portra 400，胶片号 5）。在 V1 的框架上加"选用 / 取消"和出图色调。
@ 开关：SD 卡上有 C:\AWWW\TEST.ON 才接管 Fn（和 V1 相同）。选用后出图跟着走，不再需要卡（数据在固件里）。
@ 界面：取景按 Fn → 胶片卡（未选用 / 已选用两张，固件里）；OK = 选用 / 取消；DISP 返回；打开时其余按键吞掉。
@ 影子色调（同 src/awww_view.s 的做法，见 reports/stage4-color.md）：相机登记的色调写成标准 11，胶片号记在用户设置主记录的
@ 对齐空位 +5/+6/+7（三组），+0xD = 0xA7、+0xE = 校验。出图那边 src/film_tone.s（ONLY_FILM = 5）只认这一卷。
@ 和完整版的区别：没有可写全局变量。"正在选胶片"标志放在主记录空位 +0xF（= 0x5A 时写色调钩子不清胶片号），
@ 用完立刻清 0；状态都从主记录现读，视图照 V1 每次在根视图子视图表里找。
@ 原厂改动（tools/awww_patches.py）：入口 0x53222838；三组写色调 0x5327B3A4/B3C4/B3E4；恢复设置 0x5327A0FC。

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
    .equ RES_GET,       0x53627BDC
    .equ EXISTS,        0x5362E684
    .equ ACT_FN,        0x16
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

blob_start:

@ awww_on_action(r0 = ActionModel, r1 = 动作号) -> r0（1 = 已处理）
awww_on_action:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    bl      find_view
    subs    r6, r0, #0
    beq     10f
    ldrb    r0, [r6, #VISIBLE_OFF]
    cmp     r0, #0
    beq     10f
    cmp     r5, #ACT_DISP               @ 打开中：DISP 关闭，OK 选用 / 取消，其余吞掉
    bne     25f
    mov     r0, r6
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
    b       30f
25: cmp     r5, #ACT_OK
    bne     30f
    bl      film_active
    cmp     r0, #0
    bne     26f
    bl      select_film
    b       27f
26: bl      deselect_film
27: mov     r0, r6                      @ 重画（换成另一张卡）
    ldr     r3, =NEEDS_DISPLAY
    blx     r3
30: mov     r0, #1
    pop     {r4, r5, r6, pc}

10: cmp     r5, #ACT_FN
    bne     90f
    bl      res_get
    cmp     r0, #0
    beq     90f
    ldr     r1, =BASE + (switch_path - blob_start)
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    beq     90f
    cmp     r6, #0
    bne     20f
    bl      find_view
    subs    r0, r1, #0
    beq     90f
    bl      attach
    subs    r6, r0, #0
    beq     90f
20: mov     r0, r6
    mov     r1, #1
    ldr     r3, =SET_VISIBLE
    blx     r3
    b       30b

90: mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, lr}
    ldr     pc, =LIVE_HANDLER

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

res_get:
    push    {r4, lr}
    ldr     r3, =RES_GET
    blx     r3
    cmp     r0, #0
    ldrne   r0, [r0, #4]
    pop     {r4, pc}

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
8:  mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, r9, r10, lr}
    ldr     pc, =VIEW_DRAW

    .ltorg
    .align 2
switch_path:
    .asciz  "C:\\AWWW\\TEST.ON"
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

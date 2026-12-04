@ 第一版上机构建（V1）：取景画面按 Fn 显示固件里的一张测试卡，DISP 返回。只做这一件事。
@ 开关：SD 卡上有 C:\AWWW\TEST.ON 才接管 Fn；没有这个文件（或没插卡）相机行为和原厂完全一样。
@ 原厂改动只有一处：0x53222838 的 bl 0x5320C844 → bl awww_on_action（取景专用按键处理，只有当前界面是取景时才走到）。
@ 不改启动路径、升级程序、拍摄链、色调、设置记录；不写 SD 卡；不碰任何原厂全局变量。
@
@ 状态全放在我们自己的视图对象里（GroupView 0xF0 字节 + 我们的字段），不用全局变量：
@   代码块在真机上按只读处理；BSS 后面只有 12 字节空隙，开机不清零，存指针会在热重启后指向别人的内存。
@   所以每次按键都从取景根视图的子视图表（根 +0xC .. +0x10）里按"虚表 = 我们的虚表"找自己的视图；
@   取景控制器重建后根视图是新的，表里没有就重新挂一个（旧的跟着旧根视图一起被原厂释放）。
@   打开 / 关闭 = 视图的可见标志（+0x9E），由原厂 SetVisible 维护。
@ 代码追加在 RTOS 末尾（tools/pack_fw.py），和 GRLife 在同一台机器上验证过的位置相同。

    .syntax unified
    .arm
    .text

    .equ BASE,          0x540B5600      @ RTOS 段原长 0x10B55C0（装在 0x53000000），末尾补齐到 0x40 后接在这里
    .equ OP_NEW,        0x536AF2A8
    .equ GROUPVIEW_CTOR,0x53393CB4      @ (this, x, y, w, [sp]=h)
    .equ SET_VISIBLE,   0x533AD3C0      @ (view, 0/1)
    .equ VIEW_DRAW,     0x533AB9BC      @ 基类 Draw(view, surface)
    .equ LIVE_HANDLER,  0x5320C844      @ 原厂取景按键处理(ActionModel, 动作号)
    .equ LVC_SLOT,      0x55063918      @ [ ] = LiveViewController
    .equ ROOT_OFF,      0x15C           @ 控制器 +0x15C = 根视图（Canvas）
    .equ KIDS_BEGIN,    0xC             @ 根视图的子视图表
    .equ KIDS_END,      0x10
    .equ RES_GET,       0x53627BDC
    .equ EXISTS,        0x5362E684      @ (res, 路径, 0) -> 1/0，不打日志
    .equ ACT_FN,        0x16
    .equ ACT_DISP,      0x36
    .equ VISIBLE_OFF,   0x9E
    .equ PAGE_W,        720
    .equ PAGE_H,        480
    .equ OBJ_SIZE,      0x100

blob_start:

@ awww_on_action(r0 = ActionModel, r1 = 动作号) -> r0（1 = 已处理）
awww_on_action:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    bl      find_view                   @ r0 = 我们的视图 / 0；r1 = 根视图 / 0
    subs    r6, r0, #0
    beq     10f
    ldrb    r0, [r6, #VISIBLE_OFF]
    cmp     r0, #0
    beq     10f
    cmp     r5, #ACT_DISP               @ 打开中：DISP 关闭，其余按键全部吞掉
    bne     30f
    mov     r0, r6
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
30: mov     r0, #1
    pop     {r4, r5, r6, pc}

10: cmp     r5, #ACT_FN                 @ 没打开：只认 Fn，而且卡上要有开关文件
    bne     90f
    bl      res_get
    cmp     r0, #0
    beq     90f
    adr     r1, switch_path
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    beq     90f
    cmp     r6, #0
    bne     20f
    bl      find_view                   @ 没有视图：挂到当前根视图上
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

90: mov     r0, r4                      @ 交还原厂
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
    adr     ip, awww_vtable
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
    adr     r0, awww_vtable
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

@ awww_draw(r0 = 视图, r1 = 画布)：虚表 +0x4C。可见、画布 32 位且至少 720x480 时，把测试卡的游程解到画布上；
@ 每对都查"没读出数据尾、个数 1..这一行剩下的像素"，只会少画、不会写出画布。最后照常调基类 Draw。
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
    ldr     r0, =BASE + (card_data - blob_start)      @ 调色板 16 项
    add     r1, r0, #64
    ldr     ip, =BASE + (card_end - blob_start)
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
card_data:
    .incbin "v1_card.bin"
card_end:
    .align 2

@ 胶片色调的三段小代码（数据表由 tools/film_tables.py 接在后面）。
    .syntax unified
    .arm
    .equ BASE,          0x54120000      @ 仿真里的装载地址（AWWW 代码 + 叠加图占到 0x5411xxxx，往后挪）；上机时换成真正的空闲区地址
    .equ CURVE_GETTER,  0x536EEDF0      @ 原厂：按选择对象取 R/G/B 三条曲线指针 (sel, &r, &g, &b)
    .text

@ ---- 0. 影子色调：当前选中的胶片 ----
@ 相机设置里登记的色调永远是原厂认识的；选胶片时色调登记成标准（11），胶片号另存在用户设置主记录的对齐空位里
@ （原厂保存/读取整块记录时原样带上，字段修正从不碰；见 reports/stage4-color.md"影子色调"一节）：
@   主记录 = [0x55063F34]；+0x44 拍照/录像（0 = 拍照）；+0x1C0 当前组 0..2；+0x1C2/+0x1C4/+0x1C6 三组色调；
@   +5/+6/+7 三组的胶片号（3..30、32..LAST_FILM = 拟合的胶片，0 = 没有；31 是原厂高反差模式，不算）；+0xD = 0xA7，+0xE = (+5 ^ +6 ^ +7 ^ 0x3C)，不对就当没有。
@ film_tone_of(r0 = ShootingInfo 里的色调) -> r0 = 出图用的色调（胶片 = 22 + 胶片号，否则原样）。只改 r0 和标志位。
    .equ USER_REC,      0x55063F34
    .equ FILM_OFF,      5
    .equ FILM_MAGIC_OFF,0xD
    .equ FILM_SUM_OFF,  0xE
    .equ FILM_MAGIC,    0xA7
    .equ FILM_SALT,     0x3C
    .equ FIRST_FILM,    3
    .ifndef LAST_FILM                   @ V8 起由 tools/film_tables.py 传进来（52 卷）；V7 及以前 35
    .equ LAST_FILM,     35
    .endif
    .equ HICON_FILM,    31              @ 编号里的空位：原厂高反差黑白
    .global film_tone_of
film_tone_of:
    cmp     r0, #11
    bxne    lr
    push    {r1, r2, r3}
    ldr     r1, user_rec
    ldr     r1, [r1]
    cmp     r1, #0
    beq     9f
.ifndef FILM_IN_MOVIE                    @ V8 起录像也用胶片色（机主 2026-11-27）；V7 及以前录像不管
    ldrb    r2, [r1, #0x44]             @ 录像不管
    cmp     r2, #0
    bne     9f
.endif
    ldrb    r2, [r1, #0x1C0]            @ 当前组
    cmp     r2, #2
    bhi     9f
    add     r3, r1, r2, lsl #1
    ldrb    r3, [r3, #0x1C2]            @ 这一组登记的色调还是标准？
    cmp     r3, #11
    bne     9f
    ldrb    r3, [r1, #FILM_MAGIC_OFF]
    cmp     r3, #FILM_MAGIC
    bne     9f
    ldrb    r3, [r1, #FILM_OFF]         @ 校验
    ldrb    r0, [r1, #FILM_OFF + 1]
    eor     r3, r3, r0
    ldrb    r0, [r1, #FILM_OFF + 2]
    eor     r3, r3, r0
    eor     r3, r3, #FILM_SALT
    ldrb    r0, [r1, #FILM_SUM_OFF]
    cmp     r3, r0
    mov     r0, #11
    bne     9f
    add     r3, r1, r2
    ldrb    r3, [r3, #FILM_OFF]         @ 这一组的胶片号
    cmp     r3, #FIRST_FILM
    blo     9f
    cmp     r3, #LAST_FILM
    bhi     9f
    .ifdef ONLY_FILM                    @ 分版上机（V2 只装一卷）：别的胶片号一律当没有
    cmp     r3, #ONLY_FILM
    bne     9f
    .endif
    cmp     r3, #HICON_FILM
    addne   r0, r3, #22
9:  pop     {r1, r2, r3}
    bx      lr
user_rec: .word USER_REC

@ ---- 1. 色调号 → 记录下标 ----
@ 调用点 0x536DC280（原：cmp r2,#0x16 / movne r1,r2 / moveq r1,#0x19）→ bl tone_to_slot + 2 个 nop。
@ 进 r2 = 色调号；出 r1 = 下标。原厂色调照旧（22 → 25）；标准 + 选了胶片 → 胶片的下标（26 起）。
@ 只改 r1 和标志位（r2 仍是 11，后面原厂代码照标准走）。lr 在调用点之后、读之前会被重新赋值（0x536DC2A0），可以用。
    .global tone_to_slot
tone_to_slot:
    push    {r0, lr}
    mov     r0, r2
    bl      film_tone_of
    cmp     r0, #0x16
    moveq   r1, #0x19
    beq     1f
    cmp     r0, #0x19
    movlt   r1, r0
    addge   r1, r0, #1
1:  pop     {r0, pc}

@ ---- 2. 打开"每通道曲线" ----
@ 调用点 0x536DD45C（原：mov r2,#0；之后 strb r2,[r3,#0xa98] 写 ShootingInfo+0x38A98，再由它决定 ctx+0x9B）。
@ 交叉冲洗（21）在这之前已经跳走，走原厂自己的预设链。其余色调原厂写 0（关），胶片色调写 2（= 交叉预设 0，固定索引、不随机）。
@ 进 r1 = 色调号。出 r2。函数尾是 ldm {.., sp, pc}，lr 可以用。
    .global film_sel
film_sel:
    push    {r0, lr}
    mov     r0, r1
    bl      film_tone_of
    mov     r2, #0
    cmp     r0, #0x19
    movge   r2, #2
    pop     {r0, pc}

@ ---- 4. 调整项代理（出图侧） ----
@ 调用点 0x536DB7FC（原：cmp r2,#0xb，参数直通函数 0x536DB7DC 按色调号逐个比较、分支到各模式读调整项的那段；
@ 22 以外的色调全部落到"一律中性"）。胶片色调（≥25）当成标准（11）：饱和度、色相、对比度、高光/暗部、锐度等
@ 按标准模式的方式读 ShootingInfo 里的值。进 r2 = 色调号；出 r2（胶片改成 11）和 cmp r2,#0xb 的标志位，
@ 调用点后面的 beq 照用。这个函数里 lr 都是先写后读（已逐条核对），bl 可以用。
    .equ PROXY_TONE,    11
    .global proxy_tone
proxy_tone:
    cmp     r2, #0x19
    movge   r2, #PROXY_TONE
    cmp     r2, #0xb
    bx      lr

@ ---- 3. 取曲线 ----
@ 调用点 0x536E87C4（原：bl CURVE_GETTER），在曲线合成函数 0x536E8668 里，ctx 存在 [fp,#-0x48]。
@ 当前记录 = [ctx+8]。是我们的胶片记录（在 rec_lo..rec_hi 之间）→ 三条曲线指针取自记录 +0x54（R），+0x200 一条接一条；
@ 否则原样交给原厂函数。原厂函数最后会把选择对象的第 0 字节清零（strb #0,[r0]），这里照做。
    .global film_curves
film_curves:
    push    {r4, r5}
    ldr     r4, [fp, #-0x48]
    ldr     r4, [r4, #8]
    ldr     r5, rec_lo
    cmp     r4, r5
    blo     1f
    ldr     r5, rec_hi
    cmp     r4, r5
    bhs     1f
    ldr     r5, [r4, #0x54]
    str     r5, [r1]
    add     r5, r5, #0x200
    str     r5, [r2]
    add     r5, r5, #0x200
    str     r5, [r3]
    mov     r4, #0
    strb    r4, [r0]
    pop     {r4, r5}
    bx      lr
1:  pop     {r4, r5}
    ldr     pc, getter
getter: .word CURVE_GETTER
rec_lo: .word 0          @ film_tables.py 填：第一份胶片记录的地址
rec_hi: .word 0          @ film_tables.py 填：最后一份胶片记录之后

@ ---- 5. 取景画面的色彩模式图标 ----
@ 调用点 0x531710C4（LiveViewController 更新色彩模式图标：bl 0x532A9B28(_, 色调) → 图标号，再 SetIcon），改成 bl lv_tone_icon。
@ 标准 + 选了胶片 → 这卷自己的图标（新编号 FIRST_ICON 起，按胶片 3..30、32..LAST_FILM 连续排，跳过 31；图标目录由 film_tables.py 加长）；
@ 否则照原厂。只改 r0（返回图标号）。调用点所在函数已压过 lr。
    .equ FIRST_ICON,    0x29F
    .global lv_tone_icon
lv_tone_icon:
    push    {r0, lr}
    mov     r0, r1
    bl      film_tone_of
    cmp     r0, #25
    blo     1f
    sub     r0, r0, #25                 @ 胶片号 - 3
    cmp     r0, #HICON_FILM - 3
    subhs   r0, r0, #1                  @ 32 起往前挪一格（31 没有图标）
    ldr     lr, first_icon
    add     r0, r0, lr
    add     sp, sp, #4
    pop     {pc}
1:  pop     {r0, lr}
    ldr     pc, tone_icon
first_icon: .word FIRST_ICON
tone_icon:  .word 0x532935DC        @ 原厂：色调 → 图标号（0x532A9B28 只是跳到这里）

@ V12 一卷 36 张（片边定稿，reports/v11-plan.md 第 16–18、22 节；实施记录 22.8）。由 src/v12_film.s .include 进来（同一个追加区）。
@
@ 状态（打包成一个字：标志 | 胶片号 << 8 | 已拍张数 << 16 | 序号 << 24）存三处：
@   · 主记录空位（tools/rec_spare_scan.py：原厂读档修正、恢复设置都不碰）：+0x85 标志、+0x86 胶片号、+0x87 张数、+0x8B 序号、
@     +0x8E 标志字节 RL_MAGIC、+0x8F 校验（= RL_SALT ^ 四个字节）。主记录关机时原厂存，开机读回 → 关机不丢进度。
@   · AW_RAM 镜像（RL_MIR + 校验）：主记录那几个字节和镜像不同（例如转到 U1–U3 原厂把用户档整块拷进主记录）→ 按镜像写回。
@   · 机内 I:\AWWW\ROLL.DAT（8 字节：状态字、状态字 ^ RLF_MAGIC）：开机后第一次（镜像无效）在界面任务里读一次，
@     序号比主记录新就用它（开机就在 U 档时主记录可能被用户档盖掉）。每次改状态序号 + 1、置"要写文件"，
@     写文件只在界面任务里、按非快门键时做（拍完紧接着写会和原厂存照片抢文件系统）。
@ 标志：SW 质感页开关开着；LD 已上卷；WAIT 待过片；DSAVED 进整卷前的 DISP 档已存（第 4–5 位）；DPEND 要切 DISP；FDIRTY 要写文件。
@ 规则（机主定）：开关开着、在胶片页对一卷按 OK = 上卷（张数 0、待拍摄），自动把原厂取景显示切到"只看取景"（DISP 档 2），
@   拍一张（只算拍照，不算录像；回放里重新编码的不算；RAW+JPEG 算一张）→ 待过片；ADJ 右拨（只在待过片时吃掉）→ 待拍摄；
@   第 36 张后 = 拍满。上卷后到拍满前：原厂 MENU、PLAY 拦住；待过片 / 拍满时全按快门拦住（录像模式不拦）。
@   没拍满（1–35 张）不能换卷（胶片页弹提示页）；质感页关开关要先确认（提示页，OK 确认 = 本卷作废）。关开关 / 卸卷后 DISP 档恢复。
@ DISP 切换：原厂取景按键处理里 DISP 只是排队一条命令，原厂随后按 0→1→2→3→0 循环（跳过用户关掉的档）。我们把主记录 +0x912
@   设成目标的前一档，再按一次 DISP（直接调原厂按键处理，不经我们的挂点）→ 原厂自己切过去、自己重画（冷启动仿真实测 1 → 2）。
@ 片边：取景根视图里一个叶子视图（roll_vtable，挂在遮幅 / 菜单前面），每轮画：清上下两段、src/roll12.c roll_paint 按状态拼小图。
@   只在拍照模式、上了卷、DISP 档 = 2 时画（用户自己按 DISP 看原厂信息时片边让开）；菜单开着不画。
@ 常量在 src/v12_roll_equ.inc。


@ rl_rec_get(r0 = 主记录) -> r0 = 状态字 / 0（标志字节或校验不对）。只改 r0–r3、ip。
rl_rec_get:
    ldrb    r1, [r0, #RL_MAGIC_OFF]
    cmp     r1, #RL_MAGIC
    bne     8f
    ldrb    r1, [r0, #RL_FLAGS]
    ldrb    r2, [r0, #RL_FILM]
    ldrb    r3, [r0, #RL_COUNT]
    ldrb    ip, [r0, #RL_SEQ]
    ldrb    r0, [r0, #RL_SUM_OFF]
    eor     r0, r0, r1
    eor     r0, r0, r2
    eor     r0, r0, r3
    eor     r0, r0, ip
    cmp     r0, #RL_SALT
    bne     8f
    orr     r0, r1, r2, lsl #8
    orr     r0, r0, r3, lsl #16
    orr     r0, r0, ip, lsl #24
    bx      lr
8:  mov     r0, #0
    bx      lr

@ rl_rec_put(r0 = 主记录, r1 = 状态字)。只改 r2。
rl_rec_put:
    strb    r1, [r0, #RL_FLAGS]
    lsr     r2, r1, #8
    strb    r2, [r0, #RL_FILM]
    lsr     r2, r1, #16
    strb    r2, [r0, #RL_COUNT]
    lsr     r2, r1, #24
    strb    r2, [r0, #RL_SEQ]
    mov     r2, #RL_MAGIC
    strb    r2, [r0, #RL_MAGIC_OFF]
    eor     r2, r1, r1, lsr #16
    eor     r2, r2, r2, lsr #8
    and     r2, r2, #0xFF
    eor     r2, r2, #RL_SALT
    strb    r2, [r0, #RL_SUM_OFF]
    bx      lr

@ mir_get() -> r0 = 镜像状态字，r1 = 1 有效 / 0。mir_put(r0 = 状态字)。只改 r0–r3。
mir_get:
    ldr     r2, =AW_RAM
    ldr     r0, [r2, #RL_MIR]
    ldr     r1, [r2, #RL_MCHK]
    eor     r1, r1, r0
    ldr     r3, =RL_MMAGIC
    cmp     r1, r3
    moveq   r1, #1
    movne   r1, #0
    bx      lr
mir_put:
    ldr     r2, =AW_RAM
    str     r0, [r2, #RL_MIR]
    ldr     r3, =RL_MMAGIC
    eor     r3, r3, r0
    str     r3, [r2, #RL_MCHK]
    bx      lr

@ roll_path(r0 = 20 字节缓冲)：拼 "I:\AWWW\ROLL.DAT"。只改 r1。
roll_path:
    ldr     r1, =0x415C3A49             @ "I:\A"
    str     r1, [r0]
    ldr     r1, =0x5C575757             @ "WWW\"
    str     r1, [r0, #4]
    ldr     r1, =0x4C4C4F52             @ "ROLL"
    str     r1, [r0, #8]
    ldr     r1, =0x5441442E             @ ".DAT"
    str     r1, [r0, #12]
    mov     r1, #0
    str     r1, [r0, #16]
    bx      lr

@ roll_get(r0 = 1：可以读机内文件（界面任务里）) -> r0 = 状态字（0 = 从没用过 / 坏了）。
@ 镜像有效：主记录和镜像不同 → 按镜像写回主记录。镜像无效（这次开机第一次）：可以读文件就和文件比序号取新的，写回主记录，再记镜像；
@ 不许读文件就只回主记录、不记镜像（开机刷新路径不碰卡）。
roll_get:
    push    {r4, r5, r6, lr}
    mov     r6, r0
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    bl      rl_rec_get
    mov     r5, r0
    bl      mir_get
    cmp     r1, #0
    beq     3f
    cmp     r0, r5
    beq     9f
    mov     r5, r0
    mov     r0, r4
    mov     r1, r5
    bl      rl_rec_put
    mov     r0, r5
    b       9f
3:  cmp     r6, #0                      @ 不许读文件（刷新 / 画面路径）：直接用主记录，镜像留到按键时再定
    moveq   r0, r5
    beq     9f
    mov     r0, r5
    bl      rl_file_merge
    cmp     r0, r5
    beq     4f
    mov     r5, r0
    mov     r0, r4
    mov     r1, r5
    bl      rl_rec_put
4:  mov     r0, r5
    bl      mir_put
    mov     r0, r5
    b       9f
8:  mov     r0, #0
9:  pop     {r4, r5, r6, pc}

@ rl_file_merge(r0 = 主记录里的状态字) -> r0 = 主记录 / 文件里较新的那个（序号按 8 位环绕比；主记录无效 = 用文件）。
rl_file_merge:
    push    {r4, r5, r6, r7, lr}
    sub     sp, sp, #28
    mov     r4, r0
    bl      res_get
    subs    r5, r0, #0
    beq     8f
    mov     r0, sp
    bl      roll_path
    mov     r0, r5
    mov     r1, sp
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    beq     8f
    mov     r0, r5
    mov     r1, sp
    mov     r2, #8
    ldr     r3, =TRY_LOAD
    blx     r3
    subs    r6, r0, #0
    beq     8f
    ldr     r7, [r6]
    ldr     r0, [r6, #4]
    eor     r0, r0, r7
    str     r0, [sp, #24]
    mov     r0, r5
    mov     r1, r6
    ldr     r3, =FREE_BYTES
    blx     r3
    ldr     r0, [sp, #24]
    ldr     r1, =RLF_MAGIC
    cmp     r0, r1
    bne     8f
    cmp     r4, #0
    moveq   r0, r7
    beq     9f
    lsr     r0, r7, #24
    sub     r0, r0, r4, lsr #24
    lsl     r0, r0, #24
    cmp     r0, #0
    movgt   r0, r7
    movle   r0, r4
    b       9f
8:  mov     r0, r4
9:  add     sp, sp, #28
    pop     {r4, r5, r6, r7, pc}

@ rl_store(r0 = 状态字)：原样写主记录 + 镜像（不加序号）。roll_set(r0 = 新状态字，序号不管)：序号 = 当前 + 1、置 FDIRTY 再写。
rl_store:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    mov     r1, r5
    bl      rl_rec_put
    mov     r0, r5
    bl      mir_put
9:  pop     {r4, r5, r6, pc}

roll_set:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    mov     r0, #0
    bl      roll_get
    lsr     r0, r0, #24
    add     r0, r0, #1
    bic     r5, r5, #0xFF000000
    orr     r5, r5, r0, lsl #24
    orr     r0, r5, #RF_FDIRTY
    bl      rl_store
    pop     {r4, r5, r6, pc}

@ rl_flush()：要写文件 → 写 I:\AWWW\ROLL.DAT（不带 FDIRTY / DPEND），写成了清 FDIRTY。只在界面任务里调。
rl_flush:
    push    {r4, r5, r6, lr}
    sub     sp, sp, #32
    mov     r0, #1
    bl      roll_get
    mov     r4, r0
    tst     r4, #RF_FDIRTY
    beq     9f
    bl      res_get
    subs    r5, r0, #0
    beq     9f
    bic     r0, r4, #RF_FDIRTY | RF_DPEND
    str     r0, [sp, #20]
    ldr     r1, =RLF_MAGIC
    eor     r0, r0, r1
    str     r0, [sp, #24]
    mov     r0, sp
    bl      roll_path
    mov     r0, r5
    mov     r1, sp
    add     r2, sp, #20
    mov     r3, #8
    ldr     ip, =WRITE_LOCKED
    blx     ip
    cmp     r0, #0
    beq     9f
    mov     r0, #0
    bl      roll_get
    bic     r0, r0, #RF_FDIRTY
    bl      rl_store
9:  add     sp, sp, #32
    pop     {r4, r5, r6, pc}

@ rl_live(r0 = 状态字) -> r0 = 1：开关开着、上了卷、胶片号 1..FILMS、张数 ≤ 36。只改 r0、r1。
rl_live:
    and     r1, r0, #RF_SW | RF_LD
    cmp     r1, #RF_SW | RF_LD
    bne     8f
    ubfx    r1, r0, #8, #8
    sub     r1, r1, #1
    cmp     r1, #FILMS
    bhs     8f
    ubfx    r1, r0, #16, #8
    cmp     r1, #RL_FULL
    bhi     8f
    mov     r0, #1
    bx      lr
8:  mov     r0, #0
    bx      lr

@ rl_mid(r0 = 状态字) -> r0 = 1：卷拍了一半（上着卷、1..35 张）。只改 r0–r2。
rl_mid:
    mov     r2, r0
    push    {lr}
    bl      rl_live
    pop     {lr}
    cmp     r0, #0
    bxeq    lr
    ubfx    r1, r2, #16, #8
    sub     r1, r1, #1
    cmp     r1, #RL_FULL - 1
    movlo   r0, #1
    movhs   r0, #0
    bx      lr

@ roll_start(r0 = 胶片号)：上卷：开关开着、上卷、待拍摄、张数 0，要切 DISP。roll_off()：关开关（卸卷），DISP 存过就要恢复。
@ roll_on()：开开关（不上卷）。
roll_start:
    push    {r4, lr}
    mov     r4, r0
    mov     r0, #1
    bl      roll_get
    and     r0, r0, #RF_KEEP
    orr     r0, r0, #RF_SW | RF_LD | RF_DPEND
    orr     r0, r0, r4, lsl #8
    bl      roll_set
    bl      rl_flush
    pop     {r4, pc}

roll_off:
    push    {r4, lr}
    mov     r0, #1
    bl      roll_get
    and     r0, r0, #RF_KEEP
    tst     r0, #RF_DSAVED
    orrne   r0, r0, #RF_DPEND
    bl      roll_set
    bl      rl_flush
    pop     {r4, pc}

roll_on:
    push    {r4, lr}
    mov     r0, #1
    bl      roll_get
    and     r0, r0, #RF_KEEP | RF_DPEND
    orr     r0, r0, #RF_SW
    bl      roll_set
    bl      rl_flush
    pop     {r4, pc}

@ roll_on_encode(r0 = 编码配置)：jpeg_tex 在拍照模式下、质感处理之前调。上着卷、没拍满、roll_shot 认 = 一张 → 张数 + 1、待过片
@ （第 36 张 = 拍满，不再待过片）。不在这里写文件、不碰视图（编码任务里）。
roll_on_encode:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r0, #0
    bl      roll_get
    mov     r5, r0
    bl      rl_live
    cmp     r0, #0
    beq     9f
    ubfx    r0, r5, #16, #8
    cmp     r0, #RL_FULL
    bhs     9f
    bl      now_ms
    mov     r3, r0
    mov     r0, r4
    ldr     r1, =AW_RAM + RL_DUP
    ldr     r2, =AW_RAM + E6_CHK
    bl      roll_shot
    cmp     r0, #0
    beq     9f
    add     r5, r5, #0x10000
    orr     r5, r5, #RF_WAIT
    ubfx    r0, r5, #16, #8
    cmp     r0, #RL_FULL
    bichs   r5, r5, #RF_WAIT
    mov     r0, r5
    bl      roll_set
9:  pop     {r4, r5, r6, pc}

@ roll_key(r0 = 动作号) -> r0 = 1：吞掉。awww_on_action 调：全按快门不管菜单开没开都先问这里；别的键只在菜单关着时问。
roll_key:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r0, #1
    bl      roll_get
    mov     r5, r0
    bl      rl_live
    cmp     r0, #0
    beq     8f
    ubfx    r6, r5, #16, #8
    cmp     r4, #ACT_S2
    bne     2f
    bl      is_movie                    @ 录像模式：全按 = 开录，不拦
    cmp     r0, #0
    bne     8f
    tst     r5, #RF_WAIT
    bne     7f
    cmp     r6, #RL_FULL
    bhs     7f
    b       8f
2:  cmp     r4, #ACT_MENU
    beq     3f
    cmp     r4, #ACT_PLAY
    blo     4f
    cmp     r4, #ACT_PLAY + 3
    bhi     4f
3:  cmp     r6, #RL_FULL
    blo     7f
    b       6f
4:  cmp     r4, #ACT_ADJ_R
    bne     6f
    tst     r5, #RF_WAIT
    beq     6f
    bic     r0, r5, #RF_WAIT            @ 过片
    bl      roll_set
    bl      user_rec
    cmp     r0, #0
    movne   r1, #EAT_ADJ
    strbne  r1, [r0, #EAT_OFF]
    bl      rl_flush
    bl      roll_redraw
    b       7f
6:  cmp     r4, #ACT_S1
    cmpne   r4, #ACT_S2
    blne    rl_flush
8:  mov     r0, #0
    pop     {r4, r5, r6, pc}
7:  mov     r0, #1
    pop     {r4, r5, r6, pc}

@ menu_open() -> r0 = 1：AWWW 菜单视图在、而且可见。只改 r0–r3、ip。
menu_open:
    push    {r4, lr}
    bl      find_view
    cmp     r0, #0
    ldrbne  r0, [r0, #VISIBLE_OFF]
    cmp     r0, #0
    movne   r0, #1
    pop     {r4, pc}

@ roll_disp(r0 = ActionModel)：awww_on_action 出口调。要切 DISP（DPEND）、菜单关着、拍照模式：
@   上着卷 → 先存当前档（只存一次），目标 = 2；没上卷 → 存过就恢复成存的那档、清 DSAVED。
@   当前档 ≠ 目标：+0x912 设成目标前一档，按一次 DISP（按下 + 松开，直接调原厂取景按键处理）。
roll_disp:
    push    {r4, r5, r6, lr}
    mov     r6, r0
    mov     r0, #0
    bl      roll_get
    mov     r4, r0
    tst     r4, #RF_DPEND
    beq     9f
    bl      menu_open
    cmp     r0, #0
    bne     9f
    bl      is_movie
    cmp     r0, #0
    bne     9f
    bl      user_rec
    subs    r5, r0, #0
    beq     9f
    ldrb    r1, [r5, #DISP_OFF]
    and     r1, r1, #3
    mov     r0, r4
    push    {r1}
    bl      rl_live
    pop     {r1}
    cmp     r0, #0
    beq     4f
    tst     r4, #RF_DSAVED
    bne     2f
    bic     r4, r4, #RF_DMODE
    orr     r4, r4, r1, lsl #4
    orr     r4, r4, #RF_DSAVED
2:  mov     r2, #DISP_VIEW
    b       5f
4:  tst     r4, #RF_DSAVED
    beq     6f
    bic     r4, r4, #RF_DSAVED
    ubfx    r2, r4, #4, #2
5:  cmp     r1, r2
    beq     6f
    add     r2, r2, #3
    and     r2, r2, #3
    strb    r2, [r5, #DISP_OFF]
    bic     r0, r4, #RF_DPEND
    bl      rl_store
    mov     r0, r6
    mov     r1, #ACT_DISP
    ldr     r3, =LIVE_HANDLER
    blx     r3
    mov     r0, r6
    mov     r1, #ACT_DISP_UP
    ldr     r3, =LIVE_HANDLER
    blx     r3
    b       9f
6:  bic     r0, r4, #RF_DPEND
    bl      rl_store
9:  pop     {r4, r5, r6, pc}

@ roll_redraw()：取景根视图里的片边视图标脏（局部重画）。
roll_redraw:
    push    {r4, lr}
    ldr     r0, =LVC_SLOT
    ldr     r0, [r0]
    ldr     ip, =BASE + (roll_vtable - blob_start)
    bl      kind_find
    cmp     r0, #0
    ldrne   r3, =SET_NEEDS_DISPLAY
    blxne   r3
    pop     {r4, pc}

@ roll_ensure(r0 = 取景控制器)：上着卷、根视图在、里面没有片边视图 → 新建（GroupView，叶子），加到子表最后再往前挪过
@ 遮幅 / AWWW 菜单视图（它们要在片边后面画），标脏。已有就不动（遮幅 / 菜单自己会挪到最后）。
roll_ensure:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    ldr     ip, =BASE + (roll_vtable - blob_start)
    bl      kind_find
    subs    r4, r1, #0
    beq     9f
    cmp     r0, #0
    bne     9f
    mov     r0, #0
    bl      roll_get
    bl      rl_live
    cmp     r0, #0
    beq     9f
    mov     r0, #ROLL_SIZE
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
    ldr     r0, =BASE + (roll_vtable - blob_start)
    str     r0, [r6]
    mov     r0, #0
    str     r0, [r6, #RV_DREW]
    str     r0, [r6, #RV_T0]
    strb    r0, [r6, #RV_EXP]           @ 曝光读数：三栏空、原始值无效（下一次拍摄信息更新时填）
    strb    r0, [r6, #RV_EXP + 8]
    strb    r0, [r6, #RV_EXP + 16]
    strb    r0, [r6, #RV_EXP + 25]
    str     r0, [r6, #RV_EKEY + 16]
    mvn     r1, #0
    strb    r1, [r6, #RV_EXP + 24]
    strb    r0, [r6, #0xA1]
    strb    r0, [r6, #0x40]
    bl      now_ms
    ldr     r1, =BOOT_TOAST_MS
    cmp     r0, r1
    movlo   r0, #1
    movhs   r0, #0
    str     r0, [r6, #RV_BOOT]
    mov     r0, r4
    mov     r1, r6
    ldr     r3, [r4]
    ldr     r3, [r3, #0x30]
    blx     r3
    bl      roll_place
    mov     r0, r6
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
9:  pop     {r4, r5, r6, pc}

@ roll_place(r4 = 根视图, r6 = 片边视图，在子表最后)：前一个是遮幅或 AWWW 菜单视图就对调，一直往前。只改 r0–r3、ip。
roll_place:
    ldr     r2, [r4, #KIDS_BEGIN]
    ldr     r3, [r4, #KIDS_END]
    cmp     r2, #0
    bxeq    lr
    sub     r3, r3, #4
1:  cmp     r3, r2
    bxls    lr
    ldr     r0, [r3]
    cmp     r0, r6
    bxne    lr
    ldr     r1, [r3, #-4]
    cmp     r1, #0
    bxeq    lr
    ldr     r0, [r1]
    ldr     ip, =BASE + (mask_vtable - blob_start)
    cmp     r0, ip
    ldrne   ip, =BASE + (awww_vtable - blob_start)
    cmpne   r0, ip
    bxne    lr
    str     r6, [r3, #-4]
    str     r1, [r3]
    sub     r3, r3, #4
    b       1b

@ roll_draw(r0 = 片边视图, r1 = 画布)：虚表 +0x4C。画布检查同 mask_draw。
roll_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r0, #0
    strb    r0, [r4, #0xA0]
    strb    r0, [r4, #0xA2]
    strb    r0, [r4, #0x40]
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
    beq     9f
    bl      menu_open                   @ 菜单开着（整页盖满）→ 这一遍不做
    cmp     r0, #0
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
    ldrh    r8, [r5, #0x18]             @ 行宽（像素）
    mov     r0, #0
    bl      roll_get
    mov     r6, r0
    bl      rl_live
    cmp     r0, #0
    beq     7f
    bl      is_movie
    cmp     r0, #0
    bne     7f
    bl      user_rec
    cmp     r0, #0
    beq     7f
    ldrb    r0, [r0, #DISP_OFF]
    cmp     r0, #DISP_VIEW
    bne     7f
    ubfx    r10, r6, #16, #8            @ r10 = 张数
    mov     r9, #0                      @ r9 = 续拍提示
    ldr     r0, [r4, #RV_BOOT]          @ 1 = 开机建的、还没画过 → 记时刻、改成 2；2 = 提示中，到点清 0
    cmp     r0, #0
    beq     3f
    mov     r9, r0
    bl      now_ms
    cmp     r9, #1
    streq   r0, [r4, #RV_T0]
    moveq   r1, #2
    streq   r1, [r4, #RV_BOOT]
    ldr     r1, [r4, #RV_T0]
    sub     r0, r0, r1
    ldr     r2, =TOAST_MS
    mov     r9, #0
    cmp     r0, r2
    movlo   r9, #1
    movhs   r0, #0
    strhs   r0, [r4, #RV_BOOT]
3:  mov     r2, #0                      @ 状态：0 待拍摄 / 1 待过片 / 2 拍满
    tst     r6, #RF_WAIT
    movne   r2, #1
    cmp     r10, #RL_FULL
    movhs   r2, #2
    movhs   r9, #0
    sub     sp, sp, #24
    ubfx    r0, r6, #8, #8
    str     r0, [sp]                    @ 胶片号
    str     r10, [sp, #4]               @ 张数
    str     r2, [sp, #8]                @ 状态
    str     r9, [sp, #12]               @ 续拍提示
    mov     r0, #0
    str     r0, [sp, #16]               @ 过片动画（没做：取景空闲时原厂不给节拍，见 22.8）
    add     r0, r4, #RV_EXP
    str     r0, [sp, #20]               @ 顶部片边 + 曝光读数三栏（计划 22.9）
    mov     r0, r7
    mov     r1, r8
    ldr     r2, =BASE + (roll_art - blob_start)
    ldr     r3, =roll_art_end - roll_art
    bl      roll_paint
    add     sp, sp, #24
    mov     r0, #1
    strb    r0, [r4, #RV_DREW]
    b       9f
7:  ldrb    r0, [r4, #RV_DREW]          @ 不该画、上次画过 → 清掉那两段
    cmp     r0, #0
    beq     9f
    mov     r0, r7
    mov     r1, r8
    bl      roll_clear
    mov     r0, #0
    strb    r0, [r4, #RV_DREW]
9:  pop     {r4, r5, r6, r7, r8, r9, r10, pc}

@ ---------------------------------------------------------------------------- 曝光读数（计划 22.9）
@ exp_hook：取景控制器虚表 0x53B2FA14 那一格（原 LV_UPDATE）。先原样跑原厂（参数照传），再 exp_update(控制器)，返回原厂的 r0。
exp_hook:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     ip, =LV_UPDATE
    blx     ip
    mov     r5, r0
    mov     r0, r4
    bl      exp_update
    mov     r0, r5
    pop     {r4, r5, r6, pc}

@ exp_update(r0 = 控制器)：是原厂取景控制器、拍照、上着卷、片边视图在、[控制器 +0x4E8] = EXP_DATA →
@ 原始值（三个浮点 + 三个标志字节）和上次一样就不做；不一样 → 用原厂三个格式化函数（和原厂取景文字同一套）出三栏字
@ （快门 / 光圈 / ISO 值，各 8 字节），和视图里存的不同才换上、标脏重画。都在界面任务里（原厂刚调过这几个函数）。
    .fpu    vfpv3-d16
exp_update:
    push    {r4, r5, r6, r7, r8, lr}
    sub     sp, sp, #72                 @ [sp] 栈参数；+8 快门 / +16 光圈 / +24 ISO（各 8 字节，连着 = 新的三栏）
    mov     r4, r0
    ldr     r0, =LVC_SLOT
    ldr     r0, [r0]
    cmp     r0, r4
    bne     9f
    ldr     r6, [r4, #0x4E8]
    ldr     r0, =EXP_DATA
    cmp     r6, r0
    bne     9f
    bl      is_movie
    cmp     r0, #0
    bne     9f
    mov     r0, #0
    bl      roll_get
    bl      rl_live
    cmp     r0, #0
    beq     9f
    mov     r0, r4
    ldr     ip, =BASE + (roll_vtable - blob_start)
    bl      kind_find
    subs    r5, r0, #0
    beq     9f
    bl      user_rec                    @ 档位：主记录 +0x142（原厂 StillExposureMode：0 P / 1 Tv / 2 Av / 5 M）；没有主记录 = 0xFF
    cmp     r0, #0
    movw    r3, #UR_EXPMODE
    ldrbne  r0, [r0, r3]
    moveq   r0, #0xFF
    strb    r0, [sp, #32]               @ 先放原值，下面映射
    add     r7, r6, #(ED_TV & 0xF00)    @ r7 → 快门（光圈 +4、ISO +8）
    add     r7, r7, #(ED_TV & 0xFF)
    ldmia   r7, {r0, r1, r2}
    ldrb    r3, [r6, #ED_HIDE]
    ldrb    ip, [r6, #ED_ISOA]
    orr     r3, r3, ip, lsl #8
    ldr     ip, =ED_ISOB
    ldrb    ip, [r6, ip]
    orr     r3, r3, ip, lsl #16
    ldrb    ip, [sp, #32]
    orr     r3, r3, ip, lsl #24         @ 键：隐藏 / A / B / 档位原值各一字节；三个浮点另存（视图刚建时键全 0，所以 0 档 P 也会算一次）
    add     ip, r5, #RV_EKEY
    ldmia   ip, {r8, lr}
    cmp     r8, r0
    cmpeq   lr, r1
    ldreq   r8, [ip, #8]
    cmpeq   r8, r2
    ldreq   r8, [ip, #12]
    cmpeq   r8, r3
    ldreq   r8, [ip, #16]
    cmpeq   r8, #1
    beq     9f
    stmia   ip, {r0, r1, r2, r3}
    mov     r8, #1
    str     r8, [ip, #16]               @ 键有效
    ldr     ip, =UI_ROOT
    blx     ip
    ldr     ip, =FMT_OBJ
    blx     ip
    mov     r8, r0                      @ 原厂格式化用的对象
    mov     r0, r8                      @ 快门：FMT_TV(对象, 缓冲, s0)
    add     r1, sp, #8
    vldr    s0, [r7]
    ldr     ip, =FMT_TV
    blx     ip
    mov     r0, r8                      @ 光圈：FMT_AV(对象, 缓冲, 隐藏, s0)
    add     r1, sp, #16
    ldrb    r2, [r6, #ED_HIDE]
    vldr    s0, [r7, #4]
    ldr     ip, =FMT_AV
    blx     ip
    ldr     ip, =ED_ISOB                @ ISO：FMT_ISO(对象, 缓冲, 隐藏, A, [sp] = B, s0)
    ldrb    ip, [r6, ip]
    str     ip, [sp]
    mov     r0, r8
    add     r1, sp, #24
    ldrb    r2, [r6, #ED_HIDE]
    ldrb    r3, [r6, #ED_ISOA]
    vldr    s0, [r7, #8]
    ldr     ip, =FMT_ISO
    blx     ip
    mov     r0, #0                      @ 三个缓冲最多 7 字 + 0 结尾，防原厂没写满
    strb    r0, [sp, #15]
    strb    r0, [sp, #23]
    strb    r0, [sp, #31]
    ldrb    r0, [sp, #32]               @ 档位码：0 P / 1 Tv / 2 Av 原样，5 M → 3，别的 → 0xFF（不画档位标）
    cmp     r0, #5
    moveq   r0, #3
    beq     3f
    cmp     r0, #3
    movhs   r0, #0xFF
3:  strb    r0, [sp, #32]
    ldr     ip, =ED_ISOB                @ 自动 ISO：原厂 B（EXP +0xCE8）== 0（原厂提示框此时写「ISO AUTO」，取景栏照常出测光的数字）
    ldrb    ip, [r6, ip]
    cmp     ip, #0
    moveq   r0, #1
    movne   r0, #0
    strb    r0, [sp, #33]
    add     r0, sp, #8                  @ 整块（EXPO_LEN 字节，和视图里存的格式一样）和存的比，一样就不重画
    add     r1, r5, #RV_EXP
    mov     r2, #0
4:  ldrb    r3, [r0, r2]
    ldrb    ip, [r1, r2]
    cmp     r3, ip
    bne     5f
    add     r2, r2, #1
    cmp     r2, #EXPO_LEN
    bne     4b
    b       9f
5:  mov     r2, #0
6:  ldrb    r3, [r0, r2]
    strb    r3, [r1, r2]
    add     r2, r2, #1
    cmp     r2, #EXPO_LEN
    bne     6b
    mov     r0, r5
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
9:  add     sp, sp, #72
    pop     {r4, r5, r6, r7, r8, pc}

@ show_msg(r0 = 菜单视图, r1 = 页名, r2 = V_MSG 值)：读卡上的提示页换上；读不到就不换（V_MSG 不变）。
show_msg:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r6, r2
    bl      load_for
    cmp     r0, #0
    beq     8f
    str     r6, [r4, #V_MSG]            @ 先记（画页时不盖胶片页叠加图）再换页
    mov     r1, r0
    mov     r0, r4
    bl      set_page
    pop     {r4, r5, r6, pc}
8:  mov     r0, r4                      @ load_for 已放掉旧页 → 按原位置重显
    bl      show_tab
    pop     {r4, r5, r6, pc}

@ msg_key(r0 = 菜单视图, r1 = 动作号) -> r0 = 1：提示页上，已处理。只认按下类的键（松开、长按不管，免得打开它的那一下松开就把它关了）：
@   换卷提示（1）：任一键回原页；关开关确认（2）：OK = 关开关（本卷作废），别的键 = 取消。
msg_key:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r6, [r4, #V_MSG]
    cmp     r6, #0
    moveq   r0, #0
    popeq   {r4, r5, r6, pc}
    cmp     r5, #ACT_OK
    cmpne   r5, #ACT_UP
    cmpne   r5, #ACT_DOWN
    cmpne   r5, #ACT_LEFT
    cmpne   r5, #ACT_RIGHT
    cmpne   r5, #ACT_ADJ_L
    cmpne   r5, #ACT_ADJ_P
    cmpne   r5, #ACT_ADJ_R
    bne     8f
    mov     r0, #0
    str     r0, [r4, #V_MSG]
    cmp     r6, #2
    cmpeq   r5, #ACT_OK
    bne     2f
    bl      roll_off
2:  mov     r0, r4
    bl      show_tab
8:  mov     r0, #1
    pop     {r4, r5, r6, pc}

    .ltorg

@ V12 片边视图的虚表：同 mask_vtable，+0x4C 画 = roll_draw
    .align 2
    .word   0
    .word   0x53C0A1B8
roll_vtable:
    .word   0x53393C30, 0x53393C58, 0x533AC888, 0x533AD634
    .word   0x533AB3C4, 0x53390C2C, 0x533AB548, 0x533AD318
    .word   0x533AB3CC, 0x533AB4D4, 0x533AB5D8, 0x533AC120
    .word   0x533ABA64, 0x53393BE8, 0x533AB46C, 0x533ACE44
    .word   0x533AB484, 0x53393C88, 0x533AB48C
    .word   BASE + (roll_draw - blob_start)
    .word   0x533AB4CC, 0x533AB7D4

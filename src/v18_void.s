@ V18（reports/v11-plan.md 22.18）：没拍满作废 = 删掉这一卷拍的照片、藏原厂 Fn 指引、片边状态小图。由 src/v18_film.s .include（在 v18_roll.s、v18_menu.s 后面）。
@
@ 一、记下这一卷每张照片的编号（存储 / 文件夹 / 文件）
@   · 原厂媒体任务收到"拍摄文件信息"时调 SetShootingFileInfo 0x534E2FB8（唯一调用处 0x534E1864，换成 bl sfi_hook）：
@     先照原厂跑，再把编号记进诊断字 DG_SFI（序号 6 位 | 存储 2 位 | 文件夹 10 位 | 文件 14 位）。
@   · 拍照编码时（roll_on_encode 算了一张）记"待配对"DG_PEND = 有效 | 当时的序号 << 25 | 时刻（8 毫秒，22 位）。
@     之后第一次拍摄文件信息（序号正好接上、10 秒内、不是录像模式）→ 这个编号进两格待写入 DG_E0 / DG_E1（满了就丢：只会少删）。
@     原厂发这条信息的时机静态看不出：拍完存好再发 → 配上的就是这一张；拍之前先发 → 配上的是下一张（也是这卷的），第一张会漏 —— 都不会配到别的照片。
@   · 待写入的编号写进机内 I:\AWWW\SHOTS.DAT（src/void18.c 的清单）：只在界面任务里、菜单关着时（按非快门键、或空闲 3 秒后的路由消息），
@     卷还上着才收；只收比上卷时最近一张新的编号、不重复、最多 36 个。
@   · 上卷（roll_start）：新卷序号，清单清空重写，卡上写 C:\AWWW\ROLLID.DAT（卷序号、卷序号 ^ RID_MAGIC）。
@ 二、作废（关开关、中途换卷都先问：确认页 C01C「那拍的这 N 张就作废啦」，OK = 作废，DISP = 继续拍（关菜单））
@   · OK：先放掉页（用原厂小内存池读小文件）、把待写入的写进清单，读清单和卡上标记 → 卸卷（roll_off）。
@     卡上标记和清单的卷序号对不上（换过卡 / 读不到）→ 一张不删，页 C01F。清单里没有 → 「删完 0 张」。
@     否则清单变成删除队列 I:\AWWW\VOID.DAT（写不进去就不删），页 C01D「正在删除」。
@   · 路由消息里一张张删（void_tick）：原厂 MediaModel 空闲（[+4] = 0、[+0x10] = 0）才发下一条；发之前先把"下一张"写回 VOID.DAT
@     （断电 / 关菜单后下次打开菜单接着删：最多少删一张，不会重删）。请求照原厂 RequestDeleteSingle 0x5322FA48 一字不差地拼（目标 0 = JPEG + RAW 一起）。
@     删除中所有键吃掉（半按 / 全按快门会关菜单：队列留在文件里，下次打开接着删；接着删之前再核对一次卡上标记）。
@   · 删完：页 C01E「已删除这一卷的 N 张照片」（N = 实际发出删除的张数）；中途换卷的这时才装新卷。
@ 三、Fn 指引：原厂 LiveViewOperationGuideView 虚表 0x53C0A9D0 的画（+0x4C，0x53C0AA1C）换成 guide_draw：AWWW 相机开着且上着卷 → 不画。
@ 四、片边状态（电池、白平衡、裁切、微距）：取景刷新时（最多每 500 毫秒）读一次，变了就让片边重画（src/roll18.c st_draw）。

    .equ DG_E0,         2               @ V18：待写入的编号（原 DG_REATT）
    .equ DG_E1,         3               @ V18：待写入的编号（原 DG_RESHOW）
    .equ DG_SFI,        4               @ V18：最近一次拍摄文件信息字（原 DG_DFMT）
    .equ DG_SFID,       9               @ V18：拍摄文件信息诊断：最近一次的时刻（8 毫秒低 16 位）| 次数 << 16 | 配上的次数 << 24（原 DG_DRAW）
    .equ DG_PEND,       12              @ V18：待配对（原 DG_DIR）
    .equ SFI_FUNC,      0x534E2FB8      @ 原厂 MediaManager::SetShootingFileInfo(this, 存储, 有效, 信息：+4 文件夹号 / +6 文件号)
    .equ PEND_WIN,      1250            @ 待配对有效期：10 秒（8 毫秒为单位）
    .equ FLUSH_WAIT,    376             @ 空闲时写清单：拍完 / 最近一次拍摄文件信息之后至少 3 秒（376 × 8 毫秒，立即数能编码）
    .equ T8_MASK,       0x3FFFFF
    .equ REC_BYTES,     168             @ src/void18.c 清单 42 个字
    .equ SH_MAGIC,      0x38314853      @ "SH18"
    .equ VD_MAGIC,      0x38314456      @ "VD18"
    .equ RID_MAGIC,     0x524F4C4C
    .equ MM_GET,        0x5320B0DC      @ 原厂：MediaModel = MM_GET(UI_ROOT())（虚表 0x53B4E2B0）
    .equ MM_SVC,        0x5320AEFC      @ 原厂：发请求用的服务对象 = MM_SVC(UI_ROOT())
    .equ MM_TGT,        0x5322E740      @ 原厂：删除目标映射（0 整个内容 / 1 / 2）
    .equ MM_BUF,        0x5322E8A8      @ 原厂：取 0x20 字节请求缓冲（清零）
    .equ MM_SEND,       0x532286DC      @ 原厂：发请求(服务, 消息号, 缓冲, 0, [sp] = &句柄对)
    .equ MSG_DEL,       0x45411004
    .equ H_LOCK,        0x536AE71C
    .equ H_UNLOCK,      0x536AE870
    .equ H_LOCKARG,     0x53D5F020
    .equ H_DTOR_DEF,    0x5316C3F4
    .equ VOID_TMO,      20000           @ 一条删除 20 秒还没办完 → 停
    .equ GUIDE_DRAW0,   0x53393D28      @ 原厂 GroupView 画（Fn 指引虚表 +0x4C 原值）
    .equ BAT_OBJ,       0x53525D5C      @ 原厂：电量对象（[返回值]）；下面三个取值同 DataDispModel 取电池图标 0x532ABDC4
    .equ BAT_ON,        0x53548748      @ = 1：用电池
    .equ BAT_LVL,       0x53548814      @ 电量 0..4（0、1 空 / 2 / 3 / 4 满）
    .equ BAT_EXT,       0x535487D0      @ 外接电种类 0..2
    .equ UR_MACRO,      0x110           @ 主记录：微距（设值 0x53273438）
    .equ UR_WB,         0x178           @ 主记录：白平衡码（设值 0x532DF1BC）
    .equ UR_CROP,       0x4C4           @ 主记录：裁切倍率（浮点；设值 0x53252684）
    .equ UR_XV,         0x20            @ 主记录：曝光补偿 EV（浮点；原厂 CommonXv，设值 0x53242208，拨盘步进 0x53223E78）
    .equ RV_ST,         0x134           @ 片边视图：状态小图 4 字节（src/roll18.c st_draw）
    .equ RV_STT,        0x138           @ 片边视图：上次读状态的时刻
    .equ ST_POLL_MS,    500
    .equ ST_NONE,       0x80FF          @ 片边状态"都不画"（电池 0xFF、白平衡 0x80、不裁、无微距）
    .equ V_VN,          0x148           @ 菜单视图：作废页上画的张数
    .equ V_VQ,          0x14C           @ 菜单视图：删除队列（operator new，REC_BYTES；关菜单时放）
    .equ V_VT,          0x150           @ 菜单视图：最近一次发删除的时刻
    .equ V_VTGT,        0x154           @ 菜单视图：作废后要装的卷（0 = 关开关）
    .equ V_VSENT,       0x158           @ 菜单视图：这次发出删除的张数
    .equ MSG_VOID,      4               @ V_MSG：作废确认页 C01C
    .equ MSG_VDEL,      5               @ V_MSG：删除中 C01D
    .equ MSG_VDONE,     6               @ V_MSG：删完 C01E / 换过卡 C01F
    .equ PG_VDEL,       ('C' | ('0' << 8) | ('1' << 16) | ('D' << 24))
    .equ PG_VDONE,      ('C' | ('0' << 8) | ('1' << 16) | ('E' << 24))
    .equ PG_VCARD,      ('C' | ('0' << 8) | ('1' << 16) | ('F' << 24))

@ ---------------------------------------------------------------------------- 一、记编号

@ sfi_hook：0x534E1864 那条 bl 0x534E2FB8 换成 bl sfi_hook（媒体任务）。参数原样给原厂，返回原厂的 r0。
sfi_hook:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r1
    mov     r5, r2
    mov     r6, r3
    ldr     ip, =SFI_FUNC
    blx     ip
    mov     r7, r0
    mov     r0, r4
    mov     r1, r5
    mov     r2, r6
    bl      sfi_note
    mov     r0, r7
    pop     {r4, r5, r6, r7, r8, pc}

@ sfi_note(r0 = 存储, r1 = 有效, r2 = 信息)：记 DG_SFI（序号 + 1；编号不合格记 0），待配对接得上就放进待写入。
sfi_note:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, #0                      @ r4 = 编号（0 = 不合格）
    tst     r1, #0xFF
    beq     1f
    cmp     r2, #0
    beq     1f
    tst     r2, #1
    bne     1f
    ldrh    r3, [r2, #4]                @ 文件夹号 100..999
    ldrh    ip, [r2, #6]                @ 文件号 1..9999
    sub     r5, r3, #100
    cmp     r5, #900
    bhs     1f
    sub     r5, ip, #1
    movw    r6, #9999
    cmp     r5, r6
    bhs     1f
    and     r0, r0, #3
    lsl     r4, r0, #24
    orr     r4, r4, r3, lsl #14
    orr     r4, r4, ip
1:  bl      dg_base
    mov     r8, r0
    ldr     r0, [r8, #DG_SFI * 4]
    lsr     r5, r0, #26                 @ r5 = 旧序号
    add     r1, r5, #1
    and     r1, r1, #63
    orr     r1, r4, r1, lsl #26
    str     r1, [r8, #DG_SFI * 4]
    bl      now8
    mov     r7, r0                      @ r7 = 现在（8 毫秒）
    ldr     r0, [r8, #DG_SFID * 4]      @ 诊断：时刻（低 16 位）、次数（16–23 位，封顶）
    and     r1, r0, #0xFF0000
    cmp     r1, #0xFF0000
    addne   r0, r0, #0x10000
    lsr     r0, r0, #16
    lsl     r0, r0, #16
    ubfx    r1, r7, #0, #16
    orr     r0, r0, r1
    str     r0, [r8, #DG_SFID * 4]
    cmp     r4, #0
    beq     9f
    ldr     r6, [r8, #DG_PEND * 4]
    tst     r6, #0x80000000
    beq     9f
    ubfx    r0, r6, #25, #6
    cmp     r0, r5
    bne     9f
    sub     r0, r7, r6
    ldr     r1, =T8_MASK
    and     r0, r0, r1
    ldr     r1, =PEND_WIN
    cmp     r0, r1
    bhs     9f
    bl      is_movie                    @ 录像模式：不配（录像文件不算这一卷）
    cmp     r0, #0
    bne     9f
    ldr     r0, [r8, #DG_E0 * 4]
    cmp     r0, #0
    streq   r4, [r8, #DG_E0 * 4]
    beq     5f
    ldr     r0, [r8, #DG_E1 * 4]
    cmp     r0, #0
    streq   r4, [r8, #DG_E1 * 4]
    bne     9f                          @ 两格都满：丢掉（只会少删）
5:  ldr     r0, [r8, #DG_SFID * 4]      @ 诊断：配上的次数（24–31 位，封顶）
    cmp     r0, #0xFF000000
    addlo   r0, r0, #0x1000000
    str     r0, [r8, #DG_SFID * 4]
9:  pop     {r4, r5, r6, r7, r8, pc}

@ now8() -> r0 = 毫秒时钟 / 8 的低 22 位。只改 r0–r3、ip。
now8:
    push    {r4, lr}
    bl      now_ms
    lsr     r0, r0, #3
    ldr     r1, =T8_MASK
    and     r0, r0, r1
    pop     {r4, pc}

@ pend_set()：roll_on_encode 算了一张之后（编码任务）：待配对 = 有效 | 现在的序号 << 25 | 时刻。
pend_set:
    push    {r4, r5, r6, lr}
    bl      dg_base
    mov     r4, r0
    ldr     r5, [r4, #DG_SFI * 4]
    lsr     r5, r5, #26
    bl      now8
    orr     r0, r0, r5, lsl #25
    orr     r0, r0, #0x80000000
    str     r0, [r4, #DG_PEND * 4]
    pop     {r4, r5, r6, pc}

@ pend_clear(r0 = 1：两格待写入也清)：清待配对。只改 r0–r3。
pend_clear:
    push    {r4, lr}
    mov     r4, r0
    bl      dg_base
    mov     r1, #0
    str     r1, [r0, #DG_PEND * 4]
    cmp     r4, #0
    strne   r1, [r0, #DG_E0 * 4]
    strne   r1, [r0, #DG_E1 * 4]
    pop     {r4, pc}

@ shots_flush()：两格待写入 → 这一卷的清单 SHOTS.DAT（界面任务、原厂小内存池空着时）。没上卷 / 清单不对 → 丢掉；读不到文件 → 放回去下次再写。
shots_flush:
    push    {r4, r5, r6, r7, r8, lr}
    sub     sp, sp, #REC_BYTES
    mov     r0, #1                      @ 先读卷状态（开机第一次会清两格），再取格子
    bl      roll_get
    mov     r7, r0
    bl      dg_base
    mov     r4, r0
    ldr     r5, [r4, #DG_E0 * 4]
    ldr     r6, [r4, #DG_E1 * 4]
    orrs    r0, r5, r6
    beq     9f
    mov     r0, #0
    cmp     r5, #0
    strne   r0, [r4, #DG_E0 * 4]
    cmp     r6, #0
    strne   r0, [r4, #DG_E1 * 4]
    mov     r0, r7
    bl      rl_live
    cmp     r0, #0
    beq     9f
    mov     r0, sp
    ldr     r1, =BASE + (shots_path - blob_start)
    mov     r2, #REC_BYTES
    mov     r3, #0
    bl      file_into
    cmp     r0, #0
    beq     8f
    mov     r7, #0
    cmp     r5, #0
    beq     1f
    mov     r0, sp
    mov     r1, r5
    bl      rec_add
    orr     r7, r7, r0
1:  cmp     r6, #0
    beq     2f
    mov     r0, sp
    mov     r1, r6
    bl      rec_add
    orr     r7, r7, r0
2:  cmp     r7, #0
    beq     9f
    bl      res_get
    cmp     r0, #0
    beq     9f
    ldr     r1, =BASE + (shots_path - blob_start)
    mov     r2, sp
    mov     r3, #REC_BYTES
    ldr     ip, =WRITE_LOCKED
    blx     ip
    b       9f
8:  mov     r0, r5                      @ 放回空着的格
    bl      slot_back
    mov     r0, r6
    bl      slot_back
9:  add     sp, sp, #REC_BYTES
    pop     {r4, r5, r6, r7, r8, pc}

@ slot_back(r0 = 编号 / 0, r4 = 诊断区)：放进空着的一格。只改 r0–r1。
slot_back:
    cmp     r0, #0
    bxeq    lr
    ldr     r1, [r4, #DG_E0 * 4]
    cmp     r1, #0
    streq   r0, [r4, #DG_E0 * 4]
    bxeq    lr
    ldr     r1, [r4, #DG_E1 * 4]
    cmp     r1, #0
    streq   r0, [r4, #DG_E1 * 4]
    bx      lr

@ shots_new()：上卷时：新卷序号；清单清空（下限 = 最近一次拍摄文件信息）写 SHOTS.DAT；卡上写 ROLLID.DAT；清待配对、待写入。
shots_new:
    push    {r4, r5, r6, r7, r8, lr}
    sub     sp, sp, #REC_BYTES + 8      @ [sp] 卡上标记 8 字节，[sp + 8] 清单
    mov     r0, #1
    bl      pend_clear
    bl      dg_base
    mov     r4, r0
    bl      now_ms
    ldr     r1, [r4, #DG_SFI * 4]
    ldr     r2, =AW_RAM + RL_DUP
    ldr     r2, [r2]
    eor     r1, r1, r2
    bl      rec_serial
    mov     r5, r0
    add     r0, sp, #8
    mov     r1, r5
    ldr     r2, [r4, #DG_SFI * 4]
    bl      rec_init
    bl      res_get
    subs    r6, r0, #0
    beq     9f
    ldr     r1, =BASE + (shots_path - blob_start)
    add     r2, sp, #8
    mov     r3, #REC_BYTES
    ldr     ip, =WRITE_LOCKED
    blx     ip
    str     r5, [sp]
    ldr     r0, =RID_MAGIC
    eor     r0, r0, r5
    str     r0, [sp, #4]
    mov     r0, r6
    ldr     r1, =BASE + (rid_path - blob_start)
    mov     r2, sp
    mov     r3, #8
    ldr     ip, =WRITE_LOCKED
    blx     ip
9:  add     sp, sp, #REC_BYTES + 8
    pop     {r4, r5, r6, r7, r8, pc}

@ rid_read(r0 = 8 字节缓冲) -> r0 = 卡上的卷序号 / 0（读不到、校验不对）。
rid_read:
    push    {r4, lr}
    mov     r4, r0
    ldr     r1, =BASE + (rid_path - blob_start)
    mov     r2, #8
    mov     r3, #0
    bl      file_into
    cmp     r0, #0
    beq     9f
    ldr     r0, [r4]
    ldr     r1, [r4, #4]
    ldr     r2, =RID_MAGIC
    eor     r1, r1, r2
    cmp     r0, r1
    movne   r0, #0
9:  pop     {r4, pc}

    .ltorg

@ ---------------------------------------------------------------------------- 二、作废

@ void_ask(r0 = 菜单视图, r1 = 作废后要装的卷 / 0 = 关开关)：确认页 C01C，N = 已拍张数。
void_ask:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r0, #1
    bl      roll_get
    ubfx    r0, r0, #16, #8
    str     r0, [r4, #V_VN]
    str     r5, [r4, #V_VTGT]
    mov     r0, r4
    ldr     r1, =MSG_OFF
    mov     r2, #MSG_VOID
    bl      show_msg
    pop     {r4, r5, r6, pc}

@ void_key(r0 = 菜单视图, r1 = 动作) -> r0 = 1。作废三页上的键（msg_key 转来；DISP 在 on_key：确认页 / 删完页 = 关菜单，删除中吃掉）。
void_key:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r6, [r4, #V_MSG]
    cmp     r6, #MSG_VOID
    bne     5f
    cmp     r5, #ACT_OK                 @ 确认页：只认 OK = 作废
    bne     9f
    mov     r0, r4
    bl      void_go
    b       9f
5:  cmp     r6, #MSG_VDONE
    bne     9f                          @ 删除中：都吃掉
    cmp     r5, #ACT_OK
    cmpne   r5, #ACT_UP
    cmpne   r5, #ACT_DOWN
    cmpne   r5, #ACT_LEFT
    cmpne   r5, #ACT_RIGHT
    cmpne   r5, #ACT_ADJ_L
    cmpne   r5, #ACT_ADJ_P
    cmpne   r5, #ACT_ADJ_R
    bne     9f
    mov     r0, #0
    str     r0, [r4, #V_MSG]
    ldr     r0, [r4, #V_VTGT]           @ 换卷作废：去 AWWW相机「当前胶卷」看新装的卷
    cmp     r0, #0
    beq     6f
    mov     r0, r4
    mov     r1, #TAB_CAM
    bl      tab_set
    mov     r0, #1
    str     r0, [r4, #V_CITEM]
6:  mov     r0, r4
    bl      show_tab
9:  mov     r0, #1
    pop     {r4, r5, r6, pc}

@ void_ov(r0 = 像素, r1 = 行字节, r2 = 菜单视图)：作废三页上画张数（ov_page 转来；换过卡那页 V_VN = -1 不画）。
void_ov:
    push    {r4, lr}
    ldr     r3, [r2, #V_VN]
    cmn     r3, #1
    popeq   {r4, pc}
    ldr     r12, [r2, #V_MSG]
    sub     r12, r12, #MSG_VOID
    sub     sp, sp, #8
    str     r12, [sp]
    str     r3, [sp, #4]
    lsr     r1, r1, #2
    ldr     r2, =BASE + (menu_art - blob_start)
    ldr     r3, =MN_ART_SIZE
    bl      menu_void
    add     sp, sp, #8
    pop     {r4, pc}

@ void_go(r0 = 菜单视图)：确认作废。见文件头。
void_go:
    push    {r4, r5, r6, r7, r8, lr}
    sub     sp, sp, #REC_BYTES + 8      @ [sp] 卡上标记，[sp + 8] 清单
    mov     r4, r0
    mov     r0, #0
    str     r0, [r4, #V_MSG]
    str     r0, [r4, #V_VSENT]
    mov     r0, r4
    bl      page_drop                   @ 放掉页：读两个小文件要用原厂小内存池
    bl      shots_flush                 @ 还在格里的先写进清单（这时卷还上着）
    add     r0, sp, #8
    ldr     r1, =BASE + (shots_path - blob_start)
    mov     r2, #REC_BYTES
    mov     r3, #0
    bl      file_into
    cmp     r0, #0
    beq     1f
    add     r0, sp, #8
    ldr     r1, =SH_MAGIC
    bl      rec_ok
1:  mov     r5, r0                      @ r5 = 清单对
    mov     r6, #0                      @ r6 = 要删的张数
    cmp     r5, #0
    ldrne   r6, [sp, #8 + 8]
    mov     r7, #0                      @ r7 = 卡上标记和清单的卷序号对得上
    mov     r0, sp
    bl      rid_read
    cmp     r0, #0
    beq     2f
    cmp     r5, #0
    beq     2f
    ldr     r1, [sp, #8 + 4]
    cmp     r0, r1
    moveq   r7, #1
2:  bl      roll_off                    @ 卸卷（删不删都卸）
    mov     r0, #0
    bl      pend_clear
    ldr     r8, [r4, #V_VTGT]
    cmp     r6, #0
    beq     30f                         @ 清单里一张都没有：「删完 0 张」
    cmp     r7, #0
    beq     40f                         @ 卡对不上：一张不删
    add     r0, sp, #8
    mov     r1, r8
    bl      rec_to_void
    cmp     r0, #0
    beq     30f
    bl      res_get
    cmp     r0, #0
    beq     30f
    ldr     r1, =BASE + (void_path - blob_start)
    add     r2, sp, #8
    mov     r3, #REC_BYTES
    ldr     ip, =WRITE_LOCKED
    blx     ip
    cmp     r0, #0
    beq     30f                         @ 队列写不进机内：不删（删到一半断电就没法接着删）
    mov     r0, r4
    add     r1, sp, #8
    bl      vq_take
    cmp     r0, #0
    bne     9f
    mov     r0, r4                      @ 拿不到内存 / 页读不到：队列留在文件里，下次打开菜单接着删；先回原页
    bl      show_tab
    b       9f
30: mov     r0, r8
    bl      void_target
    mov     r0, #0
    str     r0, [r4, #V_VN]
    mov     r0, r4
    ldr     r1, =PG_VDONE
    mov     r2, #MSG_VDONE
    bl      show_msg
    b       9f
40: mvn     r0, #0                      @ 换过卡那页不画张数
    str     r0, [r4, #V_VN]
    mov     r0, r8
    bl      void_target
    mov     r0, r4
    ldr     r1, =PG_VCARD
    mov     r2, #MSG_VDONE
    bl      show_msg
9:  add     sp, sp, #REC_BYTES + 8
    pop     {r4, r5, r6, r7, r8, pc}

@ vq_take(r0 = 菜单视图, r1 = 删除队列) -> r0 = 1：拷进 V_VQ、显示「删除中」（N = 还要删的张数）；0 = 没成（V_VQ 放掉）。
vq_take:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    bl      vq_free
    mov     r0, #REC_BYTES
    ldr     r3, =OP_NEW
    blx     r3
    subs    r6, r0, #0
    beq     8f
    mov     r1, r5
    mov     r2, #REC_BYTES
    bl      mem_copy
    str     r6, [r4, #V_VQ]
    ldr     r0, [r6, #8]
    ldr     r1, [r6, #16]
    sub     r0, r0, r1
    str     r0, [r4, #V_VN]
    bl      now_ms
    str     r0, [r4, #V_VT]
    mov     r0, r4
    ldr     r1, =PG_VDEL
    mov     r2, #MSG_VDEL
    bl      show_msg
    ldr     r0, [r4, #V_MSG]
    cmp     r0, #MSG_VDEL
    moveq   r0, #1
    beq     9f
    mov     r0, r4
    bl      vq_free
8:  mov     r0, #0
9:  pop     {r4, r5, r6, pc}

@ vq_free(r0 = 菜单视图)：放掉 V_VQ。只改 r0–r3、ip。
vq_free:
    push    {r4, lr}
    mov     r4, r0
    ldr     r0, [r4, #V_VQ]
    mov     r1, #0
    str     r1, [r4, #V_VQ]
    cmp     r0, #0
    ldrne   r3, =OP_DELETE
    blxne   r3
    pop     {r4, pc}

@ void_target(r0 = 胶片号 / 0)：作废后要装的卷 → 选这一卷、上卷（从第 1 张）。
void_target:
    push    {r4, lr}
    mov     r4, r0
    sub     r0, r4, #1
    cmp     r0, #FILMS
    bhs     9f
    bl      cur_film
    cmp     r0, r4
    movne   r0, r4
    blne    select_film
    mov     r0, r4
    bl      roll_start
9:  pop     {r4, pc}

@ void_finish(r0 = 菜单视图)：队列标成做完写回、放掉；装新卷（换卷作废）；页 C01E（N = 发出删除的张数）。
void_finish:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     r5, [r4, #V_VQ]
    mov     r6, #0
    cmp     r5, #0
    beq     1f
    mov     r0, r5
    bl      rec_finish
    ldr     r6, [r5, #12]               @ [3] 作废后要装的卷
    bl      res_get
    cmp     r0, #0
    beq     2f
    ldr     r1, =BASE + (void_path - blob_start)
    mov     r2, r5
    mov     r3, #REC_BYTES
    ldr     ip, =WRITE_LOCKED
    blx     ip
2:  mov     r0, r4
    bl      vq_free
1:  ldr     r0, [r4, #V_VSENT]
    str     r0, [r4, #V_VN]
    str     r6, [r4, #V_VTGT]
    mov     r0, r6
    bl      void_target
    mov     r0, r4
    ldr     r1, =PG_VDONE
    mov     r2, #MSG_VDONE
    bl      show_msg
    pop     {r4, r5, r6, pc}

@ void_resume(r0 = 菜单视图) -> r0 = 1：打开菜单时机内有没删完的队列、卡上标记还对得上 → 接着删（页 C01D）。
@ 标记对不上（换过卡 / 又上了新卷）→ 队列标成做完，不删。
void_resume:
    push    {r4, r5, r6, lr}
    sub     sp, sp, #REC_BYTES + 8
    mov     r4, r0
    bl      page_drop                   @ 读小文件要用原厂小内存池
    add     r0, sp, #8
    ldr     r1, =BASE + (void_path - blob_start)
    mov     r2, #REC_BYTES
    mov     r3, #0
    bl      file_into
    cmp     r0, #0
    beq     8f
    add     r0, sp, #8
    ldr     r1, =VD_MAGIC
    bl      rec_ok
    cmp     r0, #0
    beq     8f
    ldr     r0, [sp, #8 + 16]
    ldr     r1, [sp, #8 + 8]
    cmp     r0, r1
    bhs     8f
    mov     r0, sp
    bl      rid_read
    cmp     r0, #0
    beq     7f
    ldr     r1, [sp, #8 + 4]
    cmp     r0, r1
    bne     7f
    mov     r0, #0
    str     r0, [r4, #V_VSENT]
    ldr     r0, [sp, #8 + 12]
    str     r0, [r4, #V_VTGT]
    mov     r0, r4
    add     r1, sp, #8
    bl      vq_take
    b       9f
7:  add     r0, sp, #8
    bl      rec_finish
    bl      res_get
    cmp     r0, #0
    beq     8f
    ldr     r1, =BASE + (void_path - blob_start)
    add     r2, sp, #8
    mov     r3, #REC_BYTES
    ldr     ip, =WRITE_LOCKED
    blx     ip
8:  mov     r0, #0
9:  add     sp, sp, #REC_BYTES + 8
    pop     {r4, r5, r6, pc}

    .ltorg

@ void_tick()：route_hook 每条路由消息调（界面任务）。菜单开着、在「删除中」→ 原厂空闲就发下一条删除，删完 / 超时 → void_finish。
@ 菜单没开着 → 待写入有编号、拍完和最近一次拍摄文件信息都过了 3 秒 → 写进清单。
void_tick:
    push    {r4, r5, r6, r7, r8, lr}
    bl      find_view
    subs    r4, r0, #0
    beq     50f
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
    beq     50f
    ldr     r0, [r4, #V_MSG]
    cmp     r0, #MSG_VDEL
    bne     9f
    ldr     r5, [r4, #V_VQ]
    cmp     r5, #0
    beq     9f
    bl      mm_get
    subs    r6, r0, #0
    beq     20f
    ldrb    r0, [r6, #4]
    ldr     r1, [r6, #0x10]
    orrs    r0, r0, r1
    beq     10f
    bl      now_ms                      @ 原厂在忙：等；太久 → 停
    ldr     r1, [r4, #V_VT]
    sub     r0, r0, r1
    ldr     r1, =VOID_TMO
    cmp     r0, r1
    blo     9f
    b       20f
10: mov     r0, r5
    bl      rec_next                    @ 下一张（k 已 +1）
    subs    r7, r0, #0
    beq     20f
    bl      res_get
    cmp     r0, #0
    beq     20f
    ldr     r1, =BASE + (void_path - blob_start)
    mov     r2, r5
    mov     r3, #REC_BYTES
    ldr     ip, =WRITE_LOCKED
    blx     ip
    cmp     r0, #0
    beq     20f                         @ 进度写不进去：这一张不发，停
    mov     r0, r7
    bl      del_one
    ldr     r1, [r4, #V_VSENT]
    add     r1, r1, r0
    str     r1, [r4, #V_VSENT]
    bl      now_ms
    str     r0, [r4, #V_VT]
    b       9f
20: mov     r0, r4
    bl      void_finish
    b       9f
50: bl      dg_base
    mov     r4, r0
    ldr     r0, [r4, #DG_E0 * 4]
    ldr     r1, [r4, #DG_E1 * 4]
    orrs    r0, r0, r1
    beq     9f
    bl      now8
    mov     r5, r0
    ldr     r1, [r4, #DG_PEND * 4]
    sub     r0, r5, r1
    ldr     r1, =T8_MASK
    and     r0, r0, r1
    cmp     r0, #FLUSH_WAIT
    blo     9f
    ldr     r1, [r4, #DG_SFID * 4]
    sub     r0, r5, r1
    ubfx    r0, r0, #0, #16
    cmp     r0, #FLUSH_WAIT
    blo     9f
    bl      shots_flush
9:  pop     {r4, r5, r6, r7, r8, pc}

@ mm_get() -> r0 = 原厂 MediaModel / 0（虚表不对也回 0）。只改 r0–r3、ip。
mm_get:
    push    {r4, lr}
    ldr     ip, =UI_ROOT
    blx     ip
    cmp     r0, #0
    beq     9f
    ldr     ip, =MM_GET
    blx     ip
    cmp     r0, #0
    beq     9f
    ldr     r1, [r0]
    ldr     r2, =0x53B4E2B0
    cmp     r1, r2
    movne   r0, #0
9:  pop     {r4, pc}

@ del_one(r0 = 编号) -> r0 = 1 发出去了 / 0。照原厂 RequestDeleteSingle 0x5322FA48：[mm+4] ≠ 0 不发；[mm+6] = 0、[mm+4] = 1、[mm+5] = 1；
@ 请求 [0] = 0 单张、[1] = 目标映射(0)、[2] = 存储、[3] = 0、+4 文件夹号、+8 文件号；发 0x45411004；放句柄（同 0x5322FB50 起）。
del_one:
    push    {r4, r5, r6, r7, r8, lr}
    sub     sp, sp, #16                 @ [sp] 第 5 个参数，[sp + 8] 句柄对
    mov     r4, r0
    bl      mm_get
    subs    r5, r0, #0
    beq     8f
    ldrb    r0, [r5, #4]
    cmp     r0, #0
    bne     8f
    mov     r0, #0
    strb    r0, [r5, #6]
    mov     r0, #1
    strb    r0, [r5, #4]
    strb    r0, [r5, #5]
    mov     r0, #0                      @ 目标 0 = 整个内容（JPEG + RAW 一起）
    ldr     ip, =MM_TGT
    blx     ip
    mov     r6, r0
    ldr     ip, =MM_BUF
    blx     ip
    subs    r7, r0, #0
    beq     7f
    mov     r0, #0
    strb    r0, [r7]
    strb    r0, [r7, #3]
    strb    r6, [r7, #1]
    ubfx    r0, r4, #24, #2
    strb    r0, [r7, #2]
    ubfx    r0, r4, #14, #10
    str     r0, [r7, #4]
    ubfx    r0, r4, #0, #14
    str     r0, [r7, #8]
    ldr     ip, =UI_ROOT
    blx     ip
    ldr     ip, =MM_SVC
    blx     ip
    mov     r1, #0
    str     r1, [sp, #8]
    str     r1, [sp, #12]
    add     r1, sp, #8
    str     r1, [sp]
    ldr     r1, =MSG_DEL
    mov     r2, r7
    mov     r3, #0
    ldr     ip, =MM_SEND
    blx     ip
    ldr     r0, [sp, #12]
    bl      handle_put
    mov     r0, #1
    b       9f
7:  strb    r7, [r5, #4]                @ 拿不到请求缓冲（原厂这里是断言）：恢复空闲、不发
8:  mov     r0, #0
9:  add     sp, sp, #16
    pop     {r4, r5, r6, r7, r8, pc}

@ handle_put(r0 = 句柄 / 0)：引用数 - 1，到 0 就析构（照原厂 0x5322FB50–0x5322FBDC）。
handle_put:
    push    {r4, r5, r6, lr}
    subs    r4, r0, #0
    beq     9f
    add     r5, r4, #8
    ldr     r1, =H_LOCKARG
    ldr     r1, [r1]
    mov     r0, r5
    ldr     ip, =H_LOCK
    blx     ip
    ldr     r3, [r4, #4]
    sub     r3, r3, #1
    str     r3, [r4, #4]
    mov     r6, r3
    mov     r0, r5
    ldr     ip, =H_UNLOCK
    blx     ip
    cmp     r6, #0
    bne     9f
    ldr     r3, [r4]
    mov     r0, r4
    ldr     r3, [r3, #8]
    blx     r3
    ldr     r2, [r4]
    ldr     r1, [r2, #0xC]
    ldr     r3, =H_DTOR_DEF
    cmp     r1, r3
    ldreq   r1, [r2, #4]
    mov     r0, r4
    blx     r1
9:  pop     {r4, r5, r6, pc}

    .ltorg

@ ---------------------------------------------------------------------------- 三、Fn 指引

@ guide_draw(r0 = 视图, r1 = 画布)：原厂 Fn 指引虚表 +0x4C。AWWW 相机开着且上着卷 → 不画（清自己的"要画"标志，同 roll_draw）；否则照原厂。
guide_draw:
    push    {r0, r1, r4, lr}
    mov     r0, #0
    bl      roll_get
    bl      rl_live
    cmp     r0, #0
    pop     {r0, r1, r4, lr}
    ldreq   pc, =GUIDE_DRAW0
    mov     r1, #0
    strb    r1, [r0, #0xA0]
    strb    r1, [r0, #0xA2]
    strb    r1, [r0, #0x40]
    bx      lr

@ ---------------------------------------------------------------------------- 四、片边状态

@ roll_status(r0 = 取景控制器)：refresh_hook 调。片边视图在、离上次读过了 ST_POLL_MS → 读状态，变了就存、标脏。
roll_status:
    push    {r4, r5, r6, lr}
    ldr     ip, =BASE + (roll_vtable - blob_start)
    bl      kind_find
    subs    r4, r0, #0
    beq     9f
    bl      now_ms
    ldr     r1, [r4, #RV_STT]
    sub     r1, r0, r1
    cmp     r1, #ST_POLL_MS
    blo     9f
    str     r0, [r4, #RV_STT]
    bl      st_read
    ldr     r1, [r4, #RV_ST]
    cmp     r0, r1
    beq     9f
    str     r0, [r4, #RV_ST]
    mov     r0, r4
    ldr     r3, =SET_NEEDS_DISPLAY
    blx     r3
9:  pop     {r4, r5, r6, pc}

@ st_read() -> r0 = 电池 | 白平衡码 << 8 | 裁切（0 无 / 1 50mm / 2 71mm）<< 16 | 微距 << 24 | 曝光补偿码（1/3 档 + 16）<< 25（src/roll18.c st_draw）。
st_read:
    push    {r4, r5, r6, lr}
    ldr     r5, =ST_NONE                @ 读不到：电池 0xFF、白平衡 0x80（不在表里；0xFF 是原厂 C1 的码）
    bl      user_rec
    subs    r4, r0, #0
    beq     5f
    ldrb    r0, [r4, #UR_WB]
    bic     r5, r5, #0xFF00
    orr     r5, r5, r0, lsl #8
    ldr     r0, [r4, #UR_CROP]          @ 浮点按位比（正数的位模式和大小同序）：1.1 以下 / 3.0 以上 / 负数 = 不裁
    mov     r1, #0
    ldr     r2, =0x3F8CCCCD
    cmp     r0, r2
    blo     1f
    ldr     r2, =0x40400000
    cmp     r0, r2
    bhs     1f
    mov     r1, #1                      @ 约 1.25 = 50mm
    ldr     r2, =0x3FC00000
    cmp     r0, r2
    movhs   r1, #2                      @ 约 1.78 = 71mm
1:  orr     r5, r5, r1, lsl #16
    ldrb    r0, [r4, #UR_MACRO]
    cmp     r0, #0
    orrne   r5, r5, #0x01000000
    .fpu    vfpv3-d16
    ldr     r0, [r4, #UR_XV]            @ 曝光补偿：EV × 3 就近取整（1/3 档）→ 夹到 -15..15 → +16 → 第 4 字节位 1..5（0 = 没读到、不画）
    vmov    s0, r0
    vmov.f32 s1, #3.0
    vmul.f32 s0, s0, s1
    vcvtr.s32.f32 s0, s0                @ 就近取整（FPSCR 默认舍入）；NaN → 0
    vmov    r0, s0
    cmp     r0, #15
    movgt   r0, #15
    cmn     r0, #15
    mvnlt   r0, #14
    add     r0, r0, #16
    orr     r5, r5, r0, lsl #25
5:  bl      batt_level
    bic     r5, r5, #0xFF
    and     r0, r0, #0xFF
    orr     r0, r5, r0
    pop     {r4, r5, r6, pc}

@ batt_level() -> r0 = 0..3 格 / 4 外接电 / 0xFF 不知道（不画）。同原厂 0x532ABCE0 的分法，但不走它的断言。
batt_level:
    push    {r4, r5, r6, lr}
    ldr     ip, =BAT_OBJ
    blx     ip
    cmp     r0, #0
    beq     8f
    ldr     r4, [r0]
    cmp     r4, #0
    beq     8f
    mov     r0, r4
    ldr     ip, =BAT_ON
    blx     ip
    cmp     r0, #1
    bne     3f
    mov     r0, r4
    ldr     ip, =BAT_LVL
    blx     ip
    cmp     r0, #4
    bhi     8f
    subs    r0, r0, #1                  @ 0、1 → 0 格；2 → 1；3 → 2；4 → 3
    movlt   r0, #0
    b       9f
3:  mov     r0, r4
    ldr     ip, =BAT_EXT
    blx     ip
    cmp     r0, #2
    movls   r0, #4
    bls     9f
8:  mov     r0, #0xFF
9:  pop     {r4, r5, r6, pc}

    .ltorg
shots_path:
    .asciz  "I:\\AWWW\\SHOTS.DAT"
void_path:
    .asciz  "I:\\AWWW\\VOID.DAT"
rid_path:
    .asciz  "C:\\AWWW\\ROLLID.DAT"
    .p2align 2

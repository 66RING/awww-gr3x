@ V21（2026-12-01，机主视频 IMG_5471：上着卷开机还会弹原厂 Fn 快捷说明框）
@ 那个框是取景界面唯一的 ListView（取景视图表 0x53B3023C 第 45 项，6 行 x 40，左边 x = 70），
@ 由 LiveViewController 的"更新视图"表第 45 项负责显示：槽 0x53B2FBA8，原值 0x53172280(r0 控制器, r1 = 45, r2 = 1 显示 / 0 藏)。
@ 原厂每次刷新取景都按表调一遍 1..46 项（分发 0x53173660），所以这里拦：AWWW 相机开着且上着卷 → r2 当 0（原厂自己把框设成不可见），否则原样。
@ V18 的 guide_draw 拦的是 LiveViewOperationGuideView（第 38、41 项，500 x 40 单行提示），不是这个框。
    .equ FNLIST0,       0x53172280      @ 原厂：取景更新视图第 45 项（Fn 快捷说明框）

    .global fnlist_upd
fnlist_upd:
    cmp     r2, #0
    beq     1f
    push    {r0, r1, r2, lr}
    mov     r0, #0                      @ 画面路径：不读文件
    bl      roll_get
    bl      rl_live
    cmp     r0, #0
    pop     {r0, r1, r2, lr}
    movne   r2, #0
1:  ldr     pc, =FNLIST0
    .ltorg

@ V12 一卷 36 张的常量（src/v13_roll.s 的说明）。v13_film.s 开头 .include，前面的代码也要用。
    .equ RL_FLAGS,      0x85
    .equ RL_FILM,       0x86
    .equ RL_COUNT,      0x87
    .equ RL_SEQ,        0x8B
    .equ RL_MAGIC_OFF,  0x8E
    .equ RL_SUM_OFF,    0x8F
    .equ RL_MAGIC,      0xC6
    .equ RL_SALT,       0x5D
    .equ RF_SW,         0x01
    .equ RF_LD,         0x02
    .equ RF_WAIT,       0x04
    .equ RF_DSAVED,     0x08
    .equ RF_DMODE,      0x30
    .equ RF_DPEND,      0x40
    .equ RF_FDIRTY,     0x80
    .equ RF_KEEP,       RF_DSAVED | RF_DMODE    @ 上卷 / 关开关时留下的标志
    .equ RL_MIR,        0x74            @ AW_RAM：镜像状态字
    .equ RL_MCHK,       0x78            @ AW_RAM：= RL_MIR ^ RL_MMAGIC
    .equ RL_DUP,        0x7C            @ AW_RAM：计数去重字（src/roll13.c roll_shot）
    .equ RL_MMAGIC,     0x4157364C
    .equ RLF_MAGIC,     0x36334C52      @ ROLL.DAT 第二个字 = 状态字 ^ 这个
    .equ RL_FULL,       36
    .equ DISP_OFF,      0x912           @ 主记录：取景 DISP 档（0..3；原厂取值 0x53246318、设值 0x53243550）
    .equ DISP_VIEW,     2               @ "只看取景"档
    .equ EAT_ADJ,       0xE9            @ EAT_OFF：过片吃掉 ADJ 右拨以后，随后的 0x11 / 0x12 也吃掉
    .equ ACT_ADJ_R2,    0x11
    .equ ACT_ADJ_R3,    0x12
    .equ RV_DREW,       0xF0            @ 片边视图对象：上次画了片边（擦用）
    .equ RV_BOOT,       0xF4            @ 1 = 开机后不久建的、建的时候已经上着卷（还没画过）；2 = "继续拍摄"显示中；0 = 不显示
    .equ RV_T0,         0xF8            @ 第一次画的时刻（RV_BOOT = 2 时有效）
    .equ ROLL_SIZE,     0x140           @ 片边视图对象（GroupView 0xF0 + 上面三个 + 曝光读数）
    .equ RV_EXP,        0x100           @ 曝光读数块（EXPO_LEN 字节）：快门 / 光圈 / ISO 三个 8 字节串（0 结尾；空 = 那栏不画）
                                        @   + 档位码（+24：0 P / 1 Tv / 2 Av / 3 M / 0xFF 不画）+ 自动 ISO（+25）。和 roll13.c expo_draw 同格式
    .equ EXPO_LEN,      26
    .equ RV_EKEY,       0x120           @ 上次看到的原始值：快门 / 光圈 / ISO 三个浮点 + 标志字（+12：隐藏 / A / B / 档位原值）+ 有效（+16 = 1）
    .equ UR_EXPMODE,    0x142           @ 主记录 +0x142 = 原厂 StillExposureMode（取值 0x53244050；0 P / 1 Tv / 2 Av / 5 M，原厂 0x53352724 按此打印）
    @ 曝光读数（计划 22.9）：取景控制器虚表里"拍摄信息更新"那一格换成 exp_hook；数据 = 原厂取景模型快照
    .equ LV_UPDATE,     0x5317681C      @ 原厂：[控制器 +0x2D8] 有更新 → 刷新快照（0x532A4DAC）、更新原厂取景文字
    .equ LV_UPD_SLOT,   0x53B2FA14      @ 它在取景控制器虚表里的那一格（下一格 0x5316D0F0 = V10 的刷新挂点）
    .equ EXP_DATA,      0x55066B18      @ [控制器 +0x4E8] = 取景模型 0x55066B08 + 0x10
    .equ ED_TV,         0x4EC           @ 快门（浮点）→ 0x532AAE20
    .equ ED_AV,         0x4F0           @ 光圈（浮点）→ 0x532AB0DC
    .equ ED_ISO,        0x4F4           @ ISO（浮点）→ 0x532AB430
    .equ ED_HIDE,       0x940           @ 字节：≠ 0 时原厂三项都不显示（格式化成空）
    .equ ED_ISOA,       0x10E           @ 字节：ISO 格式化参数（原厂 0x53173CD4）
    .equ ED_ISOB,       0xCE8           @ 字节：ISO 格式化参数（栈上传）
    .equ FMT_TV,        0x532AAE20
    .equ FMT_AV,        0x532AB0DC
    .equ FMT_ISO,       0x532AB430
    .equ UI_ROOT,       0x5320AD88
    .equ FMT_OBJ,       0x5320B67C
    .equ TOAST_MS,      1500
    .equ BOOT_TOAST_MS, 20000           @ 开机后这么久以内建的片边视图才算"开机续拍"
    .equ V_MSG,         0x118           @ 菜单视图：1 = 换卷提示页、2 = 关开关确认页（清零区 V_FREE 里）
    .equ MSG_FILM,      ('M' | ('0' << 8) | ('1' << 16) | ('A' << 24))
    .equ MSG_OFF,       ('C' | ('0' << 8) | ('1' << 16) | ('C' << 24))   @ V12 定稿：AWWW相机页的关开关确认 C01C

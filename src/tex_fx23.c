/* V23（机主 2026-12-04："照片开了画幅只是加黑边，不是真的裁切"；12-04 看过对照图 work/v23/画幅真裁切对照.jpg："可以，就这样"）：
 * tex_fx22.c 复制来，加"真裁切"——只裁主图，不搬像素：
 *   · 主图（配置 +0x3C）的有效画面改成 16 对齐的裁切框（crop_rect：宽 / 高取最接近的 16 的倍数，横向起点 16 对齐、纵向起点偶数；
 *     6000x4000 时 2.35:1 = 6000x2560、1:1 = 4000x4000、4:5 = 3200x4000，同 reports/texture-research.md §4 的表），
 *     黑边、红晕、HDF、暗角、时间戳、颗粒都按这个框做（黑边照画：万一编码器不认改过的描述符，出来的还是 V22 那样带黑边的图）；
 *   · 处理完把主图描述符的 Y / CbCr 起点挪到框的左上角、宽高改成框的宽高（行宽不变），编码器就只编这一块；
 *     原来的宽高、画幅记在 job->crop_orig / crop_wh，src/v23_film.s 编码完调 tex_uncrop 把描述符改回去，并给 Exif 宽高用；
 *   · 其他图（+0x40/+0x44/+0x48：机内回放用的 720x480 预览等）不裁，照旧画黑边（框用原来 2 对齐的 active_rect）——
 *     相机回放看到的和 V22 一样，主图文件是真画幅。
 * 主图的框从 2 对齐改成 16 对齐，所以画幅开着时主图的效果区域和 V22 差几行（2.35:1：2552 → 2560 行）；画幅 3:2（不裁）时和 V22 逐字节相同。
 * 以下是 tex_fx22.c 的说明。 */
/* V22（机主 2026-12-01：800T 灯过曝也没有红晕）：tex_fx20.c 复制来，只改一处——CineStill 800T 用自己的高光门槛表 T_HALO8。
 * 原因：800T 的胶片曲线把纯白压到 Y ≈ 232，原门槛表 T_HALO 在 Y ≤ 232 都是 0，800T 下红晕从来没触发过（reports/v22-halo.md）。
 * T_HALO8 = 原门槛整体往下平移 21（离白点的距离和 400D 一样：400D 白点 ≈ 253、门槛 232..250；800T 白点 ≈ 232、门槛 211..229），
 * 强度曲线、半径、颜色都不变；400D 和其他卷出图和 V21 逐字节相同。表放在 V20 表里 T_GLUT 前那段补零的空隙（0x13B00）。
 * 以下是 tex_fx20.c 原来的说明。 */
/* V20（在 src/tex_fx19.c 上改，V19 那份不动；参考模型仍是 tools/tex_model19.py，出图逐字节不变）：只省计算量
 *   （V19 真机：时间戳开着连拍约 12 张过热；reports/v19-plan.md 第 6、7 节）：
 *   · 时间戳：离字形上下超过 ecut 的地方 run_e 直接判"不在笔画里"（距离下界 ≥ ecut，结果相同）；光晕格子的取样位置
 *     逐列累加代替每像素两次除法；只有光晕、而且光晕弱到三个通道的曝光增量都是 0 的像素直接跳过（写回的值本来就不变）；
 *   · 颗粒：内层一次 4 个像素（同一公式），少循环开销；主图（a256 = 256）直接查颗粒结果表 T_GLUT（tools/tex_model20.py，
 *     表里每一项就是同一公式在 a256 = 256 时算出来的数；表 src/tex_tables20.bin = V19 的表 + 这 3 x 64KB）；
 *   · 画幅黑边：按 4 字节填。
 * 以下是 V19 的说明。
 * V19（在 src/tex_fx11.c 上改，V11 那份不动；参考模型 tools/tex_model19.py）：只换时间戳——胶片机日期背（机主 2026-12-01 定稿），
 *   见下面「时间戳（V19）」一节；光晕格子放在工作区末尾新加的 16KB（STG_OFF），WORK_LEN 跟着加大。其余效果一个字节不变。
 * 以下是 V11 的说明。
 *   V11（在 src/tex_fx10.c 上改，V10 那份不动；参考模型 tools/tex_model11.py，reports/v11-plan.md 第 6–8 节）：
 *   · 时间戳照机主给的真胶片参考图复刻：不再跟相机方向转（job->dir 不用了），固定印在有效画面（裁切后）右下角；
 *     字高 = 有效画面短边 2.5%，末位右边离右边 18.7%、字底离下边 9.0%；直立七段数码（计算器那种：段两头尖、段间留缝）、
 *     月日时补零、前面两小竖；颜色 (224,152,75)、字芯 (240,189,97)，计算器屏幕那样的辉光；
 *   · 暗角（job->vig 0..3）：按有效画面算、四角一样暗，增益表在 T_VIG（按 r² 取）；中心不变的部分整段跳过。
 *     顺序：画幅 → 红晕 → HDF → 暗角 → 时间戳 → 颗粒。
 * 以下是 V10 的说明。
 * V10（在 src/tex_fx9.c 上改）：主图地址 / 行宽只要求偶数（机内 1:1、裁切变焦时 V9 判 E4）；颗粒表换成 V10 的。
 * 以下是 V9 的说明。
 * V9 质感出图的计算部分（颗粒、HDF 柔光、时间戳、画幅黑边、800T / 400D 高光红晕）。V8 的 src/tex_fx.c 上改：
 *   · 同一张图不重复处理：主图尺寸 + 64 个抽样像素的指纹，2 秒内和上次处理完的指纹相同 → 整张不动（E6）。
 *     RAW+JPEG 时同一块图会被编码两次，V8 两次都处理，颗粒和时间戳辉光叠了两层；
 *   · 时间戳按相机方向（job->dir，原厂 0x53547FF4）放：竖拍时也落在"转正以后"的右下角，字是正的；
 *   · CineStill 800T / 400D（job->film = 10 / 36）：高光红晕（halo）——接近过曝的亮点周围一圈偏红的光；
 *   · 颗粒、HDF 参数在 tools/tex_model9.py（表里），这里的 HDF 强度 / 半径也跟着改。
 *
 * 由 tools/build_tex.py 用 Xcode clang 编成 ARM 汇编（-mcpu=cortex-a7 -marm -mfloat-abi=soft -O2，只用整数寄存器，
 * 不碰 VFP / NEON），并进 src/v9_film.s。这里不调用任何原厂函数；刷缓存走 job->flush（汇编 tex_flush → 原厂
 * DataCacheFlushAddr，写回 + 作废）。所有算法和 tools/tex_model9.py 逐位一致（仿真 tools/emu_v9.py 逐字节对照）。
 *
 * 调用：src/v9_film.s 的 jpeg_tex 在 JpegEncodeMacroProcess::Execute 发编码请求前（0x535048E4）填好 job，调 tex_run。
 * 安全检查（任何一条不满足就整张不动）：
 *   · 配置、拍摄属性、描述符、像素平面都在 0x55000000 以上，且一级页表里每个 1MB 段都是可写的段映射；
 *   · 编码请求（配置 +0x38）+0xC ≠ 0、输出结构（配置 +0x4C）+0x10 = 1（Execute 把请求的这个字节原样交给编码器；
 *     GRLife 在同一挂点也只在这两个条件下处理，它在真机上能出效果，这里只参考这个结论，含义没逐一查清）——
 *     不满足的编码一律不动，尽量避免同一块图被处理两遍；
 *   · 拍摄属性里"回放编辑"标志全是 0（+0xAD9、+0xAE4..+0xAEE、+0xB40；原厂 Exif 也用这组标志区分拍摄和回放里的
 *     RAW 显影 / 调整 / 旋转等，见 PlaybackEditProcess::EditShootingInfoImagingInfo）——回放里重新编码的图不叠第二次；
 *   · 主图描述符：格式 1（4:2:2）或 2（4:2:0）、宽高 640..8192 且为偶数、行宽 ≥ 宽且为偶数、Y / CbCr 地址为偶数（V10）、
 *     两个平面不重叠；其他图（+0x40/+0x44/+0x48）还要和主图同比例（误差 1%）、宽 ≥ 320、和已处理的图都不重叠。
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

#define L1_TABLE 0x53004000u
#define RAM_LO 0x55000000u
#define RAM_HI 0x80000000u

#define T_TILE 0
#define T_K 65536
#define T_H (65536 + 1536)
#define T_LIFT (65536 + 2304)
#define T_HALO (65536 + 3072)   /* 红晕高光映射 256 u8 */
#define T_HALO8 0x13B00u        /* V22：800T 的高光门槛表 256 u8（tools/tex_model22.py） */
#define T_HALOW (65536 + 3328)  /* 红晕强度曲线 256 u8（按"周围比自己亮多少"取） */
#define T_PAR (65536 + 3584)    /* u16 x 16：见 P_* */
#define T_VIG (65536 + 3584 + 32) /* V11：暗角增益 3 档 x 1024 u16（/256），按 q = r²（0..1023）取 */
#define P_HDF_S 0               /* HDF 晕光强度 /256，3 档 */
#define P_HDF_SIG 3             /* HDF 晕开半径（σ，有效画面长边的万分之几），3 档 */
#define P_HALO_SIG 6            /* 红晕半径 */
#define P_HALO_YL 7             /* 红晕加亮 /256 */
#define P_HALO_CB 8             /* 红晕颜色 Cb、Cr */
#define P_HALO_CR 9

#define HDF_LEN 98304u            /* HDF / 红晕用的部分（格子图容量和 V11 之前一样，出图不变） */
#define MAP_CAP (HDF_LEN - 4096u)
#define ACC_OFF (HDF_LEN - 4096u)  /* u16 x 1024：格子图一行的累加 */
#define LINE_OFF (HDF_LEN - 2048u) /* u8 x 2048：模糊用的一行 / 一列 */
#define COLQ_OFF HDF_LEN           /* V11：暗角横向表 u16 x 4096（合成一遍时 HDF 的格子图还在用，所以单放） */
#define COLQ_LEN 8192u
#define KA_OFF (HDF_LEN + COLQ_LEN) /* V11：颗粒 s32 x 256 = 曲线 K[v] * 强度 a256（每像素少一次乘法） */
#define KA_LEN 1024u
#define GX_OFF (KA_OFF + KA_LEN)   /* V11：暗角增益 u16 x 2048（1023 以后都是最后一格），查表前不用再夹到 1023 */
#define GX_LEN 4096u
#define STG_OFF (HDF_LEN + COLQ_LEN + KA_LEN + GX_LEN)  /* V19：时间戳光晕格子 u16 x 4096 x 2 */
#define STG_LEN 16384u
#define WORK_LEN (STG_OFF + STG_LEN)

typedef struct job {
    u32 cfg;                         /* +0x00 JpegEncodeMacroProcessConfig */
    u32 grain, hdf, stamp, aspect;   /* +0x04 档位（tex_get 0..3） */
    u32 year, mon, day, hour, min;   /* +0x14 本地时间（原厂 0x536B6510） */
    u32 sec, ms;                     /* +0x28 */
    const u8 *tab;                   /* +0x30 src/tex_tables.bin */
    u8 *work;                        /* +0x34 HDF 工作区（WORK_LEN 字节，没有 = 0） */
    void (*flush)(void *, u32);      /* +0x38 */
    u32 result;                      /* +0x3C 低 8 位：A0 处理了（A1 = 有 HDF 工作区）；E1..E6 跳过的原因；8..15 位：处理了几张 */
    u32 desc[6];                     /* +0x40 主图描述符 +0..+0x14（诊断） */
    u32 dir;                         /* +0x58 相机方向 0..5（0xFF = 没取） */
    u32 now;                         /* +0x5C 毫秒时钟低 32 位 */
    u32 *e6;                         /* +0x60 AW_RAM 里 4 个字：校验、尺寸、指纹、时刻 */
    u32 film;                        /* +0x64 当前胶片号 */
    u32 vig;                         /* +0x68 V11：暗角档位 0..3 */
    u32 crop_wh;                     /* +0x6C V23：主图裁成的宽 | 高 << 16（0 = 没裁） */
    u32 crop_orig;                   /* +0x70 V23：主图原来的宽 | 高 << 16 */
} job_t;

_Static_assert(__builtin_offsetof(job_t, grain) == 0x04, "job");
_Static_assert(__builtin_offsetof(job_t, year) == 0x14, "job");
_Static_assert(__builtin_offsetof(job_t, tab) == 0x30, "job");
_Static_assert(__builtin_offsetof(job_t, result) == 0x3C, "job");
_Static_assert(__builtin_offsetof(job_t, dir) == 0x58, "job");
_Static_assert(__builtin_offsetof(job_t, film) == 0x64, "job");
_Static_assert(__builtin_offsetof(job_t, vig) == 0x68, "job");
_Static_assert(__builtin_offsetof(job_t, crop_wh) == 0x6C, "job");
_Static_assert(sizeof(job_t) == 0x74, "job");

#define E6_MAGIC 0x4157E609u
#define E6_MS 2000u
#define FILM_HALO_A 10u   /* CineStill 800T */
#define FILM_HALO_B 36u   /* CineStill 400D */

typedef struct {
    u8 *y, *c;
    u32 w, h, s, fmt;
} img_t;

/* ------------------------------------------------------------------ 检查 */
static int ram_ok(u32 a, u32 len)
{
    if (a < RAM_LO || len == 0 || a + len < a || a + len > RAM_HI)
        return 0;
    for (u32 m = a >> 20; m <= (a + len - 1) >> 20; m++) {
        u32 e = *(const u32 *)(L1_TABLE + (m << 2));
        if ((e & 3) != 2 || ((e >> 10) & 3) == 0 || (e & 0x8000))
            return 0;
    }
    return 1;
}

static u32 ylen(const img_t *m) { return m->s * (m->h - 1) + m->w; }
static u32 clen(const img_t *m) { return m->s * ((m->fmt == 1 ? m->h : m->h / 2) - 1) + m->w; }

static int overlap(u32 a, u32 al, u32 b, u32 bl) { return a < b + bl && b < a + al; }

static int img_overlap(const img_t *p, const img_t *q)
{
    u32 py = (u32)p->y, pc = (u32)p->c, qy = (u32)q->y, qc = (u32)q->c;
    return overlap(py, ylen(p), qy, ylen(q)) || overlap(py, ylen(p), qc, clen(q)) ||
           overlap(pc, clen(p), qy, ylen(q)) || overlap(pc, clen(p), qc, clen(q));
}

static int desc_ok(u32 d, img_t *m, u32 minw, u32 minh)
{
    if ((d & 3) || !ram_ok(d, 0x18))
        return 0;
    u32 fmt = *(const u8 *)d;
    u32 y = *(const u32 *)(d + 4), c = *(const u32 *)(d + 8);
    u32 w = *(const u16 *)(d + 0x10), h = *(const u16 *)(d + 0x12), s = *(const u16 *)(d + 0x14);
    if (fmt != 1 && fmt != 2)
        return 0;
    if (w < minw || h < minh || w > 8192 || h > 8192 || ((w | h) & 1))
        return 0;
    if (s < w || s > 8192 || (s & 1) || ((y | c) & 1))    /* V10：1:1 / 裁切变焦时主图是整幅中间的一块，只要求偶数 */
        return 0;
    m->y = (u8 *)y;
    m->c = (u8 *)c;
    m->w = w;
    m->h = h;
    m->s = s;
    m->fmt = fmt;
    if (!ram_ok(y, ylen(m)) || !ram_ok(c, clen(m)) || overlap(y, ylen(m), c, clen(m)))
        return 0;
    return 1;
}

/* ------------------------------------------------------------------ 小工具 */
static u32 mix(u32 h)
{
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    h *= 0x297A2D39u;
    h ^= h >> 15;
    return h;
}

static u32 isqrt(u32 v)
{
    u32 r = 0, b = 1u << 30;
    while (b > v)
        b >>= 2;
    while (b) {
        if (v >= r + b) {
            v -= r + b;
            r = (r >> 1) + b;
        } else {
            r >>= 1;
        }
        b >>= 2;
    }
    return r;
}

/* V20：先逐字节到 4 字节对齐，中间按字（一次 16 字节）填，尾巴逐字节——写出来的字节和 V19 一样 */
static void fill(u8 *p, u32 v, u32 n)
{
    while (n && ((u32)p & 3)) {
        *p++ = (u8)v;
        n--;
    }
    u32 w = (v & 255) * 0x01010101u, *q = (u32 *)p;
    for (; n >= 16; n -= 16, q += 4) {
        q[0] = w;
        q[1] = w;
        q[2] = w;
        q[3] = w;
    }
    for (; n >= 4; n -= 4)
        *q++ = w;
    p = (u8 *)q;
    while (n--)
        *p++ = (u8)v;
}

/* ------------------------------------------------------------------ 画幅 */
static void active_rect(u32 w, u32 h, u32 a, u32 *x0, u32 *y0, u32 *aw, u32 *ah)
{
    static const u8 AR[8][2] = {{3, 2}, {4, 3}, {1, 1}, {47, 20}, {16, 9}, {4, 5}, {6, 7}, {65, 24}};
    *x0 = 0;
    *y0 = 0;
    *aw = w;
    *ah = h;
    if (a == 0 || a > 7)
        return;
    u32 rn = AR[a][0], rd = AR[a][1];
    if (w * rd > h * rn) {
        u32 nw = ((h * rn * 2 + rd) / (2 * rd)) & ~1u;
        if (nw < w) {
            *aw = nw;
            *x0 = ((w - nw) / 2) & ~1u;
        }
    } else {
        u32 nh = ((w * rd * 2 + rn) / (2 * rn)) & ~1u;
        if (nh < h) {
            *ah = nh;
            *y0 = ((h - nh) / 2) & ~1u;
        }
    }
}

/* V23 真裁切的框：比例同 active_rect；宽或高取最接近的 16 的倍数，横向起点 16 对齐（主图 Y 起点挪 x0 字节），纵向起点偶数（4:2:0 的 CbCr 半行）。
 * 不比原图小 = 不裁（返回 0）。 */
u32 crop_rect(u32 w, u32 h, u32 a, u32 *x0, u32 *y0, u32 *aw, u32 *ah)
{
    static const u8 AR[8][2] = {{3, 2}, {4, 3}, {1, 1}, {47, 20}, {16, 9}, {4, 5}, {6, 7}, {65, 24}};
    *x0 = 0;
    *y0 = 0;
    *aw = w;
    *ah = h;
    if (a == 0 || a > 7 || w > 8192 || h > 8192)
        return 0;
    u32 rn = AR[a][0], rd = AR[a][1];
    if (w * rd > h * rn) {
        u32 nw = (h * rn + rd * 8) / (rd * 16) * 16;
        if (nw == 0 || nw >= w)
            return 0;
        *aw = nw;
        *x0 = ((w - nw) / 2) & ~15u;
    } else {
        u32 nh = (w * rd + rn * 8) / (rn * 16) * 16;
        if (nh == 0 || nh >= h)
            return 0;
        *ah = nh;
        *y0 = ((h - nh) / 2) & ~1u;
    }
    return 1;
}

/* V23：src/v23_film.s 用。原来 w x h、画幅 a → 裁后的宽 | 高 << 16（不裁 = 0）。 */
u32 tex_crop_wh(u32 w, u32 h, u32 a)
{
    u32 x0, y0, aw, ah;
    return crop_rect(w, h, a, &x0, &y0, &aw, &ah) ? aw | (ah << 16) : 0;
}

/* V23：编码完把主图描述符改回去（src/v23_film.s 在 JpegEncodeMacroProcess::Execute 结尾调）。
 * 描述符现在的宽高正好是"原来 w x h、画幅 a"的裁切框才改：Y / CbCr 起点挪回、宽高改回。改了返回 1。 */
u32 tex_uncrop(u32 md, u32 w, u32 h, u32 a)
{
    u32 x0, y0, aw, ah;
    if ((md & 3) || !ram_ok(md, 0x18) || !crop_rect(w, h, a, &x0, &y0, &aw, &ah))
        return 0;
    u32 fmt = *(const u8 *)md;
    u16 *wh = (u16 *)(md + 0x10);
    if ((fmt != 1 && fmt != 2) || wh[0] != aw || wh[1] != ah)
        return 0;
    u32 s = wh[2];
    u32 *yc = (u32 *)(md + 4);
    yc[0] -= y0 * s + x0;
    yc[1] -= (fmt == 1 ? y0 : y0 / 2) * s + x0;
    wh[0] = (u16)w;
    wh[1] = (u16)h;
    return 1;
}

/* V23 Exif 宽高 / 编码完改回描述符用的短时记录：放在 AW_RAM 的两个诊断字里（第 0、14 个；V19 起诊断不再显示，src/v23_film.s 不再写这两个）。
 * A = 原宽 | 原高 << 14 | 画幅 << 28 | 1 << 31；B = 时刻（毫秒，低 8 位换成校验）。CR_MS 内有效。jpeg_tex 每次进来先清掉，
 * 这一张真裁了才写——所以记录永远说的是"最近一次 JPEG 编码"。 */
#define CR_A 0
#define CR_B 14
#define CR_MS 30000u

static u32 cr_chk(u32 a, u32 t) { return ((a ^ (t & ~0xFFu)) * 0x9E3779B1u) >> 24; }

void tex_cr_clear(u32 *dg)
{
    dg[CR_A] = 0;
    dg[CR_B] = 0;
}

void tex_cr_put(u32 *dg, u32 orig, u32 a, u32 now)
{
    u32 w = orig & 0xFFFF, h = orig >> 16;
    if (w >= 16384 || h >= 16384 || a > 7)
        return;
    u32 A = w | (h << 14) | (a << 28) | 0x80000000u;
    dg[CR_A] = A;
    dg[CR_B] = (now & ~0xFFu) | cr_chk(A, now);
}

/* 有效 → 1，填 w、h、a */
static int cr_get(const u32 *dg, u32 now, u32 *w, u32 *h, u32 *a)
{
    u32 A = dg[CR_A], B = dg[CR_B];
    if (!(A & 0x80000000u) || (B & 0xFF) != cr_chk(A, B) || now - (B & ~0xFFu) > CR_MS)
        return 0;
    *w = A & 0x3FFF;
    *h = (A >> 14) & 0x3FFF;
    *a = (A >> 28) & 7;
    return 1;
}

/* Exif 0xA002（which = 0）/ 0xA003（which = 1）取值：记录有效、值正好是原宽 / 原高 → 换成裁后的。否则原样。 */
u32 tex_exif_fix(const u32 *dg, u32 now, u32 v, u32 which)
{
    u32 w, h, a;
    if (!cr_get(dg, now, &w, &h, &a))
        return v;
    u32 c = tex_crop_wh(w, h, a);
    if (!c)
        return v;
    if (which == 0)
        return v == w ? (c & 0xFFFF) : v;
    return v == h ? (c >> 16) : v;
}

/* Execute 结尾：记录有效 → 主图描述符改回原样（tex_uncrop 只在宽高正好是裁切框时才动）。 */
u32 tex_post(const u32 *dg, u32 now, u32 md)
{
    u32 w, h, a;
    if (!cr_get(dg, now, &w, &h, &a))
        return 0;
    return tex_uncrop(md, w, h, a);
}

static void bars(const img_t *m, u32 x0, u32 y0, u32 aw, u32 ah)
{
    for (u32 y = 0; y < m->h; y++) {
        u8 *r = m->y + y * m->s;
        if (y < y0 || y >= y0 + ah) {
            fill(r, 0, m->w);
        } else {
            fill(r, 0, x0);
            fill(r + x0 + aw, 0, m->w - x0 - aw);
        }
    }
    u32 ch = m->fmt == 1 ? m->h : m->h / 2;
    for (u32 y = 0; y < ch; y++) {
        u32 yy = m->fmt == 1 ? y : 2 * y;
        u8 *r = m->c + y * m->s;
        if (yy < y0 || yy >= y0 + ah) {
            fill(r, 128, m->w);
        } else {
            fill(r, 128, x0);
            fill(r + x0 + aw, 128, m->w - x0 - aw);
        }
    }
}

/* ------------------------------------------------------------------ 颗粒 */
/* 颗粒：有效画面里第 yr 行（相对 y0）、横向 [xa, xb)（相对 x0）。瓦片按 128x128 块错位（每块一个随机偏移），
 * 和 V11 之前整块整块地做逐字节相同，只是改成按行、可以只做一段（时间戳那一块晚一点再做）。 */
typedef struct {
    const s8 *tile;
    const s32 *KA;                   /* KA[v] = K[v] * a256（|t·K·a256| < 2^30，先乘哪个结果都一样） */
    u32 seed;
    const u8 *L;                     /* V20：主图的颗粒结果表（这一档）；0 = 照公式算 */
} grain_t;

/* V20：同一公式，一次 4 个像素 */
#define GPX(i)                                                    \
    do {                                                          \
        s32 v = r[x + (i)];                                       \
        v += (t[x + (i)] * KA[v] + (1 << 19)) >> 20;              \
        r[x + (i)] = (u8)(v < 0 ? 0 : v > 255 ? 255 : v);         \
    } while (0)
static inline __attribute__((always_inline)) void grain_run(u8 *r, const s8 *t, const s32 *KA, u32 x, u32 e)
{
    for (; x + 4 <= e; x += 4) {
        GPX(0);
        GPX(1);
        GPX(2);
        GPX(3);
    }
    for (; x < e; x++)
        GPX(0);
}

/* V20：查表版，L[(u8)t << 8 | v] = 上面 GPX 算出来的值 */
#define GPL(i) r[x + (i)] = L[((u32)(u8)t[x + (i)] << 8) | r[x + (i)]]
static inline __attribute__((always_inline)) void grain_lut(u8 *r, const s8 *t, const u8 *L, u32 x, u32 e)
{
    for (; x + 4 <= e; x += 4) {
        GPL(0);
        GPL(1);
        GPL(2);
        GPL(3);
    }
    for (; x < e; x++)
        GPL(0);
}

static void grain_span(const grain_t *gt, u8 *r, u32 yr, u32 xa, u32 xb)
{
    u32 by = yr & ~127u;
    const s32 *KA = gt->KA;
    for (u32 bx = xa & ~127u; bx < xb; bx += 128) {
        u32 h = mix(gt->seed ^ ((bx >> 7) * 0x9E3779B1u) ^ ((by >> 7) * 0x85EBCA77u));
        u32 ox = h & 255, oy = (h >> 8) & 255;
        u32 s = bx > xa ? bx : xa, e = bx + 128 < xb ? bx + 128 : xb;
        const s8 *t = gt->tile + (((yr + oy) & 255) << 8);
        /* 瓦片横向下标 (x + ox) & 255：一块 128 宽最多回绕一次，拆成两段，每段里是连续的 */
        u32 s0 = (s + ox) & 255, xm = s + (256 - s0) < e ? s + (256 - s0) : e;
        const s8 *ta = t + s0 - s, *tb = t + s0 - s - 256;
        if (gt->L) {
            grain_lut(r, ta, gt->L, s, xm);
            grain_lut(r, tb, gt->L, xm, e);
        } else {
            grain_run(r, ta, KA, s, xm);
            grain_run(r, tb, KA, xm, e);
        }
    }
}

/* ------------------------------------------------------------------ HDF 柔光 */
static u32 hdf_cell(u32 aw, u32 ah, u32 *mw, u32 *mh)
{
    for (u32 c = 2; c <= 64; c++) {
        u32 w = (aw + c - 1) / c, h = (ah + c - 1) / c;
        if (w * h <= MAP_CAP && w <= 1024 && h <= 2048) {
            *mw = w;
            *mh = h;
            return c;
        }
    }
    return 0;
}

static u32 hdf_radius(u32 sig, u32 longside, u32 c)
{
    u32 s16 = (sig * longside * 16) / (10000 * c);
    u32 v = s16 * s16, best = 1, bd = 0xFFFFFFFFu;
    for (u32 r = 1; r <= 64; r++) {
        u32 t = 256 * r * (r + 1), d = t > v ? t - v : v - t;
        if (d < bd) {
            bd = d;
            best = r;
        }
    }
    return best;
}

/* v[i*step], i < n：零延拓、窗口 2r+1 的盒式平均（就地） */
static void box(u8 *v, u32 n, u32 step, u32 r, u8 *tmp)
{
    u32 win = 2 * r + 1, half = win / 2, s = 0;
    for (u32 i = 0; i < n; i++)
        tmp[i] = v[i * step];
    for (u32 i = 0; i <= r && i < n; i++)
        s += tmp[i];
    for (u32 i = 0; i < n; i++) {
        v[i * step] = (u8)((s + half) / win);
        if (i + r + 1 < n)
            s += tmp[i + r + 1];
        if (i >= r)
            s -= tmp[i - r];
    }
}

/* 高光格子图：每格隔行隔列取样 Htab[Y]，平均 → M（mw x mh）；再三遍横向 + 三遍纵向盒式模糊（近似高斯，半径 r 格） */
static void hl_map(const img_t *m, const u8 *Htab, u32 x0, u32 y0, u32 aw, u32 ah, u32 c, u32 mw, u32 mh, u32 r,
                   u8 *M, u16 *acc, u8 *line)
{
    for (u32 my = 0; my < mh; my++) {
        u32 ys = my * c, ye = ys + c < ah ? ys + c : ah;
        for (u32 i = 0; i < mw; i++)
            acc[i] = 0;
        for (u32 y = ys; y < ye; y += 2) {
            const u8 *rw = m->y + (y0 + y) * m->s + x0;
            for (u32 i = 0; i < mw; i++) {
                u32 xs = i * c, xe = xs + c < aw ? xs + c : aw, s = 0;
                for (u32 x = xs; x < xe; x += 2)
                    s += Htab[rw[x]];
                acc[i] = (u16)(acc[i] + s);
            }
        }
        u32 ny = (ye - ys + 1) / 2;
        for (u32 i = 0; i < mw; i++) {
            u32 xs = i * c, xe = xs + c < aw ? xs + c : aw, n = ((xe - xs + 1) / 2) * ny;
            M[my * mw + i] = (u8)((acc[i] + n / 2) / n);
        }
    }
    for (u32 p = 0; p < 3; p++)
        for (u32 my = 0; my < mh; my++)
            box(M + my * mw, mw, 1, r, line);
    for (u32 p = 0; p < 3; p++)
        for (u32 i = 0; i < mw; i++)
            box(M + i, mh, mw, r, line);
}

/* 第 y 行（有效画面里）的纵向插值：V[i] = 两行格子值按 fy 混合（/256），再乘强度 s256 / 256（红晕传 256 = 不变）；
 * 返回 V 里有没有非 0。V11 提速：HDF 的强度在这里每格乘一次，不再每个像素乘 */
static u32 map_row(const u8 *M, u32 mw, u32 mh, u32 c, u32 den, const u8 *fxt, u32 y, u16 *V, u32 s256)
{
    s32 num = 2 * (s32)y + 1 - (s32)c;
    u32 j0 = 0, fy = 0;
    if (num > 0) {
        j0 = (u32)num / den;
        fy = fxt[(u32)num % den];
    }
    if (j0 >= mh - 1) {
        j0 = mh - 1;
        fy = 0;
    }
    const u8 *m0 = M + j0 * mw, *m1 = fy ? m0 + mw : m0;
    u32 any = 0;
    for (u32 i = 0; i < mw; i++) {
        u32 v = ((m0[i] * (256 - fy) + m1[i] * fy) * s256) >> 8;
        V[i] = (u16)v;
        any |= v;
    }
    return any;
}

typedef struct {
    const u8 *M, *fxt, *LT;
    u16 *V;
    u32 mw, mh, c, den, s256;
} hrow_t;

/* HDF 第 1、2 步：高光格子图、模糊。返回 0 = 图太小做不了 */
static u32 hdf_prep(const img_t *m, const job_t *j, u32 x0, u32 y0, u32 aw, u32 ah, hrow_t *h)
{
    const u16 *P = (const u16 *)(j->tab + T_PAR);
    u32 k = j->hdf - 1, mw, mh;
    u32 c = hdf_cell(aw, ah, &mw, &mh);
    if (!c)
        return 0;
    u8 *M = j->work, *line = j->work + LINE_OFF;
    u16 *acc = (u16 *)(j->work + ACC_OFF);
    hl_map(m, j->tab + T_H + k * 256, x0, y0, aw, ah, c, mw, mh, hdf_radius(P[P_HDF_SIG + k], aw > ah ? aw : ah, c), M, acc, line);
    u32 den = 2 * c;
    u8 *fxt = line;                       /* fxt[余数] = 余数 * 256 / den */
    for (u32 q = 0; q < den; q++)
        fxt[q] = (u8)((q * 256) / den);
    h->M = M;
    h->fxt = fxt;
    h->LT = j->tab + T_LIFT + k * 256;
    h->V = acc;
    h->mw = mw;
    h->mh = mh;
    h->c = c;
    h->den = den;
    h->s256 = P[P_HDF_S + k];
    return 1;
}

/* HDF 第 3 步的一行（y 相对 y0，row 指向这一行有效画面的第一个像素）：双线性放大、滤色叠加、抬暗部 */
static void hdf_row(const hrow_t *h, u8 *row, u32 y, u32 aw)
{
    const u8 *LT = h->LT, *fxt = h->fxt;
    const u16 *V = h->V;
    u32 mw = h->mw, c = h->c, den = h->den;
    u32 any = map_row(h->M, mw, h->mh, c, den, fxt, y, h->V, h->s256);
    if (!any) {
        for (u32 x = 0; x < aw; x++)
            row[x] = LT[row[x]];
        return;
    }
    u32 x = 0;
    for (; x < aw && 2 * x + 1 <= c; x++) {          /* num ≤ 0：夹在第 0 格 */
        u32 Y = row[x], G = V[0] >> 8;
        row[x] = LT[Y + (((255 - Y) * G + 128) >> 8)];
    }
    if (x >= aw)
        return;
    /* 按格子分段：一段里 i0 不变（rem 每像素加 2，到 den 换下一格）。两端格子值都是 0 的段 G = 0，只做暗部抬升 */
    u32 num2 = 2 * x + 1 - c, i0 = num2 / den, rem = num2 % den;
    while (x < aw) {
        if (i0 >= mw - 1) {                           /* 最后一格往右：夹在最后一格 */
            u32 G = V[mw - 1] >> 8;
            if (!G)
                for (; x < aw; x++)
                    row[x] = LT[row[x]];
            else
                for (; x < aw; x++) {
                    u32 Y = row[x];
                    row[x] = LT[Y + (((255 - Y) * G + 128) >> 8)];
                }
            break;
        }
        u32 n = (den - rem + 1) / 2, e = x + n < aw ? x + n : aw;
        u32 va = V[i0], vb = V[i0 + 1];
        if (!(va | vb)) {
            for (; x < e; x++)
                row[x] = LT[row[x]];
        } else {
            /* va*(256-f) + vb*f = va*256 + (vb-va)*f：每像素一次乘加 */
            s32 a8 = (s32)(va << 8), d = (s32)vb - (s32)va;
            for (u32 q = rem; x < e; x++, q += 2) {
                u32 G = (u32)(a8 + d * (s32)fxt[q]) >> 16;
                u32 Y = row[x];
                row[x] = LT[Y + (((255 - Y) * G + 128) >> 8)];
            }
        }
        rem += 2 * n - den;                           /* 只在 x < aw 时还用得到：此时正好走完这一段 */
        i0++;
    }
}

/* ------------------------------------------------------------------ 高光红晕（CineStill 800T / 400D）
 * 接近过曝的高光（T_HALO 映射）做格子图、模糊（和 HDF 同一套）；每个像素 g = 模糊后的值，hy = 自己的高光值，
 * g > hy 时 w = T_HALOW[g - hy]（只在亮点"周围"，亮点本身 g ≈ hy 不染）：CbCr 往红橙（P_HALO_CB, P_HALO_CR）拉 w/256，
 * Y 加一点光 (255 - Y) * w * P_HALO_YL / 65536。CbCr 一对管两个像素（4:2:0 还管两行）：用左上那个像素（有效画面里 x 偶数、
 * 4:2:0 时 y 偶数；x0、y0 都是偶数）的 w，在改它的 Y 之前算。 */
typedef struct {
    u8 *row, *cr;
    const u8 *Hh, *HW;
    s32 cb_t, cr_t;
    u32 yl;
} halo_t;

static void halo_px(const halo_t *t, u32 x, u32 g)
{
    u32 Y = t->row[x], hy = t->Hh[Y];
    if (g <= hy)
        return;
    u32 w = t->HW[g - hy];
    if (!w)
        return;
    if (t->cr && !(x & 1)) {
        s32 v;
        v = t->cr[x]; t->cr[x] = (u8)(v + (((t->cb_t - v) * (s32)w + 128) >> 8));
        v = t->cr[x + 1]; t->cr[x + 1] = (u8)(v + (((t->cr_t - v) * (s32)w + 128) >> 8));
    }
    t->row[x] = (u8)(Y + (((255 - Y) * w * t->yl + 32768) >> 16));
}

static void halo(const img_t *m, const job_t *j, u32 x0, u32 y0, u32 aw, u32 ah)
{
    const u16 *P = (const u16 *)(j->tab + T_PAR);
    u32 mw, mh;
    u32 c = hdf_cell(aw, ah, &mw, &mh);
    if (!c)
        return;
    halo_t t;
    t.Hh = j->tab + (j->film == FILM_HALO_A ? T_HALO8 : T_HALO);   /* V22：800T 用自己的门槛 */
    t.HW = j->tab + T_HALOW;
    t.cb_t = P[P_HALO_CB];
    t.cr_t = P[P_HALO_CR];
    t.yl = P[P_HALO_YL];
    u8 *M = j->work, *line = j->work + LINE_OFF;
    u16 *V = (u16 *)(j->work + ACC_OFF);
    hl_map(m, t.Hh, x0, y0, aw, ah, c, mw, mh, hdf_radius(P[P_HALO_SIG], aw > ah ? aw : ah, c), M, V, line);
    u32 den = 2 * c;
    u8 *fxt = line;
    for (u32 q = 0; q < den; q++)
        fxt[q] = (u8)((q * 256) / den);
    for (u32 y = 0; y < ah; y++) {
        if (!map_row(M, mw, mh, c, den, fxt, y, V, 256))
            continue;
        t.row = m->y + (y0 + y) * m->s + x0;
        if (m->fmt == 1)
            t.cr = m->c + (y0 + y) * m->s + x0;
        else
            t.cr = (y & 1) ? 0 : m->c + ((y0 + y) / 2) * m->s + x0;
        u32 x = 0;
        for (; x < aw && 2 * x + 1 <= c; x++)
            halo_px(&t, x, V[0] >> 8);
        if (x >= aw)
            continue;
        /* 分段同 hdf() */
        u32 num2 = 2 * x + 1 - c, i0 = num2 / den, rem = num2 % den;
        while (x < aw) {
            if (i0 >= mw - 1) {
                u32 g = V[mw - 1] >> 8;
                if (g)
                    for (; x < aw; x++)
                        halo_px(&t, x, g);
                break;
            }
            u32 n = (den - rem + 1) / 2, e = x + n < aw ? x + n : aw;
            u32 va = V[i0], vb = V[i0 + 1];
            if (!(va | vb)) {
                x = e;
            } else {
                for (u32 q = rem; x < e; x++, q += 2) {
                    u32 f = fxt[q];
                    halo_px(&t, x, (va * (256 - f) + vb * f) >> 16);
                }
            }
            rem += 2 * n - den;
            i0++;
        }
    }
}

/* ------------------------------------------------------------------ 时间戳（V19：胶片机日期背，tools/tex_model19.py 逐位一致）
 * 机主 2026-12-01 定稿（tools/model_datebk19.py，预览 work/v19/理光日期_*.jpg）：
 *   · 加光，不是涂色：每个通道 v → 曝光量 X = XT[v]（肩部曲线反推，/256），加上日期灯的曝光 E，再 OT[X + E] 回到 8 位；
 *     只加差值 OT[X+E] - OT[X]，没被照到的像素一点不动；
 *   · E = 字芯 core × 字芯增益 + 光晕 halo × 光晕增益（彩色卷红橙、黑白卷三通道一样 = 灰白）；
 *   · 字芯 = 字模被片基散射糊开（σ = 0.045 字高）：按到段中轴的距离查表 T_CORE；
 *   · 光晕 = 字模高斯糊开（σ = 0.45 字高）：在 1/8 字高的格子上算覆盖率、高斯横竖两遍（工作区 STG_OFF），双线性取；
 *   · 颗粒：字芯、光晕都乘 (1 + 颗粒纹理)，纹理用颗粒表（固定偏移）；
 *   · 字形：七段液晶尖头六边形段（段宽 0.13 字高，段间缝 0.32 段宽），字宽 0.52、字距 0.30 字高，右斜 0.14；
 *     年份前一个撇，月日时不补零，分补零（"'26 12 1"、"'26 12 1  9:05"）；
 *   · 大小、位置：字高 = 有效画面短边 3%（取偶数），右下角：右距短边 10% + 0.6 字高，字底离下边短边 7.5% + 0.2 字高。 */
enum { APOS = 10, COLON = 11, SPACE = 12 };

#define T_CORE (T_VIG + 3 * 2048)       /* V19：字芯 u16 x 256（按 距离 x 1024 / 字高 取，0..256） */
#define T_XT (T_CORE + 512)             /* V19：8 位 → 曝光量 u16 x 256（/256） */
#define T_OT (T_XT + 512)               /* V19：曝光量 → 8 位 u8 x 4096 */
#define T_GK (T_OT + 4096)              /* V19：光晕高斯核 u32 x 24（23 个，和 = 65536） */
#define T_GLUT 0x14000                  /* V20：颗粒结果表 3 档 x [瓦片字节][v]（tools/tex_model20.py） */
#define QMAX 4095
#define GK_R 11
#define SLANT 36                        /* 右斜 0.14 x 256 */
#define STG_CELLS 4096u                 /* 光晕格子最多几格（两张 u16 表） */

static const u8 SEG7[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
/* 黑白卷（tools/film_order.py MONO8 + 31 高反差黑白）：日期印成灰白 */
#define MONO_LO ((1u << 18) | (1u << 31))
#define MONO_HI ((1u << 0) | (1u << 1) | (1u << 2) | (1u << 10) | (1u << 11) | (1u << 12) | (1u << 13) | (1u << 18) | (1u << 19) | (1u << 20))
static const s32 GAIN_C[2][3] = {{819, 344, 49}, {410, 410, 410}};   /* 字芯：彩色 (1, .42, .06) x 3.2；黑白 1.6（x 256） */
static const s32 GAIN_H[2][3] = {{141, 31, 3}, {56, 56, 56}};        /* 光晕：彩色 (1, .22, .02) x .55；黑白 .22 */

typedef struct {
    s32 H4, r, gap, w, adv, ecut, ya, yb, ax, ask, cw;
    u32 n;
    u8 code[16];
    s32 X[16], wid[16];
    s32 ox, oy;                       /* 字串左上角（1/4 像素，绝对坐标） */
    s32 bx0, bx1, by0, by1;           /* 要画的范围（像素，偶数对齐） */
    s32 c4, gw, gh;                   /* 光晕格子：格宽（1/4 像素）、格数；gw = 0 = 没有光晕 */
    u16 *G;
    u32 mono;
    struct seg *SB;                   /* V20：逐行笔画表（工作区里光晕第二张格子那 8KB，算完格子就空了）；0 = 逐像素 run_e */
} stamp_t;

/* V20 逐行笔画表的一项：这一行上，一段笔画到 px 的距离 = C + px 离 [lo, hi] 的距离（C = 竖直方向那一部分，整行不变）；
 * 只在 [wlo, whi]（原来 run_e 按字跳过的那个范围）里算。 */
typedef struct seg {
    s32 lo, hi, C, wlo, whi;
} seg_t;
#define SEG_MAX 112                    /* 最多 16 个字 x 7 段 */

static s32 smin(s32 a, s32 b) { return a < b ? a : b; }

static s32 eh(s32 px, s32 py, s32 x1, s32 x2, s32 y)
{
    s32 o = px < x1 ? x1 - px : px > x2 ? px - x2 : 0, d = py - y;
    return (d < 0 ? -d : d) + o;
}

static s32 ev(s32 px, s32 py, s32 x, s32 y1, s32 y2)
{
    s32 o = py < y1 ? y1 - py : py > y2 ? py - y2 : 0, d = px - x;
    return (d < 0 ? -d : d) + o;
}

/* 离字形的"六边形距离"（段中轴的距离 + 出头量；≤ r 在段里面）。px 已经去掉斜体 */
static s32 g_e(u32 c, s32 X, s32 px, s32 py, const stamp_t *g)
{
    s32 best = 0x3FFFFFFF;
    if (c < 10) {
        u32 m = SEG7[c];
        s32 r = g->r, gp = g->gap, L = X + r, R = X + g->w - r, T = r, M = g->H4 / 2, B = g->H4 - r;
        s32 hx1 = L + gp + r, hx2 = R - gp - r;
        if (m & 1)
            best = smin(best, eh(px, py, hx1, hx2, T));
        if (m & 2)
            best = smin(best, ev(px, py, R, T + gp + r, M - gp - r));
        if (m & 4)
            best = smin(best, ev(px, py, R, M + gp + r, B - gp - r));
        if (m & 8)
            best = smin(best, eh(px, py, hx1, hx2, B));
        if (m & 16)
            best = smin(best, ev(px, py, L, M + gp + r, B - gp - r));
        if (m & 32)
            best = smin(best, ev(px, py, L, T + gp + r, M - gp - r));
        if (m & 64)
            best = smin(best, eh(px, py, hx1, hx2, M));
    } else if (c == APOS) {               /* 撇：上端 X + 0.2 字宽，往下斜到 X + 0.1 字宽 */
        s32 sx = px + (((py - g->ya) * g->ask) >> 16);
        best = ev(sx, py, X + g->ax, g->ya + g->r, g->yb - g->r);
    } else if (c == COLON) {
        s32 cx = X + g->cw / 2, a = g->H4 * 30 / 100, b = g->H4 * 70 / 100;
        best = smin(ev(px, py, cx, a, a), ev(px, py, cx, b, b));
    }
    return best;
}

/* 绝对 1/4 像素坐标 → 离整串字的距离（ecut 以外的字不算；都在外面 = 0x3FFFFFFF） */
static s32 run_e(const stamp_t *g, s32 ax4, s32 ay4)
{
    s32 qx = ax4 - g->ox, qy = ay4 - g->oy;
    /* V20：所有笔画都在字串的 [0, H4] 高度里，到任何一笔的距离 ≥ 离这一段的竖直距离；≥ ecut 时调用方（字芯 e < ecut、
     * 光晕取样 e ≤ r < ecut）都当"不在里面"，这里直接返回，结果和逐笔算相同 */
    if (qy <= -g->ecut || qy >= g->H4 + g->ecut)
        return 0x3FFFFFFF;
    s32 px = qx + (((qy - g->H4 / 2) * SLANT) >> 8);
    s32 best = 0x3FFFFFFF;
    for (u32 k = 0; k < g->n; k++) {
        u32 c = g->code[k];
        if (px < g->X[k] - g->ecut)        /* V20：X 严格递增，后面的字都更靠右，也都会被跳过 */
            break;
        if (c == SPACE || px > g->X[k] + g->wid[k] + g->ecut)
            continue;
        best = smin(best, g_e(c, g->X[k], px, qy, g));
    }
    return best;
}

/* 准备：字形、位置、范围；有工作区时算光晕格子。返回 0 = 不画 */
static u32 stamp_prep(const job_t *j, u32 ux0, u32 uy0, u32 uaw, u32 uah, int work_ok, stamp_t *g)
{
    s32 x0 = (s32)ux0, y0 = (s32)uy0, aw = (s32)uaw, ah = (s32)uah;
    u32 yy = j->year, mo = j->mon, d = j->day, hh = j->hour, mi = j->min;
    if (yy < 2000 || yy > 2099 || mo < 1 || mo > 12 || d < 1 || d > 31 || hh > 23 || mi > 59)
        return 0;
    g->SB = 0;
    s32 S = aw < ah ? aw : ah;
    s32 H = ((S * 30 + 500) / 1000) & ~1;
    if (H < 8)
        return 0;
    s32 H4 = 4 * H, t = H4 * 13 / 100;
    g->H4 = H4;
    g->r = t / 2;
    g->gap = t * 32 / 100;
    g->w = H4 * 52 / 100;
    g->adv = g->w + H4 * 30 / 100;
    g->ecut = H4 / 4;
    g->ya = t * 30 / 100;
    g->yb = H4 * 28 / 100;
    g->ax = g->w / 5;
    g->ask = ((g->w / 10) << 16) / (g->yb - g->ya);
    g->cw = H4 * 20 / 100;
    g->mono = j->film < 32 ? (MONO_LO >> j->film) & 1 : j->film < 64 ? (MONO_HI >> (j->film - 32)) & 1 : 0;

    u8 *cd = g->code;
    u32 n = 0;
    cd[n++] = APOS;
    cd[n++] = (u8)((yy % 100) / 10);
    cd[n++] = (u8)(yy % 10);
    cd[n++] = SPACE;
    if (mo >= 10)
        cd[n++] = (u8)(mo / 10);
    cd[n++] = (u8)(mo % 10);
    cd[n++] = SPACE;
    if (d >= 10)
        cd[n++] = (u8)(d / 10);
    cd[n++] = (u8)(d % 10);
    if (j->stamp == 2) {
        cd[n++] = SPACE;
        cd[n++] = SPACE;
        if (hh >= 10)
            cd[n++] = (u8)(hh / 10);
        cd[n++] = (u8)(hh % 10);
        cd[n++] = COLON;
        cd[n++] = (u8)(mi / 10);
        cd[n++] = (u8)(mi % 10);
    }
    g->n = n;
    s32 x = 0;
    for (u32 k = 0; k < n; k++) {
        g->X[k] = x;
        u32 c = cd[k];
        if (c < 10) {
            g->wid[k] = g->w;
            x += g->adv;
        } else if (c == APOS) {
            g->wid[k] = g->ax + g->r;
            x += g->w * 55 / 100;
        } else if (c == COLON) {
            g->wid[k] = g->cw;
            x += g->cw + H4 * 15 / 100;
        } else {
            g->wid[k] = 0;
            x += g->adv * 55 / 100;
        }
    }
    s32 tw = g->X[n - 1] + g->wid[n - 1];
    s32 right = (S * 100 + 500) / 1000, bottom = (S * 75 + 500) / 1000;
    g->ox = 4 * (x0 + aw - right) - H4 * 60 / 100 - tw;
    g->oy = 4 * (y0 + ah - bottom) - H4 * 20 / 100 - H4;
    s32 ext = H4 * 140 / 100;
    if (g->ox - ext < 4 * x0 || g->oy - ext < 4 * y0)
        return 0;
    s32 bx0 = (g->ox - ext) >> 2, bx1 = (g->ox + tw + ext + 3) >> 2;
    s32 by0 = (g->oy - ext) >> 2, by1 = (g->oy + H4 + ext + 3) >> 2;
    if (bx1 > x0 + aw)
        bx1 = x0 + aw;
    if (by1 > y0 + ah)
        by1 = y0 + ah;
    g->bx0 = bx0 & ~1;
    g->by0 = by0 & ~1;
    g->bx1 = (bx1 + 1) & ~1;
    g->by1 = (by1 + 1) & ~1;
    if (g->bx1 > x0 + aw)
        g->bx1 -= 2;
    if (g->by1 > y0 + ah)
        g->by1 -= 2;

    /* 光晕格子：格宽 = 1/8 字高；每格 4 x 4 个取样点在字里的比例，再高斯横、竖各一遍 */
    g->c4 = H4 / 8;
    g->gw = (4 * (g->bx1 - g->bx0) + g->c4 - 1) / g->c4;
    g->gh = (4 * (g->by1 - g->by0) + g->c4 - 1) / g->c4;
    if (!work_ok || (u32)(g->gw * g->gh) > STG_CELLS) {
        g->gw = 0;
        return 1;
    }
    u16 *A = (u16 *)(j->work + STG_OFF), *Bf = A + STG_CELLS;
    const u32 *K = (const u32 *)(j->tab + T_GK);
    s32 gw = g->gw, gh = g->gh, c4 = g->c4, r = g->r;
    for (s32 jy = 0; jy < gh; jy++)
        for (s32 ix = 0; ix < gw; ix++) {
            u32 cnt = 0;
            for (s32 l = 0; l < 4; l++)
                for (s32 k = 0; k < 4; k++) {
                    s32 sx = 4 * g->bx0 + ix * c4 + ((2 * k + 1) * c4) / 8;
                    s32 sy = 4 * g->by0 + jy * c4 + ((2 * l + 1) * c4) / 8;
                    cnt += run_e(g, sx, sy) <= r;
                }
            A[jy * gw + ix] = (u16)(cnt * 16);
        }
    for (s32 jy = 0; jy < gh; jy++)
        for (s32 ix = 0; ix < gw; ix++) {
            u32 s = 0;
            for (s32 k = -GK_R; k <= GK_R; k++) {
                s32 i = ix + k;
                if (i >= 0 && i < gw)
                    s += K[k + GK_R] * A[jy * gw + i];
            }
            Bf[jy * gw + ix] = (u16)((s + 2048) >> 12);
        }
    for (s32 jy = 0; jy < gh; jy++)
        for (s32 ix = 0; ix < gw; ix++) {
            u32 s = 0;
            for (s32 k = -GK_R; k <= GK_R; k++) {
                s32 i = jy + k;
                if (i >= 0 && i < gh)
                    s += K[k + GK_R] * Bf[i * gw + ix];
            }
            A[jy * gw + ix] = (u16)((s + 32768) >> 16);
        }
    g->G = A;
    g->SB = (seg_t *)Bf;               /* 2 x SEG_MAX x 20 字节 = 4480 ≤ 8192 */
    return 1;
}


/* 光晕（0..4096）：格子双线性。V20：fx = ((4(x-bx0)+2)<<8)/c4 - 128、fy 同理，由 stamp_draw 逐列累加 / 逐行算好传进来 */
static inline __attribute__((always_inline)) s32 hrow(const u16 *R, s32 gw, s32 i)
{
    return (R && i >= 0 && i < gw) ? R[i] : 0;
}

/* V20：halo_f 的同一算式，竖向那两行（j0、j0+1）由调用方按行先取好：R0 / R1 = 那一行的格子，越界 = 0（gcell 判 0） */
static inline __attribute__((always_inline)) s32 halo_r(const stamp_t *g, s32 fx, const u16 *R0, const u16 *R1, s32 ay)
{
    s32 i0 = fx >> 8, ax = fx & 255, gw = g->gw;
    s32 t0 = hrow(R0, gw, i0) * (256 - ax) + hrow(R0, gw, i0 + 1) * ax;
    s32 t1 = hrow(R1, gw, i0) * (256 - ax) + hrow(R1, gw, i0 + 1) * ax;
    return (t0 * (256 - ay) + t1 * ay + 32768) >> 16;
}

static const u16 *grow(const stamp_t *g, s32 jy)
{
    return (jy < 0 || jy >= g->gh) ? 0 : g->G + jy * g->gw;
}


static s32 clamp8(s32 v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

/* 一个像素：Y、Cb、Cr → 加光后的 dY 和（x 256 的）dCb、dCr；没照到返回 0 */
/* V20：一行的笔画表。只收 C < ecut 的段（C ≥ ecut 的段距离一定 ≥ ecut，字芯只要 e < ecut，不影响），按 lo 排好。
 * 和 g_e 同样的段、同样的整数式子：eh → C = |py - y|，[x1, x2]；ev → C = py 离 [y1, y2] 的距离，[x, x]；
 * 撇的 sx = px + sh（sh 整行不变）→ |sx - x| = |px - (x - sh)|。返回段数。 */
static void seg_add(seg_t *S, u32 *n, s32 C, s32 lo, s32 hi, s32 wlo, s32 whi, s32 ecut)
{
    if (C >= ecut)
        return;
    u32 i = *n;
    while (i > 0 && S[i - 1].lo > lo) {
        S[i] = S[i - 1];
        i--;
    }
    S[i].lo = lo;
    S[i].hi = hi;
    S[i].C = C;
    S[i].wlo = wlo;
    S[i].whi = whi;
    (*n)++;
}

static s32 oy_of(s32 py, s32 y1, s32 y2)
{
    return py < y1 ? y1 - py : py > y2 ? py - y2 : 0;
}

static u32 seg_row(const stamp_t *g, s32 qy, seg_t *S)
{
    s32 ec = g->ecut;
    u32 n = 0;
    if (qy <= -ec || qy >= g->H4 + ec)
        return 0;
    for (u32 k = 0; k < g->n; k++) {
        u32 c = g->code[k];
        s32 X = g->X[k], wlo = X - ec, whi = X + g->wid[k] + ec;
        if (c < 10) {
            u32 m = SEG7[c];
            s32 r = g->r, gp = g->gap, L = X + r, R = X + g->w - r, T = r, M = g->H4 / 2, B = g->H4 - r;
            s32 hx1 = L + gp + r, hx2 = R - gp - r, dT = qy - T, dM = qy - M, dB = qy - B;
            if (m & 1)
                seg_add(S, &n, dT < 0 ? -dT : dT, hx1, hx2, wlo, whi, ec);
            if (m & 2)
                seg_add(S, &n, oy_of(qy, T + gp + r, M - gp - r), R, R, wlo, whi, ec);
            if (m & 4)
                seg_add(S, &n, oy_of(qy, M + gp + r, B - gp - r), R, R, wlo, whi, ec);
            if (m & 8)
                seg_add(S, &n, dB < 0 ? -dB : dB, hx1, hx2, wlo, whi, ec);
            if (m & 16)
                seg_add(S, &n, oy_of(qy, M + gp + r, B - gp - r), L, L, wlo, whi, ec);
            if (m & 32)
                seg_add(S, &n, oy_of(qy, T + gp + r, M - gp - r), L, L, wlo, whi, ec);
            if (m & 64)
                seg_add(S, &n, dM < 0 ? -dM : dM, hx1, hx2, wlo, whi, ec);
        } else if (c == APOS) {
            s32 sh = ((qy - g->ya) * g->ask) >> 16, x = X + g->ax - sh;
            seg_add(S, &n, oy_of(qy, g->ya + g->r, g->yb - g->r), x, x, wlo, whi, ec);
        } else if (c == COLON) {
            s32 cx = X + g->cw / 2, a = g->H4 * 30 / 100, b = g->H4 * 70 / 100;
            seg_add(S, &n, oy_of(qy, a, a), cx, cx, wlo, whi, ec);
            seg_add(S, &n, oy_of(qy, b, b), cx, cx, wlo, whi, ec);
        }
    }
    return n;
}

/* 这一行上 px 处的距离（只对 < ecut 的结果负责；≥ ecut 时返回的值也 ≥ ecut）。*k0：前面已经整段走过去的段数（px 只增不减） */
static inline __attribute__((always_inline)) s32 seg_e(const seg_t *S, u32 n, u32 *k0, s32 px, s32 ec)
{
    s32 best = 0x3FFFFFFF;
    for (u32 i = *k0; i < n && S[i].lo - ec < px; i++) {
        if (px >= S[i].hi + ec) {      /* 这一段已经在左边 ecut 以外（px 只会更大） */
            if (i == *k0)
                (*k0)++;
            continue;
        }
        if (px < S[i].wlo || px > S[i].whi)
            continue;
        s32 d = px < S[i].lo ? S[i].lo - px : px > S[i].hi ? px - S[i].hi : 0;
        best = smin(best, S[i].C + d);
    }
    return best;
}

static int px_light(const stamp_t *g, const u8 *tab, s32 x, s32 y, s32 e, s32 h, s32 Y, s32 cb, s32 cr, s32 *dy,
                    s32 *dcb, s32 *dcr)
{
    s32 core = e < g->ecut ? ((const u16 *)(tab + T_CORE))[(e << 10) / g->H4] : 0;
    if (!(core | h))
        return 0;
    s32 nz = ((const s8 *)(tab + T_TILE))[((y + 41) & 255) * 256 + ((x + 97) & 255)];
    s32 fc = 256 + ((nz * 22) >> 5), fh = 256 + ((nz * 11) >> 5);
    /* V20：没有字芯、光晕又弱到增益最大的通道 (h·fh·G) >> 20 都是 0 → 三个通道 E = 0，加光量 OT[X] - OT[X] = 0，
     * 这一点写回去也不变（调用方的增量本来就是 0），直接跳过 */
    if (!core && ((h * fh * GAIN_H[g->mono][0]) >> 20) == 0)
        return 0;
    const u16 *XT = (const u16 *)(tab + T_XT);
    const u8 *OT = tab + T_OT;
    s32 v[3], dv[3];
    cb -= 128;
    cr -= 128;
    v[0] = clamp8(Y + ((359 * cr + 128) >> 8));
    v[1] = clamp8(Y + ((-88 * cb - 183 * cr + 128) >> 8));
    v[2] = clamp8(Y + ((454 * cb + 128) >> 8));
    for (u32 c = 0; c < 3; c++) {
        s32 E = ((core * fc * GAIN_C[g->mono][c]) >> 16) + ((h * fh * GAIN_H[g->mono][c]) >> 20);
        s32 X = XT[v[c]], q = X + E;
        q = q > QMAX ? QMAX : q;
        dv[c] = clamp8(v[c] + OT[q] - OT[X]) - v[c];
    }
    *dy = (77 * dv[0] + 150 * dv[1] + 29 * dv[2] + 128) >> 8;
    *dcb = -43 * dv[0] - 85 * dv[1] + 128 * dv[2];
    *dcr = 128 * dv[0] - 107 * dv[1] - 21 * dv[2];
    return 1;
}

/* 时间戳：按准备好的范围画（2 x 2 一块：先用原来的色度算完四个像素，再写 Y 和色度） */
static void stamp_draw(const img_t *m, const stamp_t *g, const u8 *tab)
{
    s32 c4 = g->c4, q1 = 1024 / c4, m1 = 1024 % c4;
    for (s32 y = g->by0; y < g->by1; y += 2) {
        u8 *r0 = m->y + y * m->s, *r1 = r0 + m->s;
        u8 *c0 = m->fmt == 1 ? m->c + y * m->s : m->c + (y / 2) * m->s, *c1 = m->fmt == 1 ? c0 + m->s : c0;
        s32 fy0 = ((4 * (y - g->by0) + 2) << 8) / c4 - 128, fy1 = ((4 * (y + 1 - g->by0) + 2) << 8) / c4 - 128;
        const u16 *A0 = 0, *A1 = 0, *B0 = 0, *B1 = 0;
        s32 ay0 = fy0 & 255, ay1 = fy1 & 255;
        if (g->gw) {
            A0 = grow(g, fy0 >> 8);
            A1 = grow(g, (fy0 >> 8) + 1);
            B0 = grow(g, fy1 >> 8);
            B1 = grow(g, (fy1 >> 8) + 1);
        }
        s32 q = 512 / c4, rm = 512 % c4;
        /* 两行的笔画表（px = 4x + 2 - ox + 斜体偏移，斜体偏移整行不变） */
        s32 qy0 = 4 * y + 2 - g->oy, qy1 = qy0 + 4;
        s32 sl0 = ((qy0 - g->H4 / 2) * SLANT) >> 8, sl1 = ((qy1 - g->H4 / 2) * SLANT) >> 8;
        u32 n0 = 0, n1 = 0, k0 = 0, k1 = 0;
        seg_t *S0 = g->SB, *S1 = g->SB ? g->SB + SEG_MAX : 0;
        if (S0) {
            n0 = seg_row(g, qy0, S0);
            n1 = seg_row(g, qy1, S1);
        }            /* (4(x-bx0)+2)<<8 除以 c4 的商、余数，x 每加 1 分子加 1024 */
        for (s32 x = g->bx0; x < g->bx1; x += 2) {
            s32 fxa = q - 128;
            q += q1;
            rm += m1;
            if (rm >= c4) {
                rm -= c4;
                q++;
            }
            s32 fxb = q - 128;
            q += q1;
            rm += m1;
            if (rm >= c4) {
                rm -= c4;
                q++;
            }
            s32 dy[4] = {0, 0, 0, 0}, db[4] = {0, 0, 0, 0}, dr[4] = {0, 0, 0, 0};
            s32 h0 = 0, h1 = 0, h2 = 0, h3 = 0;
            if (g->gw) {
                h0 = halo_r(g, fxa, A0, A1, ay0);
                h1 = halo_r(g, fxb, A0, A1, ay0);
                h2 = halo_r(g, fxa, B0, B1, ay1);
                h3 = halo_r(g, fxb, B0, B1, ay1);
            }
            s32 e0, e1, e2, e3;
            if (S0) {
                s32 pa = 4 * x + 2 - g->ox;
                e0 = n0 ? seg_e(S0, n0, &k0, pa + sl0, g->ecut) : 0x3FFFFFFF;
                e1 = n0 ? seg_e(S0, n0, &k0, pa + 4 + sl0, g->ecut) : 0x3FFFFFFF;
                e2 = n1 ? seg_e(S1, n1, &k1, pa + sl1, g->ecut) : 0x3FFFFFFF;
                e3 = n1 ? seg_e(S1, n1, &k1, pa + 4 + sl1, g->ecut) : 0x3FFFFFFF;
            } else {
                e0 = run_e(g, 4 * x + 2, 4 * y + 2);
                e1 = run_e(g, 4 * x + 6, 4 * y + 2);
                e2 = run_e(g, 4 * x + 2, 4 * y + 6);
                e3 = run_e(g, 4 * x + 6, 4 * y + 6);
            }
            int any = px_light(g, tab, x, y, e0, h0, r0[x], c0[x], c0[x + 1], &dy[0], &db[0], &dr[0]);
            any |= px_light(g, tab, x + 1, y, e1, h1, r0[x + 1], c0[x], c0[x + 1], &dy[1], &db[1], &dr[1]);
            any |= px_light(g, tab, x, y + 1, e2, h2, r1[x], c1[x], c1[x + 1], &dy[2], &db[2], &dr[2]);
            any |= px_light(g, tab, x + 1, y + 1, e3, h3, r1[x + 1], c1[x], c1[x + 1], &dy[3], &db[3], &dr[3]);
            if (!any)
                continue;
            r0[x] = (u8)clamp8(r0[x] + dy[0]);
            r0[x + 1] = (u8)clamp8(r0[x + 1] + dy[1]);
            r1[x] = (u8)clamp8(r1[x] + dy[2]);
            r1[x + 1] = (u8)clamp8(r1[x + 1] + dy[3]);
            if (m->fmt == 1) {
                c0[x] = (u8)clamp8(c0[x] + ((db[0] + db[1] + 256) >> 9));
                c0[x + 1] = (u8)clamp8(c0[x + 1] + ((dr[0] + dr[1] + 256) >> 9));
                c1[x] = (u8)clamp8(c1[x] + ((db[2] + db[3] + 256) >> 9));
                c1[x + 1] = (u8)clamp8(c1[x + 1] + ((dr[2] + dr[3] + 256) >> 9));
            } else {
                c0[x] = (u8)clamp8(c0[x] + ((db[0] + db[1] + db[2] + db[3] + 512) >> 10));
                c0[x + 1] = (u8)clamp8(c0[x + 1] + ((dr[0] + dr[1] + dr[2] + dr[3] + 512) >> 10));
            }
        }
    }
}

/* ------------------------------------------------------------------ 暗角（V11） */
static u32 vig_k(u32 n)
{
    return (1023u << 18) / ((2u * n * n) >> 10);
}

static u32 vig_idx(u32 d2, u32 k)
{
    return (u32)(((unsigned long long)d2 * k) >> 28);
}

static u32 vig_q(u32 x, s32 cx2, u32 k1)
{
    s32 dx = 2 * (s32)x + 1 - cx2;
    return vig_idx((u32)(dx * dx), k1);
}

/* 一对像素（x、x+1，相对 x0 是偶数起）用同一个增益 g（0..255）：Y 两个点，CbCr 一对。
 * 色度 128 + (((c-128)*g + 128) >> 8) 写成 (c*g + 32896 - 128*g) >> 8（加 128*256 再整体右移，结果逐位相同，
 * 中间值在 256..65281 之间不会为负），省掉减 128 / 加 128 和有符号移位。 */
static inline __attribute__((always_inline)) void vig_pair(u8 *row, u8 *cr, const int crow, u32 x, u32 g)
{
    row[x] = (u8)((row[x] * g + 128) >> 8);
    row[x + 1] = (u8)((row[x + 1] * g + 128) >> 8);
    if (crow) {
        u32 k = 32896 - 128 * g;
        cr[x] = (u8)((cr[x] * g + k) >> 8);
        cr[x + 1] = (u8)((cr[x + 1] * g + k) >> 8);
    }
}

/* 画面宽是奇数时最右那一对只有一个 Y（色度一对照样有：CbCr 交错存放，宽度按偶数排） */
static void vig_last(u8 *row, u8 *cr, int crow, u32 x, u32 g)
{
    row[x] = (u8)((row[x] * g + 128) >> 8);
    if (crow) {
        u32 k = 32896 - 128 * g;
        cr[x] = (u8)((cr[x] * g + k) >> 8);
        cr[x + 1] = (u8)((cr[x + 1] * g + k) >> 8);
    }
}

typedef struct {
    const u16 *G, *colq, *GX;
    u32 x0, npf, odd, k1;
    s32 cx2;
} vrow_t;

/* 第 p 对的增益（0..256+）。use_colq 是常数：有横向表就查表，没有就现算 */
static inline __attribute__((always_inline)) u32 vig_g(const vrow_t *t, const int use_colq, u32 ry, u32 p)
{
    if (use_colq)                               /* ry、colq 都已夹到 ≤ 1023，和 ≤ 2046，GX 有 2048 项 */
        return t->GX[ry + t->colq[p]];
    u32 q = ry + vig_q(t->x0 + 2 * p, t->cx2, t->k1);
    return t->G[q > 1023 ? 1023 : q];
}

/* 一行：从左往右处理到"增益 = 256（不变）"就停，再从右往左处理到同样的地方停。
 * crow / use_colq 是常数（展开成四份，循环里没有多余的判断）。宽是奇数时最右边那半对单独先做。 */
static inline __attribute__((always_inline)) void vig_row(const vrow_t *t, u8 *row, u8 *cr, const int crow,
                                                          const int use_colq, u32 ry)
{
    u32 x0 = t->x0, npf = t->npf;
    u32 p = 0;
    for (; p < npf; p++) {
        u32 g = vig_g(t, use_colq, ry, p);
        if (g >= 256)
            break;
        vig_pair(row, cr, crow, x0 + 2 * p, g);
    }
    if (t->odd) {
        u32 g = vig_g(t, use_colq, ry, npf);
        if (g >= 256)
            return;
        vig_last(row, cr, crow, x0 + 2 * npf, g);
    }
    for (u32 pr = npf; pr > p;) {
        pr--;
        u32 g = vig_g(t, use_colq, ry, pr);
        if (g >= 256)
            break;
        vig_pair(row, cr, crow, x0 + 2 * pr, g);
    }
}

/* V11 优化（机主 2026-11-28"这个时间能优化不"）：
 *  · 每对像素只算一次增益（少一半乘法、查表、比较）；
 *  · 每行从左往右处理到"增益 = 256（不变）"就停，再从右往左处理到同样的地方停——中间不变的部分一个像素都不碰，
 *    不再逐点判断。增益随离中心单调变小，所以"要变暗"的像素对正好是一行的左右两段；
 *  · 横向那一半（每对像素的 dx² 项）每行都一样：有工作区就整张图先算一次放进去（HDF / 红晕这时已经用完工作区）。 */
static void vig_prep(const job_t *j, u32 x0, u32 y0, u32 aw, u32 ah, int work_ok, vrow_t *t, u32 *k2, s32 *cy2)
{
    t->G = (const u16 *)(j->tab + T_VIG) + (j->vig - 1) * 1024;
    t->k1 = vig_k(aw);
    *k2 = vig_k(ah);
    t->cx2 = (s32)(2 * x0 + aw);
    *cy2 = (s32)(2 * y0 + ah);
    t->x0 = x0;
    t->npf = aw / 2;
    t->odd = aw & 1;
    u32 np = t->npf + t->odd;
    /* 横向那一半（每对像素的 dx² 项）每行都一样：有工作区就整张图先算一次放进去 */
    u16 *colq = work_ok && np <= COLQ_LEN / 2 ? (u16 *)(j->work + COLQ_OFF) : 0;
    if (colq)
        for (u32 p = 0; p < np; p++) {
            s32 dx = 2 * (s32)(x0 + 2 * p) + 1 - t->cx2;
            u32 q = vig_idx((u32)(dx * dx), t->k1);
            colq[p] = (u16)(q > 1023 ? 1023 : q);
        }
    t->colq = colq;
    if (colq) {
        u16 *GX = (u16 *)(j->work + GX_OFF);
        for (u32 q = 0; q < 2048; q++)
            GX[q] = t->G[q > 1023 ? 1023 : q];
        t->GX = GX;
    }
}

static void vig_line(const img_t *m, const vrow_t *t, u32 y, u32 y0, u32 k2, s32 cy2)
{
    s32 dy = 2 * (s32)y + 1 - cy2;
    u32 ry = vig_idx((u32)(dy * dy), k2);
    if (ry > 1023)
        ry = 1023;
    u8 *row = m->y + y * m->s;
    u8 *cr = m->fmt == 1 ? m->c + y * m->s : m->c + (y / 2) * m->s;
    int crow = m->fmt == 1 || !((y - y0) & 1);         /* 4:2:0：偶数行带一行色度（y0 是偶数） */
    if (t->colq) {
        if (crow)
            vig_row(t, row, cr, 1, 1, ry);
        else
            vig_row(t, row, cr, 0, 1, ry);
    } else {
        if (crow)
            vig_row(t, row, cr, 1, 0, ry);
        else
            vig_row(t, row, cr, 0, 0, ry);
    }
}

/* ------------------------------------------------------------------ 入口 */
/* V11 合成一遍（机主 2026-11-28"可以再把 HDF、暗角、颗粒合成一遍处理"）：
 * 顺序和以前完全一样（画幅 → 红晕 → HDF → 暗角 → 时间戳 → 颗粒），只是 HDF 第 3 步、暗角、颗粒改成每一行做完再下一行，
 * 整张图从"读写三遍"变成一遍（还在缓存里就接着做）。时间戳那一块：块里的行先做 HDF、暗角，块左右两边的颗粒照做；
 * 走到块的最后一行再画时间戳，然后补上块里的颗粒。逐像素的运算和次序都没变，所以和参考模型逐字节相同。 */
static void process(const img_t *m, const job_t *j, s32 a256, u32 seed, int work_ok, int crop)
{
    u32 x0, y0, aw, ah;
    if (crop)                                   /* V23：主图按真裁切的框 */
        crop_rect(m->w, m->h, j->aspect, &x0, &y0, &aw, &ah);
    else
        active_rect(m->w, m->h, j->aspect, &x0, &y0, &aw, &ah);
    if (j->aspect)
        bars(m, x0, y0, aw, ah);
    if ((j->film == FILM_HALO_A || j->film == FILM_HALO_B) && work_ok)
        halo(m, j, x0, y0, aw, ah);

    hrow_t hr;
    int do_hdf = j->hdf && work_ok && hdf_prep(m, j, x0, y0, aw, ah, &hr);
    vrow_t vr;
    u32 k2 = 0;
    s32 cy2 = 0;
    int do_vig = j->vig != 0;
    if (do_vig)
        vig_prep(j, x0, y0, aw, ah, work_ok, &vr, &k2, &cy2);
    stamp_t st;
    int do_st = j->stamp && stamp_prep(j, x0, y0, aw, ah, work_ok, &st);
    grain_t gt;
    int do_gr = j->grain != 0 && work_ok;          /* V11：颗粒也要工作区（jpeg_tex 有任何一项开着就申请） */
    if (do_gr) {
        const s16 *K = (const s16 *)(j->tab + T_K) + (j->grain - 1) * 256;
        s32 *KA = (s32 *)(j->work + KA_OFF);
        for (u32 v = 0; v < 256; v++)
            KA[v] = K[v] * a256;
        gt.tile = (const s8 *)(j->tab + T_TILE);
        gt.KA = KA;
        gt.seed = seed;
        gt.L = a256 == 256 ? j->tab + T_GLUT + (j->grain - 1) * 65536 : 0;
    }
    if (!(do_hdf | do_vig | do_st | do_gr))
        return;
    /* 时间戳块（相对有效画面）：没有时间戳 = 空块 */
    u32 sy0 = do_st ? (u32)st.by0 - y0 : ah, sy1 = do_st ? (u32)st.by1 - y0 : ah;
    u32 sx0 = do_st ? (u32)st.bx0 - x0 : 0, sx1 = do_st ? (u32)st.bx1 - x0 : 0;
    for (u32 yr = 0; yr < ah; yr++) {
        u32 y = y0 + yr;
        u8 *row = m->y + y * m->s + x0;
        if (do_hdf)
            hdf_row(&hr, row, yr, aw);
        if (do_vig)
            vig_line(m, &vr, y, y0, k2, cy2);
        if (do_gr) {
            if (yr < sy0 || yr >= sy1) {
                grain_span(&gt, row, yr, 0, aw);
            } else {
                grain_span(&gt, row, yr, 0, sx0);
                grain_span(&gt, row, yr, sx1, aw);
            }
        }
        if (do_st && yr == sy1 - 1) {
            stamp_draw(m, &st, j->tab);
            if (do_gr)
                for (u32 r = sy0; r < sy1; r++)
                    grain_span(&gt, m->y + (y0 + r) * m->s + x0, r, sx0, sx1);
        }
    }
}

/* 主图指纹：8x8 个抽样点的 Y（处理以后的） */
static u32 fp(const img_t *m)
{
    u32 h = 0x9E3779B9u;
    for (u32 b = 0; b < 8; b++) {
        const u8 *r = m->y + ((2 * b + 1) * m->h / 16) * m->s;
        for (u32 a = 0; a < 8; a++)
            h = mix(h ^ r[(2 * a + 1) * m->w / 16] ^ ((8 * b + a) << 8));
    }
    return h;
}

u32 tex_run(job_t *j)
{
    u32 cfg = j->cfg;
    if (j->grain > 3 || j->hdf > 3 || j->stamp > 2 || j->aspect > 7 || j->vig > 3)
        return j->result = 0xE1;
    if ((cfg & 3) || !ram_ok(cfg, 0x5C))
        return j->result = 0xE1;
    u32 prop = *(const u32 *)(cfg + 0x34);
    if (!ram_ok(prop, 0xB48))
        return j->result = 0xE2;
    const u8 *p = (const u8 *)prop;
    u32 ed = p[0xAD9] | p[0xB40];
    for (u32 k = 0xAE4; k <= 0xAEE; k++)
        ed |= p[k];
    if (ed)
        return j->result = 0xE3;
    u32 md = *(const u32 *)(cfg + 0x3C);
    if (!(md & 3) && ram_ok(md, 0x18))
        for (u32 k = 0; k < 6; k++)
            j->desc[k] = *(const u32 *)(md + 4 * k);
    u32 rq = *(const u32 *)(cfg + 0x38), ot = *(const u32 *)(cfg + 0x4C);
    if (!ram_ok(rq, 0x10) || !((const u8 *)rq)[0xC] || !ram_ok(ot, 0x14) || ((const u8 *)ot)[0x10] != 1)
        return j->result = 0xE5;
    img_t im[4];
    if (!desc_ok(md, &im[0], 640, 480))
        return j->result = 0xE4;
    u32 n = 1;
    for (u32 k = 0; k < 3; k++) {
        u32 d = *(const u32 *)(cfg + 0x40 + 4 * k);
        img_t t;
        if (d == md || !desc_ok(d, &t, 320, 160))
            continue;
        s32 diff = (s32)(t.w * im[0].h) - (s32)(t.h * im[0].w);
        if (diff < 0)
            diff = -diff;
        if ((u32)diff > im[0].w * im[0].h / 100)
            continue;
        int bad = 0;
        for (u32 q = 0; q < n; q++)
            bad |= img_overlap(&t, &im[q]);
        if (bad)
            continue;
        im[n++] = t;
    }
    int work_ok = j->work && !((u32)j->work & 3) && ram_ok((u32)j->work, WORK_LEN);
    u32 *e6 = j->e6, wh = im[0].w | (im[0].h << 16);
    int e6_ok = e6 && !((u32)e6 & 3) && ram_ok((u32)e6, 16);
    u32 cx0, cy0, caw, cah;                     /* V23：主图裁不裁 */
    int crop = crop_rect(im[0].w, im[0].h, j->aspect, &cx0, &cy0, &caw, &cah);
    u32 seed = mix(j->year * 535680u + j->mon * 44640u + j->day * 1440u + j->hour * 60u + j->min) ^
               mix(j->sec * 1000u + j->ms + 0x1234567u);
    for (u32 q = 0; q < n; q++) {
        const img_t *m = &im[q];
        u32 a = 256;
        if (q) {
            a = isqrt((m->w << 16) / im[0].w);
            a = a < 64 ? 64 : a > 256 ? 256 : a;
        }
        j->flush(m->y, ylen(m));
        j->flush(m->c, clen(m));
        if (!q && e6_ok) {                 /* 2 秒内同一张（尺寸 + 指纹）已经处理过：整张不动 */
            u32 hv = fp(m);
            if (e6[1] == wh && e6[2] == hv && j->now - e6[3] < E6_MS && e6[0] == (E6_MAGIC ^ wh ^ hv ^ e6[3]))
                return j->result = 0xE6;
        }
        process(m, j, (s32)a, seed, work_ok, !q && crop);
        j->flush(m->y, ylen(m));
        j->flush(m->c, clen(m));
    }
    if (e6_ok) {
        u32 hv = fp(&im[0]);
        e6[1] = wh;
        e6[2] = hv;
        e6[3] = j->now;
        e6[0] = E6_MAGIC ^ wh ^ hv ^ j->now;
    }
    if (crop) {                                 /* V23：主图描述符挪到裁切框（行宽不变）；编码完 tex_uncrop 改回 */
        u32 *yc = (u32 *)(md + 4);
        u16 *wh = (u16 *)(md + 0x10);
        yc[0] = (u32)im[0].y + cy0 * im[0].s + cx0;
        yc[1] = (u32)im[0].c + (im[0].fmt == 1 ? cy0 : cy0 / 2) * im[0].s + cx0;
        wh[0] = (u16)caw;
        wh[1] = (u16)cah;
        j->crop_wh = caw | (cah << 16);
        j->crop_orig = im[0].w | (im[0].h << 16);
    }
    return j->result = 0xA0 | (work_ok ? 1u : 0u) | (n << 8) | (crop ? 0x10000u : 0u);
}

/* V11（在 src/tex_fx10.c 上改，V10 那份不动；参考模型 tools/tex_model11.py，reports/v11-plan.md 第 6–8 节）：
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
#define WORK_LEN (HDF_LEN + COLQ_LEN + KA_LEN + GX_LEN)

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
} job_t;

_Static_assert(__builtin_offsetof(job_t, grain) == 0x04, "job");
_Static_assert(__builtin_offsetof(job_t, year) == 0x14, "job");
_Static_assert(__builtin_offsetof(job_t, tab) == 0x30, "job");
_Static_assert(__builtin_offsetof(job_t, result) == 0x3C, "job");
_Static_assert(__builtin_offsetof(job_t, dir) == 0x58, "job");
_Static_assert(__builtin_offsetof(job_t, film) == 0x64, "job");
_Static_assert(__builtin_offsetof(job_t, vig) == 0x68, "job");
_Static_assert(sizeof(job_t) == 0x6C, "job");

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

static void fill(u8 *p, u32 v, u32 n)
{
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
} grain_t;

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
        for (u32 x = s; x < xm; x++) {
            s32 v = r[x];
            s32 d = (ta[x] * KA[v] + (1 << 19)) >> 20;
            v += d;
            r[x] = (u8)(v < 0 ? 0 : v > 255 ? 255 : v);
        }
        for (u32 x = xm; x < e; x++) {
            s32 v = r[x];
            s32 d = (tb[x] * KA[v] + (1 << 19)) >> 20;
            v += d;
            r[x] = (u8)(v < 0 ? 0 : v > 255 ? 255 : v);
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
    t.Hh = j->tab + T_HALO;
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

/* ------------------------------------------------------------------ 时间戳（V11） */
enum { APOS = 10, COLON = 11, BLANK = 12, GAP = 13 };

typedef struct {
    s32 H, W, r, k, adv, gap, P, PW, CW, RG;
} geo_t;

/* 段：两头 45° 斜切的长六边形。e = 离中轴的距离 + 出头量；返回 e²（和 tools/tex_model11.py glyph_d2 一致） */
static u32 dh2(s32 px, s32 py, s32 x1, s32 x2, s32 y)
{
    s32 out = px < x1 ? x1 - px : px > x2 ? px - x2 : 0, dy = py - y;
    s32 e = (dy < 0 ? -dy : dy) + out;
    return (u32)(e * e);
}

static u32 dv2(s32 px, s32 py, s32 x, s32 y1, s32 y2)
{
    s32 out = py < y1 ? y1 - py : py > y2 ? py - y2 : 0, dx = px - x;
    s32 e = (dx < 0 ? -dx : dx) + out;
    return (u32)(e * e);
}

static u32 umin(u32 a, u32 b) { return a < b ? a : b; }

static u32 glyph_d2(u32 code, s32 X, s32 px, s32 py, const geo_t *g)
{
    static const u8 SEG7[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
    u32 best = 0x80000000u;
    if (code < 10) {
        u32 m = SEG7[code];
        s32 L = X + g->r, R = X + g->W - g->r, T = g->r, M = g->H / 2, B = g->H - g->r, k = g->k;
        if (m & 1)
            best = umin(best, dh2(px, py, L + k, R - k, T));
        if (m & 2)
            best = umin(best, dv2(px, py, R, T + k, M - k));
        if (m & 4)
            best = umin(best, dv2(px, py, R, M + k, B - k));
        if (m & 8)
            best = umin(best, dh2(px, py, L + k, R - k, B));
        if (m & 16)
            best = umin(best, dv2(px, py, L, M + k, B - k));
        if (m & 32)
            best = umin(best, dv2(px, py, L, T + k, M - k));
        if (m & 64)
            best = umin(best, dh2(px, py, L + k, R - k, M));
    } else if (code == APOS) {
        s32 y1 = g->H * 24 / 100, y2 = g->H * 46 / 100;
        best = umin(dv2(px, py, X + g->H * 8 / 100, y1, y2), dv2(px, py, X + g->H * 50 / 100, y1, y2));
    } else if (code == COLON) {
        s32 cx = X + g->CW / 2, a = g->H * 30 / 100, b = g->H * 72 / 100;
        best = umin(dv2(px, py, cx, a, a), dv2(px, py, cx, b, b));
    }
    return best;
}

#define STAMP_GLOW 150
/* 颜色 = tools/tex_model11.py ycc(STAMP_RGB) / ycc(STAMP_CORE_RGB)（构建时 build_tex 核对） */
#define STAMP_Y 165
#define STAMP_CB 77
#define STAMP_CR 170
#define CORE_Y 194
#define CORE_CB 73
#define CORE_CR 161

typedef struct {
    geo_t g;
    u32 n;
    u8 code[16];
    s32 X[16], wid[16];
    s32 ox, oy, R0s, R1s, RGs, RCs, invc, invg, invk;
} stamp_t;

/* → 低 16 位 = 不透明度 w（0..256），高 16 位 = 字芯权重 cw（0..256） */
static u32 stamp_w(const stamp_t *st, s32 x, s32 y)
{
    s32 RG = st->g.RG;
    s32 qx = 4 * (x - st->ox) + 2, qy = 4 * (y - st->oy) + 2;
    u32 best = 0x80000000u;
    for (u32 k = 0; k < st->n; k++) {
        u32 c = st->code[k];
        if (c == GAP || c == BLANK)
            continue;
        if (qx < st->X[k] - RG || qx > st->X[k] + st->wid[k] + RG)
            continue;
        best = umin(best, glyph_d2(c, st->X[k], qx, qy, &st->g));
    }
    if (best >= (u32)st->RGs)
        return 0;
    s32 a, d = (s32)best;
    if (d <= st->R0s)
        a = 256;
    else if (d >= st->R1s)
        a = 0;
    else
        a = ((st->R1s - d) * st->invc) >> 16;
    a = a < 0 ? 0 : a > 256 ? 256 : a;
    s32 tg = 256 - ((d * st->invg) >> 16);
    tg = tg < 0 ? 0 : tg > 256 ? 256 : tg;
    s32 ag = (((tg * tg) >> 8) * tg) >> 8;      /* 三次方衰减：辉光边缘柔 */
    u32 w = (u32)(256 - (((256 - ((STAMP_GLOW * ag) >> 8)) * (256 - a)) >> 8));
    s32 cw = 0;
    if (d < st->RCs) {
        cw = 256 - ((d * st->invk) >> 16);
        cw = cw < 0 ? 0 : cw > 256 ? 256 : cw;
    }
    return w | ((u32)cw << 16);
}

typedef struct {
    s32 bx0, bx1, by0, by1;
} sbox_t;

/* 时间戳准备：字形几何、位置、要画的范围（偶数对齐，都在有效画面里）。返回 0 = 不画 */
static u32 stamp_prep(const job_t *j, u32 ux0, u32 uy0, u32 uaw, u32 uah, stamp_t *stp, sbox_t *bx)
{
    s32 x0 = (s32)ux0, y0 = (s32)uy0, aw = (s32)uaw, ah = (s32)uah;
    u32 yy = j->year, mo = j->mon, d = j->day, hh = j->hour, mi = j->min;
    if (yy < 2000 || yy > 2099 || mo < 1 || mo > 12 || d < 1 || d > 31 || hh > 23 || mi > 59)
        return 0;
    s32 S = aw < ah ? aw : ah;
    s32 dh = (S * 25 + 500) / 1000;
    if (dh < 8)
        return 0;
    stamp_t *st = stp;
    geo_t *g = &st->g;
    g->H = 4 * dh;
    g->W = g->H * 63 / 100;
    g->r = g->H * 7 / 100 > 2 ? g->H * 7 / 100 : 2;
    g->k = g->H * 7 / 100 > 1 ? g->H * 7 / 100 : 1;
    g->adv = g->H * 87 / 100;
    g->gap = g->H * 52 / 100;
    g->P = g->H * 70 / 100;
    g->PW = g->H * 58 / 100;
    g->CW = g->H * 40 / 100;
    g->RG = g->r + g->H * 30 / 100;

    u8 *cd = st->code;
    u32 n = 0;
    cd[n++] = APOS;
    cd[n++] = (u8)((yy % 100) / 10);
    cd[n++] = (u8)(yy % 10);
    cd[n++] = GAP;
    cd[n++] = (u8)(mo / 10);
    cd[n++] = (u8)(mo % 10);
    cd[n++] = GAP;
    cd[n++] = (u8)(d / 10);
    cd[n++] = (u8)(d % 10);
    if (j->stamp == 2) {
        cd[n++] = GAP;
        cd[n++] = GAP;
        cd[n++] = (u8)(hh / 10);
        cd[n++] = (u8)(hh % 10);
        cd[n++] = COLON;
        cd[n++] = (u8)(mi / 10);
        cd[n++] = (u8)(mi % 10);
    }
    st->n = n;
    s32 x = 0;
    for (u32 k = 0; k < n; k++) {
        st->X[k] = x;
        if (cd[k] < 10 || cd[k] == BLANK) {
            st->wid[k] = g->W;
            x += g->adv;
        } else if (cd[k] == GAP) {
            st->wid[k] = 0;
            x += g->gap;
        } else if (cd[k] == APOS) {
            st->wid[k] = g->PW;
            x += g->P;
        } else {
            st->wid[k] = g->CW;
            x += g->CW;
        }
    }
    s32 tw = st->X[n - 1] + st->wid[n - 1];
    s32 right = (S * 187 + 500) / 1000, bottom = (S * 90 + 500) / 1000;
    st->ox = x0 + aw - right - (tw + 3) / 4;
    st->oy = y0 + ah - bottom - dh;
    if (st->ox < x0 + dh || st->oy < y0 + dh)
        return 0;
    s32 RG = g->RG, R1 = g->r + 2, R0 = g->r - 2 > 0 ? g->r - 2 : 0, RC = g->r / 2 > 1 ? g->r / 2 : 1;
    st->R1s = R1 * R1;
    st->R0s = R0 * R0;
    st->RGs = RG * RG;
    st->RCs = RC * RC;
    st->invc = (256 << 16) / (st->R1s - st->R0s);
    st->invg = (256 << 16) / st->RGs;
    st->invk = (256 << 16) / st->RCs;

    s32 ext = RG / 4 + 2;
    s32 bx0 = st->ox - ext, bx1 = st->ox + (tw + 3) / 4 + ext;
    s32 by0 = st->oy - ext, by1 = st->oy + dh + ext;
    if (bx0 < x0)
        bx0 = x0;
    if (bx1 > x0 + aw)
        bx1 = x0 + aw;
    if (by0 < y0)
        by0 = y0;
    if (by1 > y0 + ah)
        by1 = y0 + ah;
    bx0 &= ~1;
    by0 &= ~1;
    bx1 = (bx1 + 1) & ~1;
    by1 = (by1 + 1) & ~1;

    bx->bx0 = bx0;
    bx->bx1 = bx1;
    bx->by0 = by0;
    bx->by1 = by1;
    return 1;
}

/* 时间戳：按准备好的范围画（Y 和色度） */
static void stamp_draw(const img_t *m, const stamp_t *stp, const sbox_t *bx)
{
    const stamp_t *st = stp;
    s32 bx0 = bx->bx0, bx1 = bx->bx1, by0 = bx->by0, by1 = bx->by1;
    static const s32 YO = STAMP_Y, CBO = STAMP_CB, CRO = STAMP_CR, YB = CORE_Y, CBB = CORE_CB, CRB = CORE_CR;
    for (s32 y = by0; y < by1; y += 2) {
        u8 *r0 = m->y + y * m->s, *r1 = r0 + m->s;
        u8 *c0 = m->fmt == 1 ? m->c + y * m->s : m->c + (y / 2) * m->s, *c1 = c0 + m->s;
        for (s32 xx = bx0; xx < bx1; xx += 2) {
            u32 p00 = stamp_w(st, xx, y), p01 = stamp_w(st, xx + 1, y);
            u32 p10 = stamp_w(st, xx, y + 1), p11 = stamp_w(st, xx + 1, y + 1);
            if (!(p00 | p01 | p10 | p11))
                continue;
            s32 w00 = (s32)(p00 & 0xFFFF), w01 = (s32)(p01 & 0xFFFF), w10 = (s32)(p10 & 0xFFFF), w11 = (s32)(p11 & 0xFFFF);
            s32 k00 = (s32)(p00 >> 16), k01 = (s32)(p01 >> 16), k10 = (s32)(p10 >> 16), k11 = (s32)(p11 >> 16);
            s32 v, t;
            v = r0[xx]; t = YO + (((YB - YO) * k00) >> 8); r0[xx] = (u8)(v + (((t - v) * w00 + 128) >> 8));
            v = r0[xx + 1]; t = YO + (((YB - YO) * k01) >> 8); r0[xx + 1] = (u8)(v + (((t - v) * w01 + 128) >> 8));
            v = r1[xx]; t = YO + (((YB - YO) * k10) >> 8); r1[xx] = (u8)(v + (((t - v) * w10 + 128) >> 8));
            v = r1[xx + 1]; t = YO + (((YB - YO) * k11) >> 8); r1[xx + 1] = (u8)(v + (((t - v) * w11 + 128) >> 8));
            if (m->fmt == 1) {
                s32 wa = (w00 + w01 + 1) >> 1, wb = (w10 + w11 + 1) >> 1;
                s32 ka = (k00 + k01 + 1) >> 1, kb = (k10 + k11 + 1) >> 1;
                v = c0[xx]; t = CBO + (((CBB - CBO) * ka) >> 8); c0[xx] = (u8)(v + (((t - v) * wa + 128) >> 8));
                v = c0[xx + 1]; t = CRO + (((CRB - CRO) * ka) >> 8); c0[xx + 1] = (u8)(v + (((t - v) * wa + 128) >> 8));
                v = c1[xx]; t = CBO + (((CBB - CBO) * kb) >> 8); c1[xx] = (u8)(v + (((t - v) * wb + 128) >> 8));
                v = c1[xx + 1]; t = CRO + (((CRB - CRO) * kb) >> 8); c1[xx + 1] = (u8)(v + (((t - v) * wb + 128) >> 8));
            } else {
                s32 wc = (w00 + w01 + w10 + w11 + 2) >> 2, kc = (k00 + k01 + k10 + k11 + 2) >> 2;
                v = c0[xx]; t = CBO + (((CBB - CBO) * kc) >> 8); c0[xx] = (u8)(v + (((t - v) * wc + 128) >> 8));
                v = c0[xx + 1]; t = CRO + (((CRB - CRO) * kc) >> 8); c0[xx + 1] = (u8)(v + (((t - v) * wc + 128) >> 8));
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
static void process(const img_t *m, const job_t *j, s32 a256, u32 seed, int work_ok)
{
    u32 x0, y0, aw, ah;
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
    sbox_t sb;
    int do_st = j->stamp && stamp_prep(j, x0, y0, aw, ah, &st, &sb);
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
    }
    if (!(do_hdf | do_vig | do_st | do_gr))
        return;
    /* 时间戳块（相对有效画面）：没有时间戳 = 空块 */
    u32 sy0 = do_st ? (u32)sb.by0 - y0 : ah, sy1 = do_st ? (u32)sb.by1 - y0 : ah;
    u32 sx0 = do_st ? (u32)sb.bx0 - x0 : 0, sx1 = do_st ? (u32)sb.bx1 - x0 : 0;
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
            stamp_draw(m, &st, &sb);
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
        process(m, j, (s32)a, seed, work_ok);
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
    return j->result = 0xA0 | (work_ok ? 1u : 0u) | (n << 8);
}

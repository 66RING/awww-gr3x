/* V10（在 src/tex_fx9.c 上改）：主图地址 / 行宽只要求偶数（机内 1:1、裁切变焦时 V9 判 E4）；颗粒表换成 V10 的。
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
#define P_HDF_S 0               /* HDF 晕光强度 /256，3 档 */
#define P_HDF_SIG 3             /* HDF 晕开半径（σ，有效画面长边的万分之几），3 档 */
#define P_HALO_SIG 6            /* 红晕半径 */
#define P_HALO_YL 7             /* 红晕加亮 /256 */
#define P_HALO_CB 8             /* 红晕颜色 Cb、Cr */
#define P_HALO_CR 9

#define WORK_LEN 98304u
#define MAP_CAP (WORK_LEN - 4096u)
#define ACC_OFF (WORK_LEN - 4096u) /* u16 x 1024：格子图一行的累加 */
#define LINE_OFF (WORK_LEN - 2048u) /* u8 x 2048：模糊用的一行 / 一列 */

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
} job_t;

_Static_assert(__builtin_offsetof(job_t, grain) == 0x04, "job");
_Static_assert(__builtin_offsetof(job_t, year) == 0x14, "job");
_Static_assert(__builtin_offsetof(job_t, tab) == 0x30, "job");
_Static_assert(__builtin_offsetof(job_t, result) == 0x3C, "job");
_Static_assert(__builtin_offsetof(job_t, dir) == 0x58, "job");
_Static_assert(__builtin_offsetof(job_t, film) == 0x64, "job");
_Static_assert(sizeof(job_t) == 0x68, "job");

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
static void grain(const img_t *m, const job_t *j, u32 x0, u32 y0, u32 aw, u32 ah, s32 a256, u32 seed)
{
    const s8 *tile = (const s8 *)(j->tab + T_TILE);
    const s16 *K = (const s16 *)(j->tab + T_K) + (j->grain - 1) * 256;
    for (u32 by = 0; by < ah; by += 128) {
        u32 ye = by + 128 < ah ? by + 128 : ah;
        for (u32 bx = 0; bx < aw; bx += 128) {
            u32 xe = bx + 128 < aw ? bx + 128 : aw;
            u32 h = mix(seed ^ ((bx >> 7) * 0x9E3779B1u) ^ ((by >> 7) * 0x85EBCA77u));
            u32 ox = h & 255, oy = (h >> 8) & 255;
            for (u32 y = by; y < ye; y++) {
                u8 *r = m->y + (y0 + y) * m->s + x0;
                const s8 *t = tile + (((y + oy) & 255) << 8);
                for (u32 x = bx; x < xe; x++) {
                    s32 v = r[x];
                    s32 d = (t[(x + ox) & 255] * K[v] * a256 + (1 << 19)) >> 20;
                    v += d;
                    r[x] = (u8)(v < 0 ? 0 : v > 255 ? 255 : v);
                }
            }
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

/* 第 y 行（有效画面里）的纵向插值：V[i] = 两行格子值按 fy 混合（/256）；返回 V 里有没有非 0 */
static u32 map_row(const u8 *M, u32 mw, u32 mh, u32 c, u32 den, const u8 *fxt, u32 y, u16 *V)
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
        u32 v = m0[i] * (256 - fy) + m1[i] * fy;
        V[i] = (u16)v;
        any |= v;
    }
    return any;
}

static void hdf(const img_t *m, const job_t *j, u32 x0, u32 y0, u32 aw, u32 ah)
{
    const u16 *P = (const u16 *)(j->tab + T_PAR);
    u32 k = j->hdf - 1, mw, mh;
    u32 c = hdf_cell(aw, ah, &mw, &mh);
    if (!c)
        return;
    const u8 *H = j->tab + T_H + k * 256, *LT = j->tab + T_LIFT + k * 256;
    u8 *M = j->work, *line = j->work + LINE_OFF;
    u16 *acc = (u16 *)(j->work + ACC_OFF);

    /* 1 + 2. 高光格子图、模糊 */
    hl_map(m, H, x0, y0, aw, ah, c, mw, mh, hdf_radius(P[P_HDF_SIG + k], aw > ah ? aw : ah, c), M, acc, line);

    /* 3. 双线性放大、滤色叠加、抬暗部 */
    u32 den = 2 * c, s256 = P[P_HDF_S + k];
    u8 *fxt = line;                       /* fxt[余数] = 余数 * 256 / den */
    u16 *V = acc;
    for (u32 q = 0; q < den; q++)
        fxt[q] = (u8)((q * 256) / den);
    for (u32 y = 0; y < ah; y++) {
        u32 any = map_row(M, mw, mh, c, den, fxt, y, V);
        u8 *row = m->y + (y0 + y) * m->s + x0;
        if (!any) {
            for (u32 x = 0; x < aw; x++)
                row[x] = LT[row[x]];
            continue;
        }
        u32 x = 0;
        for (; x < aw && 2 * x + 1 <= c; x++) {          /* num ≤ 0：夹在第 0 格 */
            u32 Y = row[x], G = ((u32)(V[0] >> 8) * s256) >> 8;
            row[x] = LT[Y + (((255 - Y) * G + 128) >> 8)];
        }
        if (x < aw) {
            /* 按格子分段：一段里 i0 不变（rem 每像素加 2，到 den 换下一格）。两端格子值都是 0 的段 G = 0，只做暗部抬升 */
            u32 num2 = 2 * x + 1 - c, i0 = num2 / den, rem = num2 % den;
            while (x < aw) {
                if (i0 >= mw - 1) {                       /* 最后一格往右：夹在最后一格 */
                    u32 G = ((u32)(V[mw - 1] >> 8) * s256) >> 8;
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
                    for (u32 q = rem; x < e; x++, q += 2) {
                        u32 f = fxt[q], g = (va * (256 - f) + vb * f) >> 16;
                        u32 Y = row[x], G = (g * s256) >> 8;
                        row[x] = LT[Y + (((255 - Y) * G + 128) >> 8)];
                    }
                }
                rem += 2 * n - den;                       /* 只在 x < aw 时还用得到：此时正好走完这一段 */
                i0++;
            }
        }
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
        if (!map_row(M, mw, mh, c, den, fxt, y, V))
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

/* ------------------------------------------------------------------ 时间戳 */
enum { APOS = 10, COLON = 11, BLANK = 12, GAP = 13 };

typedef struct {
    s32 H, W, r, k, adv, gap, P, RG;
} geo_t;

static u32 dh2(s32 px, s32 py, s32 x1, s32 x2, s32 y)
{
    s32 dx = px < x1 ? x1 - px : px > x2 ? px - x2 : 0, dy = py - y;
    return (u32)(dx * dx + dy * dy);
}

static u32 dv2(s32 px, s32 py, s32 x, s32 y1, s32 y2)
{
    s32 dy = py < y1 ? y1 - py : py > y2 ? py - y2 : 0, dx = px - x;
    return (u32)(dx * dx + dy * dy);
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
        best = dv2(px, py, X + g->P / 2, g->r, g->H * 22 / 100);
    } else if (code == COLON) {
        s32 cx = X + g->P / 2, a = g->H * 30 / 100, b = g->H * 72 / 100;
        best = umin(dv2(px, py, cx, a, a), dv2(px, py, cx, b, b));
    }
    return best;
}

typedef struct {
    geo_t g;
    u32 n;
    u8 code[16];
    s32 X[16], wid[16];
    s32 ox, oy, R0s, R1s, RGs, invc, invg;
} stamp_t;

static u32 stamp_w(const stamp_t *st, s32 x, s32 y)
{
    s32 H = st->g.H, RG = st->g.RG;
    s32 qx = 4 * (x - st->ox) + 2, qy = 4 * (y - st->oy) + 2;
    qx -= ((H - qy) * 15) >> 7;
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
    s32 ag = (tg * tg) >> 8;
    return (u32)(256 - (((256 - ((90 * ag) >> 8)) * (256 - a)) >> 8));
}

/* 相机方向 → "转正以后"的显示坐标（dir：1 = 机顶朝左，显示时顺时针转 90°；3 = 机顶朝右，逆时针 90°；2 = 倒置；其余 = 横拍）
 * 1：X = h-1-y, Y = x；3：X = y, Y = w-1-x；2：X = w-1-x, Y = h-1-y */
static u32 stamp_px(const stamp_t *st, u32 dir, s32 w, s32 h, s32 x, s32 y)
{
    if (dir == 1)
        return stamp_w(st, h - 1 - y, x);
    if (dir == 3)
        return stamp_w(st, y, w - 1 - x);
    if (dir == 2)
        return stamp_w(st, w - 1 - x, h - 1 - y);
    return stamp_w(st, x, y);
}

static void stamp(const img_t *m, const job_t *j, u32 ix0, u32 iy0, u32 iaw, u32 iah)
{
    u32 dir = j->dir;
    s32 w = (s32)m->w, h = (s32)m->h;
    if (dir != 1 && dir != 2 && dir != 3)
        dir = 0;
    /* 有效画面换到显示坐标 */
    u32 x0 = ix0, y0 = iy0, aw = iaw, ah = iah;
    if (dir == 1) {
        x0 = (u32)h - iy0 - iah; y0 = ix0; aw = iah; ah = iaw;
    } else if (dir == 3) {
        x0 = iy0; y0 = (u32)w - ix0 - iaw; aw = iah; ah = iaw;
    } else if (dir == 2) {
        x0 = (u32)w - ix0 - iaw; y0 = (u32)h - iy0 - iah;
    }
    u32 yy = j->year, mo = j->mon, d = j->day, hh = j->hour, mi = j->min;
    if (yy < 2000 || yy > 2099 || mo < 1 || mo > 12 || d < 1 || d > 31 || hh > 23 || mi > 59)
        return;
    s32 dh = (s32)(((m->w < m->h ? m->w : m->h) * 46 + 500) / 1000);
    if (dh < 12)
        return;
    stamp_t st;
    geo_t *g = &st.g;
    g->H = 4 * dh;
    g->W = g->H * 55 / 100;
    g->r = g->H * 7 / 100 > 4 ? g->H * 7 / 100 : 4;
    g->k = g->H * 5 / 100;
    g->adv = g->H * 78 / 100;
    g->gap = g->H * 40 / 100;
    g->P = g->H * 34 / 100;
    g->RG = g->r + g->H * 28 / 100;

    u8 *cd = st.code;
    u32 n = 0;
    cd[n++] = APOS;
    cd[n++] = (u8)((yy % 100) / 10);
    cd[n++] = (u8)(yy % 10);
    cd[n++] = GAP;
    cd[n++] = (u8)(mo >= 10 ? mo / 10 : BLANK);
    cd[n++] = (u8)(mo % 10);
    cd[n++] = GAP;
    cd[n++] = (u8)(d >= 10 ? d / 10 : BLANK);
    cd[n++] = (u8)(d % 10);
    if (j->stamp == 2) {
        cd[n++] = GAP;
        cd[n++] = GAP;
        cd[n++] = (u8)(hh >= 10 ? hh / 10 : BLANK);
        cd[n++] = (u8)(hh % 10);
        cd[n++] = COLON;
        cd[n++] = (u8)(mi / 10);
        cd[n++] = (u8)(mi % 10);
    }
    st.n = n;
    s32 x = 0;
    for (u32 k = 0; k < n; k++) {
        st.X[k] = x;
        if (cd[k] < 10 || cd[k] == BLANK) {
            st.wid[k] = g->W;
            x += g->adv;
        } else if (cd[k] == GAP) {
            st.wid[k] = 0;
            x += g->gap;
        } else {
            st.wid[k] = g->P;
            x += g->P;
        }
    }
    s32 tw = st.X[n - 1] + st.wid[n - 1];
    s32 right = dh * 140 / 100, bottom = dh * 110 / 100;
    st.ox = (s32)(x0 + aw) - right - (tw + 3) / 4;
    st.oy = (s32)(y0 + ah) - bottom - dh;
    if (st.ox < (s32)x0 + dh || st.oy < (s32)y0 + dh)
        return;
    s32 RG = g->RG, R1 = g->r + 2, R0 = g->r - 2 > 0 ? g->r - 2 : 0;
    st.R1s = R1 * R1;
    st.R0s = R0 * R0;
    st.RGs = RG * RG;
    st.invc = (256 << 16) / (st.R1s - st.R0s);
    st.invg = (256 << 16) / st.RGs;

    s32 ext = RG / 4 + 2;
    s32 bx0 = st.ox - ext, bx1 = st.ox + (tw + g->H * 15 / 128 + RG + 3) / 4 + ext;
    s32 by0 = st.oy - ext, by1 = st.oy + dh + ext;
    if (bx0 < (s32)x0)
        bx0 = (s32)x0;
    if (bx1 > (s32)(x0 + aw))
        bx1 = (s32)(x0 + aw);
    if (by0 < (s32)y0)
        by0 = (s32)y0;
    if (by1 > (s32)(y0 + ah))
        by1 = (s32)(y0 + ah);
    /* 显示坐标里的范围换回图像坐标 */
    s32 t0 = bx0, t1 = bx1;
    if (dir == 1) {
        bx0 = by0; bx1 = by1; by0 = h - t1; by1 = h - t0;
    } else if (dir == 3) {
        bx0 = w - by1; bx1 = w - by0; by0 = t0; by1 = t1;
    } else if (dir == 2) {
        bx0 = w - t1; bx1 = w - t0; t0 = by0; by0 = h - by1; by1 = h - t0;
    }
    bx0 &= ~1;
    by0 &= ~1;
    bx1 = (bx1 + 1) & ~1;
    by1 = (by1 + 1) & ~1;

    static const u8 YO = 155, CBO = 61, CRO = 199;
    for (s32 y = by0; y < by1; y += 2) {
        u8 *r0 = m->y + y * m->s, *r1 = r0 + m->s;
        u8 *c0 = m->fmt == 1 ? m->c + y * m->s : m->c + (y / 2) * m->s, *c1 = c0 + m->s;
        for (s32 xx = bx0; xx < bx1; xx += 2) {
            u32 w00 = stamp_px(&st, dir, w, h, xx, y), w01 = stamp_px(&st, dir, w, h, xx + 1, y);
            u32 w10 = stamp_px(&st, dir, w, h, xx, y + 1), w11 = stamp_px(&st, dir, w, h, xx + 1, y + 1);
            if (!(w00 | w01 | w10 | w11))
                continue;
            s32 v;
            v = r0[xx]; r0[xx] = (u8)(v + (((YO - v) * (s32)w00 + 128) >> 8));
            v = r0[xx + 1]; r0[xx + 1] = (u8)(v + (((YO - v) * (s32)w01 + 128) >> 8));
            v = r1[xx]; r1[xx] = (u8)(v + (((YO - v) * (s32)w10 + 128) >> 8));
            v = r1[xx + 1]; r1[xx + 1] = (u8)(v + (((YO - v) * (s32)w11 + 128) >> 8));
            if (m->fmt == 1) {
                s32 wa = (s32)((w00 + w01 + 1) >> 1), wb = (s32)((w10 + w11 + 1) >> 1);
                v = c0[xx]; c0[xx] = (u8)(v + (((CBO - v) * wa + 128) >> 8));
                v = c0[xx + 1]; c0[xx + 1] = (u8)(v + (((CRO - v) * wa + 128) >> 8));
                v = c1[xx]; c1[xx] = (u8)(v + (((CBO - v) * wb + 128) >> 8));
                v = c1[xx + 1]; c1[xx + 1] = (u8)(v + (((CRO - v) * wb + 128) >> 8));
            } else {
                s32 wc = (s32)((w00 + w01 + w10 + w11 + 2) >> 2);
                v = c0[xx]; c0[xx] = (u8)(v + (((CBO - v) * wc + 128) >> 8));
                v = c0[xx + 1]; c0[xx + 1] = (u8)(v + (((CRO - v) * wc + 128) >> 8));
            }
        }
    }
}

/* ------------------------------------------------------------------ 入口 */
static void process(const img_t *m, const job_t *j, s32 a256, u32 seed, int work_ok)
{
    u32 x0, y0, aw, ah;
    active_rect(m->w, m->h, j->aspect, &x0, &y0, &aw, &ah);
    if (j->aspect)
        bars(m, x0, y0, aw, ah);
    if ((j->film == FILM_HALO_A || j->film == FILM_HALO_B) && work_ok)
        halo(m, j, x0, y0, aw, ah);
    if (j->hdf && work_ok)
        hdf(m, j, x0, y0, aw, ah);
    if (j->stamp)
        stamp(m, j, x0, y0, aw, ah);
    if (j->grain)
        grain(m, j, x0, y0, aw, ah, a256, seed);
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
    if (j->grain > 3 || j->hdf > 3 || j->stamp > 2 || j->aspect > 7)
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

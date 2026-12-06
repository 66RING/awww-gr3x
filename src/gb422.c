/* V28 关机图导入转码：4:4:4 baseline JPEG → 4:2:2 baseline JPEG。
 * 原因（机主 2026-12-05 真机）：原厂关机画图用的解码器只认相机自己那种色度采样（原厂图 4:2:0、本机照片内嵌预览 4:2:2），
 * 修图软件「高质量」导出的 4:4:4 解不出来 → 关机那一下停在取景画面；AWWW 菜单预览用的是自己的 jd12，所以预览正常。
 * 机主在电脑上转成 4:2:2 后真机全部正常。这里让相机导入时自己转。
 *
 * gb422_need(a, n)：a[0..n) 是 gb_extract 认过的 720x480 baseline JPEG。1 = 要转（三个分量都是 1x1 = 4:4:4），
 *                    0 = 原样用（2x1 = 4:2:2、2x2 = 4:2:0，原厂能解；4:4:0 等少见格式没有样张验证，也交给原厂）。
 * gb422_run(a, n, out, cap, work)：转好写进 out，返回长度；0 = 没转成（调用方原样用原图）。work = gb422_work_bytes() 字节。
 *
 * 做法：在 YCbCr 里转，不经过 RGB（少一次取整损失）。按输入 MCU 行（8 或 16 像素行）解进条带缓冲，
 * 亮度原样、色度横向两两平均（libjpeg h2v1 同样的交替偏置），再按 4:2:2 MCU（16x8）编码。
 * 解码部分照抄 src/jd12.c（libjpeg islow 同一组常数）；编码：libjpeg islow 正向 DCT、标准量化表按质量 92 缩放、
 * 标准哈夫曼表（JPEG 附录 K）。文件结构照机主真机验证过的那 8 张：APP0 JFIF → DQT×2 → SOF0 → DHT×4 → SOS。
 * 不调用任何外部函数、没有可写全局数据（工作区由调用方给）。电脑上同一份 C 当参考（tools/gb422_ref.py）。
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define GT_MAX_W 720
#define GT_MAX_H 480
#define GT_QUALITY 92

typedef struct {
    u8 bits[17];
    u8 vals[256];
    s32 maxcode[18];
    s32 valptr[17];
    u16 mincode[17];
    u8 ok;
} Huff;

typedef struct {
    u8 id, h, v, tq, td, ta;
    s32 pred;
} Comp;

typedef struct {
    const u8 *p, *end;
    u32 acc;
    s32 nbits;
    u8 hit_marker;
} Bits;

typedef struct {
    u8 *p, *end;
    u32 acc;     /* 高位先出 */
    s32 nbits;
    u8 over;
} Out;

typedef struct {
    /* 解码 */
    u16 q[4][64];
    u8 qok[4];
    Huff dc[4], ac[4];
    Comp c[3];
    u32 nc, w, h, hmax, vmax, restart;
    s32 blk[64];
    u8 ys[8 * GT_MAX_W];     /* 条带：8 行 */
    u8 cbs[8 * GT_MAX_W];
    u8 crs[8 * GT_MAX_W];
    /* 编码 */
    u16 eq[2][64];           /* 量化表（自然顺序） */
    u16 ecode[4][256];       /* 0 = 亮度 DC、1 = 亮度 AC、2 = 色度 DC、3 = 色度 AC */
    u8 elen[4][256];
    s32 eblk[64];
    s32 epred[3];
    u8 sblk[64];
} Gt;

u32 gb422_work_bytes(void)
{
    return (u32)sizeof(Gt);
}

static const u8 ZZ422[64] = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};

/* JPEG 附录 K 标准量化表（自然顺序） */
static const u8 STD_QL[64] = {
    16, 11, 10, 16, 24, 40, 51, 61, 12, 12, 14, 19, 26, 58, 60, 55, 14, 13, 16, 24, 40, 57, 69, 56, 14, 17, 22, 29, 51, 87, 80, 62,
    18, 22, 37, 56, 68, 109, 103, 77, 24, 35, 55, 64, 81, 104, 113, 92, 49, 64, 78, 87, 103, 121, 120, 101, 72, 92, 95, 98, 112, 100, 103, 99};
static const u8 STD_QC[64] = {
    17, 18, 24, 47, 99, 99, 99, 99, 18, 21, 26, 66, 99, 99, 99, 99, 24, 26, 56, 99, 99, 99, 99, 99, 47, 66, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99};

/* JPEG 附录 K 标准哈夫曼表：bits[1..16] 然后 vals */
static const u8 DC_L_BITS[17] = {0, 0, 1, 5, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0};
static const u8 DC_C_BITS[17] = {0, 0, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0};
static const u8 DC_VALS[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static const u8 AC_L_BITS[17] = {0, 0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 0x7d};
static const u8 AC_L_VALS[162] = {
    0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12, 0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07, 0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xa1,
    0x08, 0x23, 0x42, 0xb1, 0xc1, 0x15, 0x52, 0xd1, 0xf0, 0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0a, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x25, 0x26,
    0x27, 0x28, 0x29, 0x2a, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x53, 0x54, 0x55, 0x56,
    0x57, 0x58, 0x59, 0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x83, 0x84, 0x85,
    0x86, 0x87, 0x88, 0x89, 0x8a, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa,
    0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6,
    0xd7, 0xd8, 0xd9, 0xda, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9,
    0xfa};
static const u8 AC_C_BITS[17] = {0, 0, 2, 1, 2, 4, 4, 3, 4, 7, 5, 4, 4, 0, 1, 2, 0x77};
static const u8 AC_C_VALS[162] = {
    0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21, 0x31, 0x06, 0x12, 0x41, 0x51, 0x07, 0x61, 0x71, 0x13, 0x22, 0x32, 0x81, 0x08, 0x14, 0x42,
    0x91, 0xa1, 0xb1, 0xc1, 0x09, 0x23, 0x33, 0x52, 0xf0, 0x15, 0x62, 0x72, 0xd1, 0x0a, 0x16, 0x24, 0x34, 0xe1, 0x25, 0xf1, 0x17, 0x18, 0x19,
    0x1a, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x53, 0x54, 0x55,
    0x56, 0x57, 0x58, 0x59, 0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x82, 0x83,
    0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8,
    0xa9, 0xaa, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4,
    0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9,
    0xfa};

static u32 be16(const u8 *p)
{
    return ((u32)p[0] << 8) | p[1];
}

static void zero(void *d, u32 n)
{
    u8 *p = (u8 *)d;
    while (n--)
        *p++ = 0;
}

/* ---------------- 解码（照抄 jd12.c） ---------------- */

static int build_huff(Huff *t)
{
    s32 code = 0, k = 0;
    for (int l = 1; l <= 16; l++) {
        t->valptr[l] = k;
        t->mincode[l] = (u16)code;
        code += t->bits[l];
        k += t->bits[l];
        t->maxcode[l] = t->bits[l] ? code - 1 : -1;
        if (code > (1 << l))
            return 0;
        code <<= 1;
    }
    t->maxcode[17] = 0x7FFFFFFF;
    if (k > 256)
        return 0;
    t->ok = 1;
    return 1;
}

static void fill(Bits *b)
{
    while (b->nbits <= 24) {
        u32 c = 0;
        if (!b->hit_marker && b->p < b->end) {
            c = *b->p;
            if (c == 0xFF) {
                u32 n = b->p + 1 < b->end ? b->p[1] : 0xD9;
                if (n == 0x00) {
                    b->p += 2;
                } else {
                    b->hit_marker = 1;
                    c = 0;
                }
            } else {
                b->p++;
            }
        }
        b->acc |= c << (24 - b->nbits);
        b->nbits += 8;
    }
}

static u32 getbits(Bits *b, s32 n)
{
    if (n == 0)
        return 0;
    fill(b);
    u32 v = b->acc >> (32 - n);
    b->acc <<= n;
    b->nbits -= n;
    return v;
}

static s32 decode_huff(Bits *b, const Huff *t)
{
    fill(b);
    s32 code = 0;
    for (int l = 1; l <= 16; l++) {
        code = (code << 1) | (s32)(b->acc >> 31);
        b->acc <<= 1;
        b->nbits--;
        if (t->bits[l] && code <= t->maxcode[l])
            return t->vals[t->valptr[l] + code - t->mincode[l]];
    }
    return -1;
}

static s32 extend(u32 v, s32 s)
{
    if (s == 0)
        return 0;
    return v < (1u << (s - 1)) ? (s32)v - (1 << s) + 1 : (s32)v;
}

static u8 clamp8(s32 v)
{
    return v < 0 ? 0 : v > 255 ? 255 : (u8)v;
}

#define FIX_0_298631336 2446
#define FIX_0_390180644 3196
#define FIX_0_541196100 4433
#define FIX_0_765366865 6270
#define FIX_0_899976223 7373
#define FIX_1_175875602 9633
#define FIX_1_501321110 12299
#define FIX_1_847759065 15137
#define FIX_1_961570560 16069
#define FIX_2_053119869 16819
#define FIX_2_562915447 20995
#define FIX_3_072711026 25172

static void idct_1d(s32 *d0, s32 *d1, s32 *d2, s32 *d3, s32 *d4, s32 *d5, s32 *d6, s32 *d7, int shift, s32 round)
{
    s32 z2 = *d2, z3 = *d6;
    s32 z1 = (z2 + z3) * FIX_0_541196100;
    s32 tmp2 = z1 + z3 * (-FIX_1_847759065);
    s32 tmp3 = z1 + z2 * FIX_0_765366865;
    z2 = *d0;
    z3 = *d4;
    s32 tmp0 = (z2 + z3) << 13;
    s32 tmp1 = (z2 - z3) << 13;
    s32 tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3, tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
    s32 t0 = *d7, t1 = *d5, t2 = *d3, t3 = *d1;
    z1 = t0 + t3;
    z2 = t1 + t2;
    z3 = t0 + t2;
    s32 z4 = t1 + t3;
    s32 z5 = (z3 + z4) * FIX_1_175875602;
    t0 *= FIX_0_298631336;
    t1 *= FIX_2_053119869;
    t2 *= FIX_3_072711026;
    t3 *= FIX_1_501321110;
    z1 *= -FIX_0_899976223;
    z2 *= -FIX_2_562915447;
    z3 *= -FIX_1_961570560;
    z4 *= -FIX_0_390180644;
    z3 += z5;
    z4 += z5;
    t0 += z1 + z3;
    t1 += z2 + z4;
    t2 += z2 + z3;
    t3 += z1 + z4;
    *d0 = (tmp10 + t3 + round) >> shift;
    *d7 = (tmp10 - t3 + round) >> shift;
    *d1 = (tmp11 + t2 + round) >> shift;
    *d6 = (tmp11 - t2 + round) >> shift;
    *d2 = (tmp12 + t1 + round) >> shift;
    *d5 = (tmp12 - t1 + round) >> shift;
    *d3 = (tmp13 + t0 + round) >> shift;
    *d4 = (tmp13 - t0 + round) >> shift;
}

static void idct(s32 *b, u8 *out, u32 stride)
{
    for (int i = 0; i < 8; i++)
        idct_1d(b + i, b + 8 + i, b + 16 + i, b + 24 + i, b + 32 + i, b + 40 + i, b + 48 + i, b + 56 + i, 11, 1 << 10);
    for (int i = 0; i < 8; i++) {
        s32 *r = b + 8 * i;
        idct_1d(r, r + 1, r + 2, r + 3, r + 4, r + 5, r + 6, r + 7, 18, 1 << 17);
        for (int j = 0; j < 8; j++)
            out[i * stride + j] = clamp8(r[j] + 128);
    }
}

/* 解一块进 tmp（8x8，跨度 8） */
static int decode_block(Gt *j, Bits *b, Comp *c, u8 *out)
{
    const Huff *dc = &j->dc[c->td], *ac = &j->ac[c->ta];
    const u16 *q = j->q[c->tq];
    s32 *blk = j->blk;
    for (int i = 0; i < 64; i++)
        blk[i] = 0;
    s32 s = decode_huff(b, dc);
    if (s < 0 || s > 11)
        return 0;
    c->pred += extend(getbits(b, s), s);
    blk[0] = c->pred * q[0];
    for (int k = 1; k < 64;) {
        s32 rs = decode_huff(b, ac);
        if (rs < 0)
            return 0;
        s32 r = rs >> 4;
        s = rs & 15;
        if (s == 0) {
            if (r != 15)
                break;
            k += 16;
            continue;
        }
        k += r;
        if (k > 63)
            return 0;
        blk[ZZ422[k]] = extend(getbits(b, s), s) * q[k];
        k++;
    }
    idct(blk, out, 8);
    return 1;
}

static int restart(Gt *j, Bits *b)
{
    b->acc = 0;
    b->nbits = 0;
    b->hit_marker = 0;
    while (b->p + 1 < b->end && !(b->p[0] == 0xFF && b->p[1] >= 0xD0 && b->p[1] <= 0xD7))
        b->p++;
    if (b->p + 1 >= b->end)
        return 0;
    b->p += 2;
    for (u32 i = 0; i < j->nc; i++)
        j->c[i].pred = 0;
    return 1;
}

/* 读头：成功返回扫描数据起点偏移，0 = 不认识 */
static u32 parse(Gt *j, const u8 *a, u32 n)
{
    if (n < 4 || a[0] != 0xFF || a[1] != 0xD8)
        return 0;
    zero(j->qok, sizeof j->qok);
    for (int i = 0; i < 4; i++)
        j->dc[i].ok = j->ac[i].ok = 0;
    j->nc = 0;
    j->restart = 0;
    u32 i = 2;
    int have_sof = 0;
    for (;;) {
        if (i + 4 > n || a[i] != 0xFF)
            return 0;
        u32 m = a[i + 1];
        if (m == 0xFF) {
            i++;
            continue;
        }
        if (m == 0xD8 || (m >= 0xD0 && m <= 0xD7) || m == 0x01) {
            i += 2;
            continue;
        }
        u32 len = be16(a + i + 2);
        if (len < 2 || i + 2 + len > n)
            return 0;
        const u8 *s = a + i + 4, *e = a + i + 2 + len;
        if (m == 0xDB) {
            while (s < e) {
                u32 pq = *s >> 4, tq = *s & 15;
                s++;
                if (tq > 3 || pq > 1 || s + (pq ? 128 : 64) > e)
                    return 0;
                for (int k = 0; k < 64; k++)
                    j->q[tq][k] = pq ? (u16)be16(s + 2 * k) : s[k];
                s += pq ? 128 : 64;
                j->qok[tq] = 1;
            }
        } else if (m == 0xC4) {
            while (s < e) {
                u32 tc = *s >> 4, th = *s & 15;
                if (tc > 1 || th > 3 || s + 17 > e)
                    return 0;
                Huff *t = tc ? &j->ac[th] : &j->dc[th];
                u32 tot = 0;
                t->bits[0] = 0;
                for (int k = 1; k <= 16; k++) {
                    t->bits[k] = s[k];
                    tot += s[k];
                }
                s += 17;
                if (tot > 256 || s + tot > e)
                    return 0;
                for (u32 k = 0; k < tot; k++)
                    t->vals[k] = s[k];
                s += tot;
                if (!build_huff(t))
                    return 0;
            }
        } else if (m == 0xDD) {
            if (len < 4)
                return 0;
            j->restart = be16(s);
        } else if (m == 0xC0 || m == 0xC1) {
            if (len < 17 || s[0] != 8)
                return 0;
            j->h = be16(s + 1);
            j->w = be16(s + 3);
            j->nc = s[5];
            if (j->nc != 3 || j->w == 0 || j->h == 0 || j->w > GT_MAX_W || j->h > GT_MAX_H)
                return 0;
            for (u32 k = 0; k < 3; k++) {
                Comp *c = &j->c[k];
                c->id = s[6 + 3 * k];
                c->h = s[7 + 3 * k] >> 4;
                c->v = s[7 + 3 * k] & 15;
                c->tq = s[8 + 3 * k];
                if (c->tq > 3)
                    return 0;
            }
            /* 只转 4:4:4：三个分量都是 1x1 */
            if (j->c[0].h != 1 || j->c[0].v != 1)
                return 0;
            if (j->c[1].h != 1 || j->c[1].v != 1 || j->c[2].h != 1 || j->c[2].v != 1)
                return 0;
            j->hmax = 1;
            j->vmax = j->c[0].v;
            have_sof = 1;
        } else if ((m >= 0xC2 && m <= 0xCF && m != 0xC4 && m != 0xC8 && m != 0xCC) || m == 0xD9) {
            return 0;
        } else if (m == 0xDA) {
            if (!have_sof || len < 12 || s[0] != 3)
                return 0;
            for (u32 k = 0; k < 3; k++) {
                u32 cid = s[1 + 2 * k], t = s[2 + 2 * k];
                Comp *c = 0;
                for (u32 q = 0; q < 3; q++)
                    if (j->c[q].id == cid)
                        c = &j->c[q];
                if (!c)
                    return 0;
                c->td = t >> 4;
                c->ta = t & 15;
                if (c->td > 3 || c->ta > 3 || !j->dc[c->td].ok || !j->ac[c->ta].ok || !j->qok[c->tq])
                    return 0;
                c->pred = 0;
            }
            /* 扫描里的分量顺序必须和帧里一样（baseline 交织扫描） */
            if (s[1] != j->c[0].id || s[3] != j->c[1].id || s[5] != j->c[2].id)
                return 0;
            return i + 2 + len;
        }
        i += 2 + len;
    }
}

/* 看 SOF0 里的采样：1 = 要转 */
u32 gb422_need(const u8 *a, u32 n)
{
    if (n < 4 || a[0] != 0xFF || a[1] != 0xD8)
        return 0;
    u32 i = 2;
    while (i + 4 <= n) {
        if (a[i] != 0xFF)
            return 0;
        u32 m = a[i + 1];
        if (m == 0xFF) {
            i++;
            continue;
        }
        u32 len = be16(a + i + 2);
        if (len < 2 || i + 2 + len > n)
            return 0;
        if (m == 0xC0) {
            if (len < 17 || a[i + 9] != 3)
                return 0;
            u32 y = a[i + 11], cb = a[i + 14], cr = a[i + 17];
            return y == 0x11 && cb == 0x11 && cr == 0x11;
        }
        if (m == 0xDA || (m >= 0xC1 && m <= 0xCF && m != 0xC4 && m != 0xC8 && m != 0xCC))
            return 0;
        i += 2 + len;
    }
    return 0;
}

/* ---------------- 编码 ---------------- */

static void put_byte(Out *o, u32 b)
{
    if (o->p < o->end)
        *o->p++ = (u8)b;
    else
        o->over = 1;
}

static void put16(Out *o, u32 v)
{
    put_byte(o, v >> 8);
    put_byte(o, v & 0xFF);
}

static void put_bits(Out *o, u32 code, s32 n)
{
    while (n > 0) {
        n--;
        o->acc = (o->acc << 1) | ((code >> n) & 1);
        o->nbits++;
        if (o->nbits == 8) {
            put_byte(o, o->acc);
            if (o->acc == 0xFF)
                put_byte(o, 0);
            o->acc = 0;
            o->nbits = 0;
        }
    }
}

static void flush_bits(Out *o)
{
    if (o->nbits)
        put_bits(o, 0x7F, 8 - o->nbits); /* 剩余位补 1 */
}

static void make_codes(Gt *j, int t, const u8 *bits, const u8 *vals)
{
    u32 code = 0, k = 0;
    for (int l = 1; l <= 16; l++) {
        for (u32 i = 0; i < bits[l]; i++) {
            j->ecode[t][vals[k]] = (u16)code;
            j->elen[t][vals[k]] = (u8)l;
            code++;
            k++;
        }
        code <<= 1;
    }
}

static void put_dht(Out *o, u32 cls_id, const u8 *bits, const u8 *vals, u32 nv)
{
    put16(o, 0xFFC4);
    put16(o, 2 + 1 + 16 + nv);
    put_byte(o, cls_id);
    for (int l = 1; l <= 16; l++)
        put_byte(o, bits[l]);
    for (u32 k = 0; k < nv; k++)
        put_byte(o, vals[k]);
}

#define DESCALE(x, n) (((x) + (1 << ((n) - 1))) >> (n))

/* libjpeg jfdctint.c islow：in = 样本 - 128，结果放大 8 倍 */
static void fdct(s32 *d)
{
    for (int r = 0; r < 8; r++) {
        s32 *p = d + 8 * r;
        s32 tmp0 = p[0] + p[7], tmp7 = p[0] - p[7], tmp1 = p[1] + p[6], tmp6 = p[1] - p[6];
        s32 tmp2 = p[2] + p[5], tmp5 = p[2] - p[5], tmp3 = p[3] + p[4], tmp4 = p[3] - p[4];
        s32 tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3, tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
        p[0] = (tmp10 + tmp11) << 2;
        p[4] = (tmp10 - tmp11) << 2;
        s32 z1 = (tmp12 + tmp13) * FIX_0_541196100;
        p[2] = DESCALE(z1 + tmp13 * FIX_0_765366865, 11);
        p[6] = DESCALE(z1 + tmp12 * (-FIX_1_847759065), 11);
        z1 = tmp4 + tmp7;
        s32 z2 = tmp5 + tmp6, z3 = tmp4 + tmp6, z4 = tmp5 + tmp7;
        s32 z5 = (z3 + z4) * FIX_1_175875602;
        tmp4 *= FIX_0_298631336;
        tmp5 *= FIX_2_053119869;
        tmp6 *= FIX_3_072711026;
        tmp7 *= FIX_1_501321110;
        z1 *= -FIX_0_899976223;
        z2 *= -FIX_2_562915447;
        z3 *= -FIX_1_961570560;
        z4 *= -FIX_0_390180644;
        z3 += z5;
        z4 += z5;
        p[7] = DESCALE(tmp4 + z1 + z3, 11);
        p[5] = DESCALE(tmp5 + z2 + z4, 11);
        p[3] = DESCALE(tmp6 + z2 + z3, 11);
        p[1] = DESCALE(tmp7 + z1 + z4, 11);
    }
    for (int c = 0; c < 8; c++) {
        s32 *p = d + c;
        s32 tmp0 = p[0] + p[56], tmp7 = p[0] - p[56], tmp1 = p[8] + p[48], tmp6 = p[8] - p[48];
        s32 tmp2 = p[16] + p[40], tmp5 = p[16] - p[40], tmp3 = p[24] + p[32], tmp4 = p[24] - p[32];
        s32 tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3, tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
        p[0] = DESCALE(tmp10 + tmp11, 2);
        p[32] = DESCALE(tmp10 - tmp11, 2);
        s32 z1 = (tmp12 + tmp13) * FIX_0_541196100;
        p[16] = DESCALE(z1 + tmp13 * FIX_0_765366865, 15);
        p[48] = DESCALE(z1 + tmp12 * (-FIX_1_847759065), 15);
        z1 = tmp4 + tmp7;
        s32 z2 = tmp5 + tmp6, z3 = tmp4 + tmp6, z4 = tmp5 + tmp7;
        s32 z5 = (z3 + z4) * FIX_1_175875602;
        tmp4 *= FIX_0_298631336;
        tmp5 *= FIX_2_053119869;
        tmp6 *= FIX_3_072711026;
        tmp7 *= FIX_1_501321110;
        z1 *= -FIX_0_899976223;
        z2 *= -FIX_2_562915447;
        z3 *= -FIX_1_961570560;
        z4 *= -FIX_0_390180644;
        z3 += z5;
        z4 += z5;
        p[56] = DESCALE(tmp4 + z1 + z3, 15);
        p[40] = DESCALE(tmp5 + z2 + z4, 15);
        p[24] = DESCALE(tmp6 + z2 + z3, 15);
        p[8] = DESCALE(tmp7 + z1 + z4, 15);
    }
}

static u32 nbits_of(u32 v)
{
    u32 n = 0;
    while (v) {
        n++;
        v >>= 1;
    }
    return n;
}

/* 编一块：src = 8x8 样本（跨度 8），tq = 量化表，td = 哈夫曼表组（0 亮度 / 1 色度），ci = 分量（DC 预测） */
static void encode_block(Gt *j, Out *o, const u8 *src, int tq, int td, int ci)
{
    s32 *d = j->eblk;
    for (int i = 0; i < 64; i++)
        d[i] = (s32)src[i] - 128;
    fdct(d);
    const u16 *q = j->eq[tq];
    for (int i = 0; i < 64; i++) {
        s32 qv = (s32)q[i] << 3, t = d[i];
        if (t < 0) {
            t = -t + (qv >> 1);
            t = t >= qv ? t / qv : 0;
            d[i] = -t;
        } else {
            t += qv >> 1;
            d[i] = t >= qv ? t / qv : 0;
        }
    }
    int dct = td * 2, act = td * 2 + 1;
    s32 diff = d[0] - j->epred[ci];
    j->epred[ci] = d[0];
    u32 av = diff < 0 ? (u32)-diff : (u32)diff;
    u32 nb = nbits_of(av);
    put_bits(o, j->ecode[dct][nb], j->elen[dct][nb]);
    if (nb)
        put_bits(o, diff < 0 ? (u32)(diff - 1) & ((1u << nb) - 1) : (u32)diff, (s32)nb);
    u32 run = 0;
    for (int k = 1; k < 64; k++) {
        s32 v = d[ZZ422[k]];
        if (v == 0) {
            run++;
            continue;
        }
        while (run > 15) {
            put_bits(o, j->ecode[act][0xF0], j->elen[act][0xF0]);
            run -= 16;
        }
        av = v < 0 ? (u32)-v : (u32)v;
        nb = nbits_of(av);
        u32 sym = (run << 4) | nb;
        put_bits(o, j->ecode[act][sym], j->elen[act][sym]);
        put_bits(o, v < 0 ? (u32)(v - 1) & ((1u << nb) - 1) : (u32)v, (s32)nb);
        run = 0;
    }
    if (run)
        put_bits(o, j->ecode[act][0x00], j->elen[act][0x00]);
}

static void write_headers(Gt *j, Out *o, u32 w, u32 h)
{
    static const u8 JFIF[14] = {'J', 'F', 'I', 'F', 0, 1, 1, 0, 0, 1, 0, 1, 0, 0};
    put16(o, 0xFFD8);
    put16(o, 0xFFE0);
    put16(o, 16);
    for (int k = 0; k < 14; k++)
        put_byte(o, JFIF[k]);
    for (int t = 0; t < 2; t++) {
        put16(o, 0xFFDB);
        put16(o, 67);
        put_byte(o, t);
        for (int k = 0; k < 64; k++)
            put_byte(o, j->eq[t][ZZ422[k]]);
    }
    put16(o, 0xFFC0);
    put16(o, 17);
    put_byte(o, 8);
    put16(o, h);
    put16(o, w);
    put_byte(o, 3);
    put_byte(o, 1), put_byte(o, 0x21), put_byte(o, 0);
    put_byte(o, 2), put_byte(o, 0x11), put_byte(o, 1);
    put_byte(o, 3), put_byte(o, 0x11), put_byte(o, 1);
    put_dht(o, 0x00, DC_L_BITS, DC_VALS, 12);
    put_dht(o, 0x10, AC_L_BITS, AC_L_VALS, 162);
    put_dht(o, 0x01, DC_C_BITS, DC_VALS, 12);
    put_dht(o, 0x11, AC_C_BITS, AC_C_VALS, 162);
    put16(o, 0xFFDA);
    put16(o, 12);
    put_byte(o, 3);
    put_byte(o, 1), put_byte(o, 0x00);
    put_byte(o, 2), put_byte(o, 0x11);
    put_byte(o, 3), put_byte(o, 0x11);
    put_byte(o, 0), put_byte(o, 63), put_byte(o, 0);
}

/* 条带里 [y0, y0+8) 行编成 4:2:2 MCU（16x8）：亮度两块、Cb 一块、Cr 一块 */
static void encode_band(Gt *j, Out *o, u32 y0, u32 w)
{
    u8 *s = j->sblk;
    u32 mx = (w + 15) / 16;
    for (u32 bx = 0; bx < mx; bx++) {
        for (u32 half = 0; half < 2; half++) {
            for (u32 yy = 0; yy < 8; yy++)
                for (u32 xx = 0; xx < 8; xx++) {
                    u32 x = bx * 16 + half * 8 + xx;
                    if (x >= w)
                        x = w - 1;
                    s[yy * 8 + xx] = j->ys[(y0 + yy) * GT_MAX_W + x];
                }
            encode_block(j, o, s, 0, 0, 0);
        }
        for (u32 ci = 1; ci < 3; ci++) {
            const u8 *pl = ci == 1 ? j->cbs : j->crs;
            for (u32 yy = 0; yy < 8; yy++) {
                u32 bias = 0; /* libjpeg h2v1：每行从 0 开始，0 / 1 交替 */
                for (u32 xx = 0; xx < 8; xx++) {
                    u32 x0 = bx * 16 + 2 * xx, x1 = x0 + 1;
                    if (x0 >= w)
                        x0 = w - 1;
                    if (x1 >= w)
                        x1 = w - 1;
                    const u8 *r = pl + (y0 + yy) * GT_MAX_W;
                    s[yy * 8 + xx] = (u8)((r[x0] + r[x1] + bias) >> 1);
                    bias ^= 1;
                }
            }
            encode_block(j, o, s, 1, 1, (int)ci);
        }
    }
}

u32 gb422_run(const u8 *a, u32 n, u8 *out, u32 cap, void *work)
{
    Gt *j = (Gt *)work;
    u32 start = parse(j, a, n);
    if (!start)
        return 0;
    u32 w = j->w, h = j->h;
    /* 编码表：质量 92（libjpeg 缩放：200 - 2q 分之百） */
    for (int k = 0; k < 64; k++) {
        u32 l = (STD_QL[k] * (200 - 2 * GT_QUALITY) + 50) / 100, c = (STD_QC[k] * (200 - 2 * GT_QUALITY) + 50) / 100;
        j->eq[0][k] = (u16)(l < 1 ? 1 : l > 255 ? 255 : l);
        j->eq[1][k] = (u16)(c < 1 ? 1 : c > 255 ? 255 : c);
    }
    make_codes(j, 0, DC_L_BITS, DC_VALS);
    make_codes(j, 1, AC_L_BITS, AC_L_VALS);
    make_codes(j, 2, DC_C_BITS, DC_VALS);
    make_codes(j, 3, AC_C_BITS, AC_C_VALS);
    j->epred[0] = j->epred[1] = j->epred[2] = 0;

    Out o;
    o.p = out;
    o.end = out + cap;
    o.acc = 0;
    o.nbits = 0;
    o.over = 0;
    write_headers(j, &o, w, h);

    Bits b;
    b.p = a + start;
    b.end = a + n;
    b.acc = 0;
    b.nbits = 0;
    b.hit_marker = 0;
    u32 mh = 8 * j->vmax;            /* 输入 MCU：8x8 */
    u32 mx = (w + 7) / 8, my = (h + mh - 1) / mh;
    u32 left = j->restart;
    u8 *tmp = j->sblk;
    for (u32 by = 0; by < my; by++) {
        for (u32 bx = 0; bx < mx; bx++) {
            if (j->restart) {
                if (left == 0) {
                    if (!restart(j, &b))
                        return 0;
                    left = j->restart;
                }
                left--;
            }
            for (u32 v = 0; v < j->vmax; v++) {
                if (!decode_block(j, &b, &j->c[0], tmp))
                    return 0;
                for (u32 yy = 0; yy < 8; yy++)
                    for (u32 xx = 0; xx < 8; xx++) {
                        u32 x = bx * 8 + xx;
                        if (x < GT_MAX_W)
                            j->ys[(v * 8 + yy) * GT_MAX_W + x] = tmp[yy * 8 + xx];
                    }
            }
            for (u32 ci = 1; ci < 3; ci++) {
                u8 *pl = ci == 1 ? j->cbs : j->crs;
                if (!decode_block(j, &b, &j->c[ci], tmp))
                    return 0;
                for (u32 yy = 0; yy < mh; yy++)
                    for (u32 xx = 0; xx < 8; xx++) {
                        u32 x = bx * 8 + xx;
                        if (x < GT_MAX_W)
                            pl[yy * GT_MAX_W + x] = tmp[(yy * 8 / mh) * 8 + xx];
                    }
            }
        }
        /* 这一条带的有效行：最后一条可能不满，按最后一行补齐到 8 的倍数 */
        u32 rows = h - by * mh < mh ? h - by * mh : mh;
        u32 pad = (rows + 7) / 8 * 8;
        for (u32 y = rows; y < pad; y++)
            for (u32 x = 0; x < w; x++) {
                j->ys[y * GT_MAX_W + x] = j->ys[(rows - 1) * GT_MAX_W + x];
                j->cbs[y * GT_MAX_W + x] = j->cbs[(rows - 1) * GT_MAX_W + x];
                j->crs[y * GT_MAX_W + x] = j->crs[(rows - 1) * GT_MAX_W + x];
            }
        for (u32 y0 = 0; y0 < pad; y0 += 8)
            encode_band(j, &o, y0, w);
        if (o.over)
            return 0;
    }
    flush_bits(&o);
    put16(&o, 0xFFD9);
    if (o.over)
        return 0;
    return (u32)(o.p - out);
}

/* V12 关机画面改版（reports/v11-plan.md 22.11）：菜单「选择画面」里的缩略图。
 * 导入时把机内那张关机图（720x480 baseline JPEG）解一次，居中裁成 ow:oh、面积平均缩成 ow x oh 的 RGB（每像素 3 字节），
 * 存进机内，菜单按页面"原色块"的格式直接画。原厂解 JPEG 的路走回放显示层（整屏），画不进菜单，所以自己解。
 *
 * 只认 baseline / extended 的 Huffman 8 位 JPEG（SOF0 / SOF1），1 或 3 个分量，亮度采样 1x1 / 2x1 / 1x2 / 2x2、色度 1x1；
 * 有重启间隔（DRI / RSTn）也行。渐进式、算术编码、12 位 → 返回 0（调用方当"没有缩略图"）。
 * IDCT 用定点（13 位常数）可分离算法；色度最近邻放大；YCbCr → RGB 定点（16 位）。逐像素累加进输出格子再除。
 * 不调用任何外部函数、没有可写全局数据（工作区由调用方给，大小见 JD_WORK_BYTES）。
 * 同一份代码在电脑上编译当参考（tools/jd12_ref.py），和固件里跑的逐字节相同。
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define JD_MAX_W 8192
#define JD_MAX_H 8192
#define JD_MAX_OUT (300 * 200)   /* 菜单缩略图 300x200 */

typedef struct {
    u8 bits[17];      /* bits[1..16] = 每个长度的码数 */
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
    u16 q[4][64];
    u8 qok[4];
    Huff dc[4], ac[4];
    Comp c[3];
    u32 nc, w, h, hmax, vmax, restart;
    u8 mcu[3][256];      /* 分量平面：最大 16x16 */
    s32 blk[64];
    u32 acc[JD_MAX_OUT * 3];
    u16 cnt[JD_MAX_OUT];   /* 每格最多 (8192/300+1)*(8192/200+1) < 65536 */
    u16 xmap[JD_MAX_W];
    u16 ymap[JD_MAX_H];
} Jd;

/* 工作区大小（字节）：调用方按这个分配（对齐 4） */
u32 jd_work_bytes(void)
{
    return (u32)sizeof(Jd);
}

static const u8 ZZ[64] = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};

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

/* 位读取：遇到 FF00 去掉填充；遇到别的标记停住（之后读到的都是 0 位） */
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

/* 定点 IDCT（libjpeg islow 同一组常数，13 位）。in = 反量化后的系数（自然顺序），out 跨度 stride */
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
    for (int i = 0; i < 8; i++) /* 列：保留 2 位小数 */
        idct_1d(b + i, b + 8 + i, b + 16 + i, b + 24 + i, b + 32 + i, b + 40 + i, b + 48 + i, b + 56 + i, 11, 1 << 10);
    for (int i = 0; i < 8; i++) {
        s32 *r = b + 8 * i;
        idct_1d(r, r + 1, r + 2, r + 3, r + 4, r + 5, r + 6, r + 7, 18, 1 << 17);
        for (int j = 0; j < 8; j++)
            out[i * stride + j] = clamp8(r[j] + 128);
    }
}

static int decode_block(Jd *j, Bits *b, Comp *c, u8 *out, u32 stride)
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
        blk[ZZ[k]] = extend(getbits(b, s), s) * q[k];
        k++;
    }
    idct(blk, out, stride);
    return 1;
}

/* 重启标记：丢掉剩余位，跳过 FFDx，预测值清零 */
static int restart(Jd *j, Bits *b)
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

static u32 crop_maps(Jd *j, u32 ow, u32 oh)
{
    u32 W = j->w, H = j->h, cw = W, ch = H, x0 = 0, y0 = 0;
    if ((unsigned long long)W * oh > (unsigned long long)H * ow) { /* 太宽：左右裁 */
        cw = H * ow / oh;
        x0 = (W - cw) / 2;
    } else {
        ch = W * oh / ow;
        y0 = (H - ch) / 2;
    }
    if (cw < ow || ch < oh)
        return 0;
    for (u32 x = 0; x < W; x++)
        j->xmap[x] = (x < x0 || x >= x0 + cw) ? 0xFFFF : (u16)((x - x0) * ow / cw);
    for (u32 y = 0; y < H; y++)
        j->ymap[y] = (y < y0 || y >= y0 + ch) ? 0xFFFF : (u16)((y - y0) * oh / ch);
    return 1;
}

/* a[0..n) = 整个 JPEG 文件；rgb = ow*oh*3；work = jd_work_bytes() 字节（4 对齐）。1 = 成功 */
u32 jd_thumb(const u8 *a, u32 n, u8 *rgb, u32 ow, u32 oh, void *work)
{
    Jd *j = (Jd *)work;
    if (ow == 0 || oh == 0 || ow * oh > JD_MAX_OUT || n < 4 || a[0] != 0xFF || a[1] != 0xD8)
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
        if (m == 0xDB) { /* DQT */
            while (s < e) {
                u32 pq = *s >> 4, tq = *s & 15;
                s++;
                if (tq > 3 || pq > 1 || s + (pq ? 128 : 64) > e)
                    return 0;
                for (int k = 0; k < 64; k++) {
                    j->q[tq][k] = pq ? (u16)be16(s + 2 * k) : s[k];
                }
                s += pq ? 128 : 64;
                j->qok[tq] = 1;
            }
        } else if (m == 0xC4) { /* DHT */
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
        } else if (m == 0xDD) { /* DRI */
            if (len < 4)
                return 0;
            j->restart = be16(s);
        } else if (m == 0xC0 || m == 0xC1) {
            if (len < 8 || s[0] != 8)
                return 0;
            j->h = be16(s + 1);
            j->w = be16(s + 3);
            j->nc = s[5];
            if ((j->nc != 1 && j->nc != 3) || len < 8 + 3 * j->nc || j->w == 0 || j->h == 0 || j->w > JD_MAX_W || j->h > JD_MAX_H)
                return 0;
            j->hmax = j->vmax = 1;
            for (u32 k = 0; k < j->nc; k++) {
                Comp *c = &j->c[k];
                c->id = s[6 + 3 * k];
                c->h = s[7 + 3 * k] >> 4;
                c->v = s[7 + 3 * k] & 15;
                c->tq = s[8 + 3 * k];
                if (c->h < 1 || c->h > 2 || c->v < 1 || c->v > 2 || c->tq > 3)
                    return 0;
                if (k > 0 && (c->h != 1 || c->v != 1))
                    return 0;
                if (c->h > j->hmax)
                    j->hmax = c->h;
                if (c->v > j->vmax)
                    j->vmax = c->v;
            }
            if (j->nc == 1)
                j->c[0].h = j->c[0].v = j->hmax = j->vmax = 1;
            have_sof = 1;
        } else if ((m >= 0xC2 && m <= 0xCF && m != 0xC4 && m != 0xC8 && m != 0xCC) || m == 0xD9) {
            return 0; /* 渐进 / 无损 / 算术 / 没有图像 */
        } else if (m == 0xDA) {
            if (!have_sof || len < 6 + 2 * j->nc || s[0] != j->nc)
                return 0;
            for (u32 k = 0; k < j->nc; k++) {
                u32 cid = s[1 + 2 * k], t = s[2 + 2 * k];
                Comp *c = 0;
                for (u32 q = 0; q < j->nc; q++)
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
            i += 2 + len;
            break;
        }
        i += 2 + len;
    }
    if (!crop_maps(j, ow, oh))
        return 0;
    zero(j->acc, ow * oh * 3 * 4);
    zero(j->cnt, ow * oh * 2);

    Bits b;
    b.p = a + i;
    b.end = a + n;
    b.acc = 0;
    b.nbits = 0;
    b.hit_marker = 0;
    u32 mw = 8 * j->hmax, mh = 8 * j->vmax;
    u32 mx = (j->w + mw - 1) / mw, my = (j->h + mh - 1) / mh;
    u32 left = j->restart;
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
            for (u32 k = 0; k < j->nc; k++) {
                Comp *c = &j->c[k];
                for (u32 v = 0; v < c->v; v++)
                    for (u32 h = 0; h < c->h; h++)
                        if (!decode_block(j, &b, c, j->mcu[k] + v * 8 * 16 + h * 8, 16))
                            return 0;
            }
            /* 这个 MCU 的像素进格子 */
            for (u32 yy = 0; yy < mh; yy++) {
                u32 y = by * mh + yy;
                if (y >= j->h)
                    break;
                u32 oy = j->ymap[y];
                if (oy == 0xFFFF)
                    continue;
                for (u32 xx = 0; xx < mw; xx++) {
                    u32 x = bx * mw + xx;
                    if (x >= j->w)
                        break;
                    u32 ox = j->xmap[x];
                    if (ox == 0xFFFF)
                        continue;
                    s32 Y = j->mcu[0][yy * 16 + xx], R, G, B;
                    if (j->nc == 3) {
                        u32 cx = xx * j->c[1].h / j->hmax, cy = yy * j->c[1].v / j->vmax;
                        s32 cb = (s32)j->mcu[1][cy * 16 + cx] - 128, cr = (s32)j->mcu[2][cy * 16 + cx] - 128;
                        R = Y + ((91881 * cr + 32768) >> 16);
                        G = Y - ((22554 * cb + 46802 * cr - 32768) >> 16);
                        B = Y + ((116130 * cb + 32768) >> 16);
                    } else {
                        R = G = B = Y;
                    }
                    u32 o = oy * ow + ox;
                    j->acc[3 * o] += clamp8(R);
                    j->acc[3 * o + 1] += clamp8(G);
                    j->acc[3 * o + 2] += clamp8(B);
                    j->cnt[o]++;
                }
            }
        }
    }
    for (u32 o = 0; o < ow * oh; o++) {
        u32 c = j->cnt[o];
        if (c == 0)
            return 0;
        for (int k = 0; k < 3; k++)
            rgb[3 * o + k] = (u8)((j->acc[3 * o + k] + c / 2) / c);
    }
    return 1;
}

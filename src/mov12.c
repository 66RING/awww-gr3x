/* V12 录像画幅（reports/v11-plan.md 22.1 / 22.3）：把原厂 MOV 封装写的 avcC 改成"SPS 裁切窗口居中裁"的版本。
 * 机主 2026-11-29 在 DaVinci Resolve 和苹果系统里看过这种写法（v3 样片）：1:1、2.35:1 都居中、不变形。
 * 只改 SPS 里 frame_cropping 那几个值（以及之后整段比特往后挪），别的字段、PPS、avcC 其余字节原样复制。
 * 只处理原厂这一种：High 系列、chroma 4:2:0、没有缩放表、帧编码（frame_mbs_only = 1）、编码 1920x1088、原裁切 [0,0,0,4]。
 * 不符合就返回 0（调用方不裁，整套 clap / tkhd 都不改）。
 * 与 tools/mov_crop_demo.py crop_sps + tools/mov_crop_v12.py spsclap 逐字节一致（tools/emu_v12_mov.py 核对）。
 */
typedef unsigned char u8;
typedef unsigned int u32;

#define RBSP_MAX 160

typedef struct {
    const u8 *p;
    u32 n, pos; /* 比特位置 */
    int err;
} br_t;

static u32 rd1(br_t *b)
{
    if (b->pos >= b->n * 8) {
        b->err = 1;
        return 0;
    }
    u32 v = (b->p[b->pos >> 3] >> (7 - (b->pos & 7))) & 1;
    b->pos++;
    return v;
}

static u32 rdn(br_t *b, u32 k)
{
    u32 v = 0;
    while (k--)
        v = (v << 1) | rd1(b);
    return v;
}

static u32 rdue(br_t *b)
{
    u32 z = 0;
    while (!rd1(b)) {
        if (b->err || ++z > 31) {
            b->err = 1;
            return 0;
        }
    }
    return ((1u << z) - 1) + rdn(b, z);
}

typedef struct {
    u8 *p;
    u32 cap, pos;
    int err;
} bw_t;

static void wr1(bw_t *w, u32 v)
{
    if (w->pos >= w->cap * 8) {
        w->err = 1;
        return;
    }
    u32 i = w->pos >> 3, s = 7 - (w->pos & 7);
    if (s == 7)
        w->p[i] = 0;
    w->p[i] |= (u8)((v & 1) << s);
    w->pos++;
}

static void wrn(bw_t *w, u32 k, u32 v)
{
    while (k--)
        wr1(w, v >> k);
}

static void wrue(bw_t *w, u32 v)
{
    v += 1;
    u32 n = 32 - (u32)__builtin_clz(v);
    wrn(w, n - 1, 0);
    wrn(w, n, v);
}

/* 去掉防竞争字节（00 00 03 → 00 00），nal 不含首字节 */
static u32 unescape(const u8 *s, u32 n, u8 *d, u32 cap)
{
    u32 o = 0, z = 0;
    for (u32 i = 0; i < n; i++) {
        u8 x = s[i];
        if (z >= 2 && x == 3) {
            z = 0;
            continue;
        }
        if (o >= cap)
            return 0;
        d[o++] = x;
        z = x == 0 ? z + 1 : 0;
    }
    return o;
}

/* 新 SPS（含 NAL 首字节）写进 out，返回长度；0 = 不支持 */
static u32 crop_sps(const u8 *sps, u32 n, u32 w, u32 h, u8 *out, u32 cap)
{
    u8 raw[RBSP_MAX], nb[RBSP_MAX + 8];
    if (n < 4 || n - 1 > RBSP_MAX)
        return 0;
    u32 rn = unescape(sps + 1, n - 1, raw, RBSP_MAX);
    if (!rn)
        return 0;
    br_t b = {raw, rn, 0, 0};
    u32 profile = rdn(&b, 8);
    rdn(&b, 16);
    rdue(&b);
    if (profile == 100 || profile == 110 || profile == 122 || profile == 244 || profile == 44 || profile == 83 ||
        profile == 86 || profile == 118 || profile == 128 || profile == 138 || profile == 139 || profile == 134) {
        if (rdue(&b) != 1) /* 只认 4:2:0 */
            return 0;
        rdue(&b);
        rdue(&b);
        rd1(&b);
        if (rd1(&b)) { /* 缩放表（原厂 SPS 带）：只读过去，原样复制 */
            for (int i = 0; i < 8; i++) {
                if (!rd1(&b))
                    continue;
                u32 sz = i < 6 ? 16 : 64, last = 8, next = 8;
                for (u32 j = 0; j < sz; j++) {
                    if (next) {
                        u32 k = rdue(&b);
                        int delta = (k & 1) ? (int)((k + 1) >> 1) : -(int)(k >> 1);
                        next = (u32)((int)last + delta + 256) & 255;
                    }
                    if (next)
                        last = next;
                }
            }
        }
    }
    rdue(&b);
    u32 poc = rdue(&b);
    if (poc == 0)
        rdue(&b);
    else if (poc == 1)
        return 0;
    rdue(&b);
    rd1(&b);
    u32 wmb = rdue(&b) + 1, hmu = rdue(&b) + 1;
    if (!rd1(&b)) /* 只认 frame_mbs_only */
        return 0;
    rd1(&b);
    u32 crop_at = b.pos;
    if (!rd1(&b))
        return 0;
    u32 c[4];
    for (int k = 0; k < 4; k++)
        c[k] = rdue(&b);
    if (b.err)
        return 0;
    u32 rest = b.pos;
    u32 W0 = wmb * 16, H0 = hmu * 16;
    if (W0 != 1920 || H0 != 1088 || c[0] || c[1] || c[2] || c[3] != 4)
        return 0;
    if (w > 1920 || h > 1080 || (w & 3) || (h & 3) || w < 64 || h < 64)
        return 0;
    /* 末尾 rbsp 停止位后的补零去掉 */
    u32 nbits = rn * 8;
    while (nbits > rest && !((raw[(nbits - 1) >> 3] >> (7 - ((nbits - 1) & 7))) & 1))
        nbits--;
    u32 l = (W0 - w) / 4, t = (H0 - 8 - h) / 4, bo = (H0 - h) / 2 - t;
    bw_t o = {nb, sizeof nb, 0, 0};
    br_t r = {raw, rn, 0, 0};
    for (u32 i = 0; i < crop_at; i++)
        wr1(&o, rd1(&r));
    wr1(&o, 1);
    wrue(&o, l);
    wrue(&o, l);
    wrue(&o, t);
    wrue(&o, bo);
    r.pos = rest;
    for (u32 i = rest; i < nbits; i++)
        wr1(&o, rd1(&r));
    while (o.pos & 7)
        wr1(&o, 0);
    if (o.err || r.err)
        return 0;
    u32 bn = o.pos >> 3, k = 0, z = 0;
    if (cap < 1)
        return 0;
    out[k++] = sps[0];
    for (u32 i = 0; i < bn; i++) {
        u8 x = nb[i];
        if (z >= 2 && x <= 3) {
            if (k >= cap)
                return 0;
            out[k++] = 3;
            z = 0;
        }
        if (k >= cap)
            return 0;
        out[k++] = x;
        z = x == 0 ? z + 1 : 0;
    }
    return k;
}

/* avcC（盒内容，不含 8 字节盒头）→ 新 avcC 写进 out，返回长度；0 = 不改 */
u32 mov_avcc_crop(const u8 *a, u32 n, u32 w, u32 h, u8 *out, u32 cap)
{
    if (n < 8 || a[0] != 1 || (a[5] & 0x1F) != 1)
        return 0;
    u32 sl = ((u32)a[6] << 8) | a[7];
    if (8 + sl > n || cap < 8)
        return 0;
    for (int i = 0; i < 6; i++)
        out[i] = a[i];
    u32 nl = crop_sps(a + 8, sl, w, h, out + 8, cap - 8);
    if (!nl || nl > 0xFFFF)
        return 0;
    out[6] = (u8)(nl >> 8);
    out[7] = (u8)nl;
    u32 tail = n - 8 - sl;
    if (8 + nl + tail > cap)
        return 0;
    for (u32 i = 0; i < tail; i++)
        out[8 + nl + i] = a[8 + sl + i];
    return 8 + nl + tail;
}

/* V20：src/roll18.c 复制来（那份不动），只省计算量、画出来逐像素一样（机主 2026-12-01"一起优化"；reports/v19-plan.md 第 7 节）：
 *   rl_putc 每一段同色像素：裁剪范围在循环外算好；不透明（sa = 255）直接写；半透明时底色和上一个像素相同就用上一次的
 *   混合结果（over1 只看 d、s，同样输入同样输出）。以下是 V18 的说明。
 * V18：src/roll13.c 复制来（V12–V17 那份不动），加片边左上的状态小图（st_draw：电池、白平衡、裁切 50 / 71mm、微距；素材 tools/make_roll18.py → src/roll18_art.bin）。
 * 以下是 V12 的说明：V12 一卷 36 张 · 片边合成（reports/v11-plan.md 第 16–18、22 节）。
 * 取景 OSD 画布（720x480 ARGB8888，straight alpha）上：先把片边用到的上下两段整行清成透明，再按状态把小图依次叠上去。
 * 和 tools/make_roll13.py compose_ref() 同一算法、逐位一致（tools/emu_v12.py 核对）：
 *   顶部压暗 → 片基 → 卷盒（这一卷）→ 胶片名 → 拍满：36 / 36、「已拍满 · 请换卷」
 *                                          → 续拍提示：「继续拍摄 · 」+ 数字 +「 / 36」、/ 36 EXP
 *                                          → 平常：前一帧（左挪 STEP）、当前帧、后一帧（右挪 STEP）、/ 36 EXP
 *   → 顶部片边 + 曝光读数 → 状态（片边第五栏：待拍摄 / 待过片 / 已拍满）→ 待过片：片边下方「ADJ 右拨过片」。
 * 素材格式见 make_roll13.py；这里每一步都查边界，素材坏了就少画（返回值低 8 位 = 坏的块数）。
 * toast：bit0 开机续拍提示；bit1 V13 U 档提示；bit2 V13 录像提示（后两个画在待过片提示的位置，待过片时不画）。
 * slide（0..STEP）：过片动画，帧号那一层整体往右多挪 slide 像素（动画从 STEP 走到 0 = 片边往左滑一帧）。
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define W 720
#define H 480
#define MAGIC 0x32314C52u /* "RL12" */
#define ID_BASE 0
#define ID_TOPGRAD 1
#define ID_CAN 2
#define ID_NAME 54
#define ID_CUR 106
#define ID_SIDE 142
#define ID_EXP 178
#define ID_FULL36 179
#define ID_FULLTXT 180
#define ID_PILL 181
#define ID_TOAST 184
#define ID_TDIG 185
#define ID_TTAIL 195
#define FILMS 52
#define GXI 474
#define STEP 92
#define ST_READY 0
#define ST_WIND 1
#define ST_FULL 2
#define BOT_Y0 376
_Static_assert(W % 8 == 0, "clear_rows 一次 8 个"); /* 下段：BOT_Y0..H 整行清 */

#include "roll18_rc.h"
#include "roll18_gl.h"
#define COUNT RL_COUNT
/* 上段 0..TOP_Y1（roll13_gl.h）整行清：顶部片边 4..64（档位 / 快门 / 光圈 / ISO / 状态五栏）+ 待过片提示胶囊 */

static u32 expo_draw(u32 *px, u32 stride, const u8 *art, u32 size, const u8 *f);
static u32 rd16(const u8 *p) { return (u32)p[0] | ((u32)p[1] << 8); }
static u32 rd32(const u8 *p) { return rd16(p) | (rd16(p + 2) << 16); }

static u32 over1(u32 d, u32 s)
{
    u32 sa = s >> 24, da = d >> 24;
    if (sa == 255 || da == 0)
        return s;
    u32 oa = sa + (da * (255 - sa) + 127) / 255;
    u32 half = oa * 255 / 2, rc = RC[oa], out = oa << 24;
    for (int sh = 16; sh >= 0; sh -= 8) {
        u32 sc = (s >> sh) & 255, dc = (d >> sh) & 255;
        u32 n = sc * sa * 255 + dc * da * (255 - sa) + half;
        u32 c = (u32)(((unsigned long long)n * rc) >> 32); /* = n / (oa*255)，查表倒数（没有除法指令） */
        if (c > 255)
            c = 255;
        out |= c << sh;
    }
    return out;
}

/* 块 i 的头：→ 指针 / 0（坏）；*end = 文件尾 */
static const u8 *sprite(const u8 *art, u32 size, u32 i)
{
    u32 o = rd32(art + 8 + 4 * i);
    if (o < 8 + 4 * COUNT || o + 12 > size)
        return 0;
    const u8 *p = art + o;
    u32 nc = rd16(p + 8);
    if (nc == 0 || nc > 256 || o + 12 + 4 * nc > size)
        return 0;
    return p;
}

/* 块 i 叠到画布，x 方向多挪 dx。返回 0 好 / 1 坏 */
static int rl_putc(u32 *px, u32 stride, const u8 *art, u32 size, u32 i, int dx, int xa, int xb)
{
    const u8 *p = sprite(art, size, i);
    if (!p)
        return 1;
    int x0 = (int)rd16(p) + dx, y0 = (int)rd16(p + 2);
    u32 w = rd16(p + 4), h = rd16(p + 6), nc = rd16(p + 8);
    const u8 *pal = p + 12;
    const u8 *r = pal + 4 * nc, *end = art + size;
    for (u32 y = 0; y < h; y++) {
        int yy = y0 + (int)y;
        u32 *row = (yy >= 0 && yy < H) ? px + (u32)yy * stride : 0;
        u32 c = 0;
        while (c < w) {
            if (r + 2 > end)
                return 1;
            u32 n = r[0], k = r[1];
            r += 2;
            if (n == 0 || c + n > w || k >= nc)
                return 1;
            u32 s = rd32(pal + 4 * k);
            if (row && (s >> 24)) {
                /* xx = x0 + c + j 落在 [xa, xb) 的 j：[ja, jb) */
                int b0 = x0 + (int)c, ja = xa - b0, jb = xb - b0;
                if (ja < 0)
                    ja = 0;
                if (jb > (int)n)
                    jb = (int)n;
                u32 *q = row + b0;
                int j = ja;
                if ((s >> 24) == 255) {
                    for (; j + 4 <= jb; j += 4) {
                        q[j] = s;
                        q[j + 1] = s;
                        q[j + 2] = s;
                        q[j + 3] = s;
                    }
                    for (; j < jb; j++)
                        q[j] = s;
                } else {
                    u32 ld = 0, lo = s;          /* over1(0, s) = s（底色全透明） */
                    for (; j < jb; j++) {
                        u32 d = q[j];
                        if (d != ld) {
                            ld = d;
                            lo = over1(d, s);
                        }
                        q[j] = lo;
                    }
                }
            }
            c += n;
        }
    }
    return 0;
}

static int put(u32 *px, u32 stride, const u8 *art, u32 size, u32 i, int dx)
{
    return rl_putc(px, stride, art, size, i, dx, 0, W);
}

static u32 rl_sprite_x(const u8 *art, u32 size, u32 i, u32 *w)
{
    const u8 *p = sprite(art, size, i);
    if (!p) {
        *w = 0;
        return GXI;
    }
    *w = rd16(p + 4);
    return rd16(p);
}

static void clear_rows(u32 *px, u32 stride, u32 y0, u32 y1)
{
    for (u32 y = y0; y < y1; y++) {
        u32 *row = px + y * stride;
        for (u32 x = 0; x < W; x += 8) {    /* V20：W = 720 是 8 的倍数，一次 8 个 */
            row[x] = 0;
            row[x + 1] = 0;
            row[x + 2] = 0;
            row[x + 3] = 0;
            row[x + 4] = 0;
            row[x + 5] = 0;
            row[x + 6] = 0;
            row[x + 7] = 0;
        }
    }
}

/* 清掉片边用的两段（片边关掉时也用）。 */
void roll_clear(u32 *px, u32 stride)
{
    clear_rows(px, stride, 0, TOP_Y1);
    clear_rows(px, stride, BOT_Y0, H);
}

/* V18 状态小图（和 make_roll18.py status_ref 同算法）：st[0] 电池 0..3 格 / 4 外接电 / 别的不画；st[1] 原厂白平衡码（WB_MAP 查序号，255 不画）；
 * st[2] 裁切 1 = 50mm / 2 = 71mm / 别的不画；st[3] 位 0 微距、位 1..7 曝光补偿码（1/3 档 + 16，0 = 不画；底部片边上方刻度尺，超出 ±3 停端点 + 外侧箭头）。电池、白平衡在顶部片边上（素材自带位置）；裁切、微距从 ST_X0 起依次往右排，间隔 ST_GAP。 */
static u32 st_draw(u32 *px, u32 stride, const u8 *art, u32 size, const u8 *st)
{
    u32 ids[2], n = 0, bad = 0;
    if (st[0] < 5)
        bad += put(px, stride, art, size, ID_BATT + st[0], 0);
    if (WB_MAP[st[1]] < N_WB)
        bad += put(px, stride, art, size, ID_WB + WB_MAP[st[1]], 0);
    if (st[2] == 1 || st[2] == 2)
        ids[n++] = ID_CROP + st[2] - 1;
    if (st[3] & 1)
        ids[n++] = ID_MACRO;
    int pen = ST_X0;
    for (u32 k = 0; k < n; k++) {
        u32 w, x = rl_sprite_x(art, size, ids[k], &w);
        bad += put(px, stride, art, size, ids[k], pen - ST_X0);
        pen += ((int)x - ST_X0) + (int)w + ST_GAP;
    }
    u32 code = st[3] >> 1; /* 曝光补偿：1/3 档 + 16（1..31），0 = 不画 */
    if (code) {
        int t = (int)code - 16, c = t < -9 ? -9 : (t > 9 ? 9 : t);
        bad += put(px, stride, art, size, ID_EVS, 0);
        bad += put(px, stride, art, size, ID_EVP, c * EV_STEP);
        if (t < -9)
            bad += put(px, stride, art, size, ID_EVL, 0);
        if (t > 9)
            bad += put(px, stride, art, size, ID_EVR, 0);
    }
    return bad;
}

/* expo：曝光读数块（26 字节，见 expo_draw；0 = 不画顶部片边和读数）。st：V18 状态小图 4 字节（0 = 不画）。
 * 返回：低 8 位 = 坏块数；0x100 = 参数不对（什么都没画，也没清）。 */
u32 roll_paint(u32 *px, u32 stride, const u8 *art, u32 size, u32 film, u32 count, u32 state, u32 toast, u32 slide,
               const u8 *expo, const u8 *st)
{
    if (!px || stride < W || !art || size < 8 + 4 * COUNT || rd32(art) != MAGIC || rd32(art + 4) != COUNT)
        return 0x100;
    if (film < 1 || film > FILMS || count > 36 || state > ST_FULL || slide > STEP)
        return 0x100;
    roll_clear(px, stride);
    u32 bad = 0;
    bad += put(px, stride, art, size, ID_TOPGRAD, 0);
    bad += put(px, stride, art, size, ID_BASE, 0);
    bad += put(px, stride, art, size, ID_CAN + film - 1, 0);
    bad += put(px, stride, art, size, ID_NAME + film - 1, 0);
    u32 cur = state == ST_READY ? count + 1 : count;
    if (cur < 1)
        cur = 1;
    if (cur > 36)
        cur = 36;
    if (state == ST_FULL) {
        bad += put(px, stride, art, size, ID_FULL36, 0);
        bad += put(px, stride, art, size, ID_FULLTXT, 0);
    } else if (toast & 1) {
        bad += put(px, stride, art, size, ID_TOAST, 0);
        u32 dig[2], nd = 0;
        if (cur >= 10)
            dig[nd++] = cur / 10;
        dig[nd++] = cur % 10;
        int x = 0;
        for (u32 k = 0; k < nd; k++) {
            u32 w, sx = rl_sprite_x(art, size, ID_TDIG + dig[k], &w);
            bad += put(px, stride, art, size, ID_TDIG + dig[k], x);
            x += (int)w + 1 + ((int)sx - GXI);
        }
        bad += put(px, stride, art, size, ID_TTAIL, x);
        bad += put(px, stride, art, size, ID_EXP, 0);
    } else {
        /* 帧号层：平常不裁（和 compose_ref 一样）；过片动画时裁在胶片名右边到 / 36 EXP 左边之间 */
        int s = (int)slide, xa = 0, xb = W;
        if (s > 0) {
            u32 w, nx = rl_sprite_x(art, size, ID_NAME + film - 1, &w), ew;
            xa = (int)(nx + w);
            xb = (int)rl_sprite_x(art, size, ID_EXP, &ew);
        }
        if (cur > 1)
            bad += rl_putc(px, stride, art, size, ID_SIDE + cur - 2, s - STEP, xa, xb);
        bad += rl_putc(px, stride, art, size, ID_CUR + cur - 1, s, xa, xb);
        if (cur < 36)
            bad += rl_putc(px, stride, art, size, ID_SIDE + cur, s + STEP, xa, xb);
        bad += put(px, stride, art, size, ID_EXP, 0);
    }
    if (expo)
        bad += expo_draw(px, stride, art, size, expo);
    bad += put(px, stride, art, size, ID_PILL + state, 0);
    if (state == ST_WIND)
        bad += put(px, stride, art, size, ID_HINT, 0);
    else if (toast & 2) /* V13：转到 U1–U3 */
        bad += put(px, stride, art, size, ID_UHINT, 0);
    else if (toast & 4) /* V13：录像模式 */
        bad += put(px, stride, art, size, ID_MHINT, 0);
    if (st)
        bad += st_draw(px, stride, art, size, st);
    return bad;
}

/* 曝光读数（计划 22.9，机主 2026-11-29 定稿）：顶部片边（ID_TOPSTRIP）+ 档位标 + 快门 / 光圈 / ISO 三栏。
 * f[0..23] = 3 个 8 字节串（0 结尾，最多 7 字，原厂格式化函数出的字）；f[24] = 档位码（0 P / 1 Tv / 2 Av / 3 M，别的不画）；
 * f[25] = 1：自动 ISO（ISO 栏标签换成两行「ISO / AUTO」，数字照常是测光出的值）。
 * 每栏一组居中于 COL_X[栏]，ISO 栏前加标签；ISO 串正好是 "AUTO"（原厂没给数字）= 画橙色 AUTO 框；空串那栏不画；不认识的字符跳过。
 * 和 make_roll13.py expo_ref 同算法。 */
static u32 expo_draw(u32 *px, u32 stride, const u8 *art, u32 size, const u8 *f)
{
    u32 bad = put(px, stride, art, size, ID_TOPSTRIP, 0);
    if (f[24] < N_MODES)
        bad += put(px, stride, art, size, ID_MODE + f[24], 0);
    u32 aiso = f[25] != 0;
    for (u32 col = 0; col < 3; col++) {
        const u8 *s = f + 8 * col;
        int w = 0;
        u32 n = 0;
        while (n < 7 && s[n]) {
            u32 k = (u32)s[n] - 32u;
            if (k < 96)
                w += GL_ADV[k];
            n++;
        }
        if (w == 0)
            continue;
        u32 autotxt = col == 2 && s[0] == 'A' && s[1] == 'U' && s[2] == 'T' && s[3] == 'O' && s[4] == 0;
        int lab = col == 2 ? (aiso ? ISOLA_ADV : ISOL_ADV) : 0;
        if (autotxt)
            w = AUTO_ADV;
        w += lab;
        int pen = COL_X[col] - w / 2;
        if (col == 2) {
            bad += put(px, stride, art, size, aiso ? ID_ISOLA : ID_ISOL, pen - GLX);
            pen += lab;
        }
        if (autotxt) {
            bad += put(px, stride, art, size, ID_AUTO, pen - GLX);
            continue;
        }
        for (u32 i = 0; i < n; i++) {
            u32 k = (u32)s[i] - 32u;
            if (k >= 96 || !GL_ADV[k])
                continue;
            bad += put(px, stride, art, size, ID_GL + GL_IDX[k], pen - GLX);
            pen += GL_ADV[k];
        }
    }
    return bad;
}

/* ------------------------------------------------------------------ 计数：这次编码算不算"拍了一张"
 * src/v13_film.s 的 jpeg_tex 在拍照模式（不是录像）、质感处理之前调 roll_shot(配置, AW_RAM 去重字, AW_RAM E6 块, 毫秒时钟)。
 * 条件和 tex_fx11.c tex_run 的安全检查一致（地址都在可写的内存段、编码请求 +0xC ≠ 0、输出 +0x10 = 1、回放编辑标志全 0、
 * 主图描述符合格），另外主图至少 200 万像素（手机遥控取景等小图不算）。
 * 同一张图编两次（RAW+JPEG：DNG 里的预览 + JPEG 文件）只算一次：主图尺寸 + 64 点指纹（和 tex_fx11.c 同一个 fp）
 *   · 和去重字里上一张（指纹高 16 位 + 时刻 / 32 毫秒低 16 位）相同、2 秒内 → 不算；
 *   · 和 E6 块（质感已处理过的那张，处理后的指纹）相同、2 秒内 → 不算（JPEG 出过质感后又编一次）。
 * 返回 1 = 算一张（去重字已更新），0 = 不算。 */
#define L1_TABLE 0x53004000u
#define RAM_LO 0x55000000u
#define RAM_HI 0x80000000u
#define E6_MAGIC 0x4157E609u
#define DUP_MS 2000u
#define MIN_PIX 2000000u

typedef struct {
    const u8 *y, *c;
    u32 w, h, s, fmt;
} rimg_t;

static int rl_ram_ok(u32 a, u32 len)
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

static u32 rmix(u32 h)
{
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    h *= 0x297A2D39u;
    h ^= h >> 15;
    return h;
}

static int rdesc(u32 d, rimg_t *m)
{
    if ((d & 3) || !rl_ram_ok(d, 0x18))
        return 0;
    u32 fmt = *(const u8 *)d;
    u32 y = *(const u32 *)(d + 4), c = *(const u32 *)(d + 8);
    u32 w = *(const u16 *)(d + 0x10), h = *(const u16 *)(d + 0x12), s = *(const u16 *)(d + 0x14);
    if (fmt != 1 && fmt != 2)
        return 0;
    if (w < 640 || h < 480 || w > 8192 || h > 8192 || ((w | h) & 1))
        return 0;
    if (s < w || s > 8192 || (s & 1) || ((y | c) & 1))
        return 0;
    u32 yl = s * (h - 1) + w;
    if (!rl_ram_ok(y, yl))
        return 0;
    m->y = (const u8 *)y;
    m->c = (const u8 *)c;
    m->w = w;
    m->h = h;
    m->s = s;
    m->fmt = fmt;
    return 1;
}

static u32 rfp(const rimg_t *m)
{
    u32 h = 0x9E3779B9u;
    for (u32 b = 0; b < 8; b++) {
        const u8 *r = m->y + ((2 * b + 1) * m->h / 16) * m->s;
        for (u32 a = 0; a < 8; a++)
            h = rmix(h ^ r[(2 * a + 1) * m->w / 16] ^ ((8 * b + a) << 8));
    }
    return h;
}

u32 roll_shot(u32 cfg, u32 *dup, const u32 *e6, u32 now)
{
    if ((cfg & 3) || !rl_ram_ok(cfg, 0x5C))
        return 0;
    u32 prop = *(const u32 *)(cfg + 0x34);
    if (!rl_ram_ok(prop, 0xB48))
        return 0;
    const u8 *p = (const u8 *)prop;
    u32 ed = p[0xAD9] | p[0xB40];
    for (u32 k = 0xAE4; k <= 0xAEE; k++)
        ed |= p[k];
    if (ed)
        return 0;
    u32 rq = *(const u32 *)(cfg + 0x38), ot = *(const u32 *)(cfg + 0x4C);
    if (!rl_ram_ok(rq, 0x10) || !((const u8 *)rq)[0xC] || !rl_ram_ok(ot, 0x14) || ((const u8 *)ot)[0x10] != 1)
        return 0;
    rimg_t m;
    if (!rdesc(*(const u32 *)(cfg + 0x3C), &m) || m.w * m.h < MIN_PIX)
        return 0;
    u32 wh = m.w | (m.h << 16), hv = rfp(&m);
    if (e6 && !((u32)e6 & 3) && rl_ram_ok((u32)e6, 16) && e6[1] == wh && e6[2] == hv && now - e6[3] < DUP_MS &&
        e6[0] == (E6_MAGIC ^ wh ^ hv ^ e6[3]))
        return 0;
    if (!dup || ((u32)dup & 3) || !rl_ram_ok((u32)dup, 4))
        return 0;
    u32 k = rmix(hv ^ wh) & 0xFFFF0000u, t = (now >> 5) & 0xFFFFu, old = *dup;
    if ((old & 0xFFFF0000u) == k && ((t - old) & 0xFFFFu) < DUP_MS / 32)
        return 0;
    *dup = k | t;
    return 1;
}

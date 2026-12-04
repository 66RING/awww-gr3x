/* V18：src/menu12.c 复制来（V12–V17 那份不动），include 换成 menu18_gl.h（tools/make_menu18.py），加 menu_void（作废三页的张数）。
 * 以下是 V12 的说明：V12 定稿：菜单页上固件叠加的动态部分（reports/v11-plan.md 22.11.1；素材 tools/make_menu12.py → src/menu12_art.bin）。
 * 卡上页面先画好（静态部分），这里再按状态盖块。所有块都是预先合成好底色的不透明块：只拷像素。
 * 画布每像素 u32 = R | G<<8 | B<<16 | A<<24（和页面原色块一样）。stride = 每行像素数。
 * 和 tools/make_menu12.py 的 compose_* 同一算法、逐像素一致（tools/emu_v12.py 核对）。每一步都查边界，素材坏了就少画。
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define W 720
#define H 480
#define MAGIC 0x32314E4Du /* "MN12" */
#include "menu18_gl.h"

static u32 rd16(const u8 *p) { return (u32)p[0] | ((u32)p[1] << 8); }
static u32 rd32(const u8 *p) { return rd16(p) | (rd16(p + 2) << 16); }

static const u8 *piece(const u8 *art, u32 size, u32 i)
{
    if (size < 8 + 4 * MN_COUNT || rd32(art) != MAGIC || rd32(art + 4) != MN_COUNT || i >= MN_COUNT)
        return 0;
    u32 o = rd32(art + 8 + 4 * i);
    if (o < 8 + 4 * MN_COUNT || o + 12 > size)
        return 0;
    const u8 *p = art + o;
    u32 nc = rd16(p + 8);
    if (nc == 0 || nc > 256 || o + 12 + 4 * nc > size)
        return 0;
    return p;
}

static u32 pw(const u8 *art, u32 size, u32 i)
{
    const u8 *p = piece(art, size, i);
    return p ? rd16(p + 4) : 0;
}

/* 块 i 画到 (x, y)；x / y < 0 = 用块自带的位置。返回块宽（坏 = 0） */
static u32 put(u32 *px, u32 stride, const u8 *art, u32 size, u32 i, int x, int y)
{
    const u8 *p = piece(art, size, i);
    if (!p)
        return 0;
    int x0 = x < 0 ? (int)rd16(p) : x, y0 = y < 0 ? (int)rd16(p + 2) : y;
    u32 w = rd16(p + 4), h = rd16(p + 6), nc = rd16(p + 8);
    const u8 *pal = p + 12, *r = pal + 4 * nc, *end = art + size;
    if (x0 < 0 || y0 < 0 || (u32)x0 + w > W || (u32)y0 + h > H)
        return 0;
    for (u32 yy = 0; yy < h; yy++) {
        u32 *row = px + (u32)(y0 + (int)yy) * stride + (u32)x0;
        u32 c = 0;
        while (c < w) {
            if (r + 2 > end)
                return 0;
            u32 n = r[0], k = r[1];
            r += 2;
            if (n == 0 || c + n > w || k >= nc)
                return 0;
            u32 s = rd32(pal + 4 * k);
            for (u32 j = 0; j < n; j++)
                row[c + j] = s;
            c += n;
        }
    }
    return w;
}

static void fill(u32 *px, u32 stride, u32 x0, u32 y0, u32 w, u32 h, u32 c)
{
    if (x0 + w > W || y0 + h > H)
        return;
    for (u32 y = y0; y < y0 + h; y++)
        for (u32 x = x0; x < x0 + w; x++)
            px[y * stride + x] = c;
}

/* 十进制位数（v < 100000） */
static u32 digits(u32 v, u32 *d)
{
    u32 n = 0;
    do {
        d[n++] = v % 10;
        v /= 10;
    } while (v && n < 5);
    return n; /* d[0] = 个位 */
}

/* 数字 v 用 base..base+9 那组块从 x 起往右画，返回画完的 x */
static int put_num(u32 *px, u32 stride, const u8 *art, u32 size, u32 base, u32 v, int x, int y)
{
    u32 d[5], n = digits(v, d);
    while (n--)
        x += (int)put(px, stride, art, size, base + d[n], x, y);
    return x;
}

static u32 num_w(const u8 *art, u32 size, u32 base, u32 v)
{
    u32 d[5], n = digits(v, d), w = 0;
    while (n--)
        w += pw(art, size, base + d[n]);
    return w;
}

/* 原色块文件（'AWC1'：u16 x, y, w, h + RGB，w = 0 结束）：卷盒 KnnA.CAN、缩略图 GBnn.THM。返回画了几块 */
u32 menu_blocks(u32 *px, u32 stride, const u8 *a, u32 size)
{
    if (size < 12 || rd32(a) != 0x31435741u) /* "AWC1" */
        return 0;
    u32 i = 4, k = 0;
    while (i + 8 <= size) {
        u32 x = rd16(a + i), y = rd16(a + i + 2), w = rd16(a + i + 4), h = rd16(a + i + 6);
        i += 8;
        if (w == 0 || h == 0 || x + w > W || y + h > H || i + w * h * 3 > size)
            break;
        for (u32 yy = 0; yy < h; yy++) {
            u32 *row = px + (y + yy) * stride + x;
            const u8 *s = a + i + yy * w * 3;
            for (u32 xx = 0; xx < w; xx++)
                row[xx] = (u32)s[3 * xx] | ((u32)s[3 * xx + 1] << 8) | ((u32)s[3 * xx + 2] << 16) | 0xFF000000u;
        }
        i += w * h * 3;
        k++;
    }
    return k;
}

/* AWWW相机「当前胶卷」上着卷没拍满（C2B）：张数、片条（待过片那格红框）、状态。count = 已拍 0..35，wait = 待过片 */
void menu_cam(u32 *px, u32 stride, const u8 *art, u32 size, u32 count, u32 wait)
{
    if (count > 36)
        count = 36;
    int x = put_num(px, stride, art, size, MN_BIG0, count, M_COUNT_X, -1);
    put(px, stride, art, size, MN_SLASH36, x + 8, -1);
    u32 xx = M_STRIP_X;
    for (u32 k = 0; k < 36; k++) {
        if (k && k % 6 == 0)
            xx += M_GROUP_GAP;
        fill(px, stride, xx, M_STRIP_Y, M_CELL_W + 1, M_CELL_H + 1, k < count ? C_SHOT : C_UNSHOT);
        if (wait && k + 1 == count) { /* 2 像素红框：外扩 1 */
            fill(px, stride, xx - 1, M_STRIP_Y - 1, M_CELL_W + 3, 2, C_RED);
            fill(px, stride, xx - 1, M_STRIP_Y + M_CELL_H, M_CELL_W + 3, 2, C_RED);
            fill(px, stride, xx - 1, M_STRIP_Y + 1, 2, M_CELL_H - 1, C_RED);
            fill(px, stride, xx + M_CELL_W, M_STRIP_Y + 1, 2, M_CELL_H - 1, C_RED);
        }
        xx += M_CELL_W + M_CELL_GAP;
    }
    put(px, stride, art, size, wait ? MN_LAMP_R : MN_LAMP_G, -1, -1);
    u32 lw = put(px, stride, art, size, wait ? MN_L_WAIT : MN_L_READY, -1, -1);
    x = M_PX0 + 24 + (int)lw + 14;
    if (wait) {
        put(px, stride, art, size, MN_H_WAIT, x, -1);
    } else {
        x += (int)put(px, stride, art, size, MN_H_NEXT_A, x, -1);
        x = put_num(px, stride, art, size, MN_HD0, count + 1, x, -1);
        put(px, stride, art, size, MN_H_NEXT_B, x, -1);
    }
}

/* 关机画面各页左栏第一行右侧小字：conf = 0 原厂 / k 第 k 张；sel = 第一行是不是选中（底色不同的两套） */
void menu_sd_left(u32 *px, u32 stride, const u8 *art, u32 size, u32 conf, u32 sel)
{
    u32 fac = sel ? MN_LS_FAC : MN_LU_FAC, a = sel ? MN_LS_A : MN_LU_A, b = sel ? MN_LS_B : MN_LU_B, d0 = sel ? MN_LS_D0 : MN_LU_D0;
    if (conf == 0) {
        u32 w = pw(art, size, fac);
        put(px, stride, art, size, fac, M_LEFT_RX - (int)w, -1);
        return;
    }
    u32 w = pw(art, size, a) + num_w(art, size, d0, conf) + pw(art, size, b);
    int x = M_LEFT_RX - (int)w;
    x += (int)put(px, stride, art, size, a, x, -1);
    x = put_num(px, stride, art, size, d0, conf, x, -1);
    put(px, stride, art, size, b, x, -1);
}

/* 关机画面「选择画面」（G1A/B/C）：idx = 正在看的那项（0 = 原厂），total = 项数（含原厂），conf = 已配置那项；
 * name / nlen = 这张在卡上的文件名（ASCII，idx > 0 时用）；thumb / tsize = 缩略图文件（AWC1，没有 = 0：画原厂占位图的底） */
void menu_sd(u32 *px, u32 stride, const u8 *art, u32 size, u32 idx, u32 total, u32 conf, const u8 *name, u32 nlen,
             const u8 *thumb, u32 tsize)
{
    if (total == 0)
        total = 1;
    if (idx >= total)
        idx = 0;
    /* 右上计数 */
    if (idx == 0) {
        put(px, stride, art, size, MN_CT_FAC, M_PX1 - (int)pw(art, size, MN_CT_FAC), -1);
    } else {
        u32 w = pw(art, size, MN_CT_SL) + num_w(art, size, MN_CT_S0, total - 1) + num_w(art, size, MN_CT_D0, idx);
        int x = M_PX1 - (int)w;
        x = put_num(px, stride, art, size, MN_CT_D0, idx, x, -1);
        x += (int)put(px, stride, art, size, MN_CT_SL, x, -1);
        put_num(px, stride, art, size, MN_CT_S0, total - 1, x, -1);
    }
    /* 框 + 图 */
    u32 on = idx == conf;
    for (u32 k = 0; k < 4; k++)
        put(px, stride, art, size, (on ? MN_FR1_0 : MN_FR0_0) + k, -1, -1);
    if (idx == 0 || !thumb || menu_blocks(px, stride, thumb, tsize) == 0)
        put(px, stride, art, size, MN_FACTORY, -1, -1);
    if (total > 1) {
        put(px, stride, art, size, MN_ARR_L, -1, -1);
        put(px, stride, art, size, MN_ARR_R, -1, -1);
        u32 n = total < M_DOT_MAX ? total : M_DOT_MAX;
        u32 cur = idx < n ? idx : n - 1;
        int sx = M_PCX - (int)(n - 1) * (M_DOT_PITCH / 2);
        for (u32 k = 0; k < n; k++)
            put(px, stride, art, size, k == cur ? MN_DOT_ON : MN_DOT_OFF, sx + (int)k * M_DOT_PITCH - 4, -1);
    } else {
        put(px, stride, art, size, MN_HINT, -1, -1);
    }
    /* 状态牌（右对齐），名字 + 小字 */
    u32 pill = on ? MN_PILL_ON : MN_PILL_OFF;
    int pill_x = M_PILL_RX - (int)pw(art, size, pill) + 1;
    put(px, stride, art, size, pill, pill_x, -1);
    int x;
    if (idx == 0) {
        x = M_PX0 + (int)put(px, stride, art, size, MN_N_FAC, -1, -1) + 12;
        put(px, stride, art, size, MN_S_FAC, x, -1);
        return;
    }
    x = M_PX0 + (int)put(px, stride, art, size, MN_N_A, -1, -1);
    x = put_num(px, stride, art, size, MN_N_D0, idx, x, -1);
    x += (int)put(px, stride, art, size, MN_N_B, x, -1) + 12;
    int lim = pill_x - 10 - (int)pw(art, size, MN_S_DIM);
    u32 dots = pw(art, size, MN_S_DOTS);
    for (u32 k = 0; k < nlen && k < M_FN_MAX; k++) {
        u32 c = name[k];
        if (c < 0x20 || c > 0x7E)
            c = '_';
        u32 g = MN_FN0 + (c - 0x20), w = pw(art, size, g);
        int rest = 0; /* 后面还有字时要给 "..." 留位 */
        if (k + 1 < nlen)
            rest = (int)dots;
        if (x + (int)w + rest > lim) {
            put(px, stride, art, size, MN_S_DOTS, x, -1);
            x += (int)dots;
            break;
        }
        x += (int)put(px, stride, art, size, g, x, -1);
    }
    put(px, stride, art, size, MN_S_DIM, x, -1);
}

/* V18 作废三页上「…这 N 张…」的 N：kind 0 = 确认页 C01C（红字）/ 1 = 删除中 C01D / 2 = 删完 C01E（金字），居中画在槽中心 M_Vk_X。
 * 返回画了的宽（0 = 没画：kind 不对或素材坏） */
u32 menu_void(u32 *px, u32 stride, const u8 *art, u32 size, u32 kind, u32 n)
{
    if (kind > 2)
        return 0;
    u32 base = kind == 0 ? MN_VR0 : MN_VG0;
    int cx = kind == 0 ? M_V0_X : kind == 1 ? M_V1_X : M_V2_X;
    if (n > 99)
        n = 99;
    u32 w = num_w(art, size, base, n);
    if (!w)
        return 0;
    put_num(px, stride, art, size, base, n, cx - (int)(w / 2), -1);
    return w;
}

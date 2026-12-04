/* V12 关机图导入（reports/v11-plan.md 22.5）：卡上 AWWW\SHUTDOWN.JPG 读进来的开头一段 → 能直接当关机图的 720x480 JPEG。
 * 本机（GR IIIx）拍的 JPG 在 APP7「RICOH\0」段里内嵌一张 720x480 baseline JPEG 预览（样张实测：段内偏移 62、约 56 KB，
 * 整段在文件头 0x20000 以内），原样抠出来就是原厂关机图的尺寸，不用在相机里解码缩放。
 * 另外：文件本身就是 720x480 baseline JPEG（而且整个读进来了、以 FFD9 结尾），整个用。
 * 结果搬到 buf 开头（写文件时缓冲从头开始），返回长度；不认识 = 0（调用方写占位，关机用原厂图）。
 * 与 tools/make_goodbye12.py extract() 逐字节一致（tools/emu_v12_gb.py 核对）。
 */
typedef unsigned char u8;
typedef unsigned int u32;

#define GB_W 720
#define GB_H 480

static u32 be16(const u8 *p)
{
    return ((u32)p[0] << 8) | p[1];
}

/* a[0..n) 是一个 JPEG（从 FFD8 起）：SOS 之前要有 SOF0（baseline）、8 位、高 GB_H、宽 GB_W、3 个分量。1 = 合格 */
static int is_gb_jpeg(const u8 *a, u32 n)
{
    if (n < 4 || a[0] != 0xFF || a[1] != 0xD8)
        return 0;
    u32 i = 2;
    while (i + 4 <= n) {
        if (a[i] != 0xFF)
            return 0;
        u32 m = a[i + 1];
        if (m == 0xFF) { /* 填充字节 */
            i++;
            continue;
        }
        u32 len = be16(a + i + 2);
        if (len < 2 || i + 2 + len > n)
            return 0;
        if (m == 0xC0)
            return len >= 17 && a[i + 4] == 8 && be16(a + i + 5) == GB_H && be16(a + i + 7) == GB_W && a[i + 9] == 3;
        if ((m >= 0xC1 && m <= 0xCF && m != 0xC4 && m != 0xC8 && m != 0xCC) || m == 0xDA)
            return 0; /* 别的 SOF（渐进、无损…）或者没见到 SOF 就开始扫描 */
        i += 2 + len;
    }
    return 0;
}

static u32 move_to_front(u8 *buf, u32 off, u32 len)
{
    for (u32 i = 0; i < len; i++)
        buf[i] = buf[off + i];
    return len;
}

/* buf[0..n) = 文件开头 n 字节，total = 文件总长 */
u32 gb_extract(u8 *buf, u32 n, u32 total)
{
    if (n < 4 || n > total || buf[0] != 0xFF || buf[1] != 0xD8)
        return 0;
    u32 i = 2;
    while (i + 4 <= n) {
        if (buf[i] != 0xFF)
            return 0;
        u32 m = buf[i + 1];
        if (m == 0xFF) {
            i++;
            continue;
        }
        u32 len = be16(buf + i + 2);
        if (len < 2 || i + 2 + len > n)
            return 0;
        const u8 *b = buf + i + 4;
        u32 bn = len - 2;
        if (m == 0xE7 && bn > 6 && b[0] == 'R' && b[1] == 'I' && b[2] == 'C' && b[3] == 'O' && b[4] == 'H' && b[5] == 0) {
            u32 s = 6, e;
            while (s + 3 <= bn && !(b[s] == 0xFF && b[s + 1] == 0xD8 && b[s + 2] == 0xFF))
                s++;
            if (s + 3 > bn)
                return 0;
            for (e = bn; e >= s + 4; e--)
                if (b[e - 2] == 0xFF && b[e - 1] == 0xD9)
                    break;
            if (e < s + 4 || !is_gb_jpeg(b + s, e - s))
                return 0;
            return move_to_front(buf, (u32)(b - buf) + s, e - s);
        }
        if (m == 0xDA || (m >= 0xC0 && m <= 0xCF && m != 0xC4 && m != 0xC8 && m != 0xCC)) {
            /* 到了主图：没有内嵌预览。文件本身合格、整个读进来了、FFD9 结尾 → 整个用 */
            if (n == total && buf[n - 2] == 0xFF && buf[n - 1] == 0xD9 && is_gb_jpeg(buf, n))
                return n;
            return 0;
        }
        i += 2 + len;
    }
    return 0;
}

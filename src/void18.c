/* V18 作废（机主 2026-11-30："作废全删除…严格执行"）：这一卷拍的照片编号清单（纯计算，读写文件、删照片在 src/v18_void.s）。
 * 清单 42 个字（168 字节），机内 I:\AWWW\SHOTS.DAT（这一卷，SH）和 I:\AWWW\VOID.DAT（删除队列，VD）同一格式：
 *   [0] 标志 'SH18' / 'VD18'  [1] 卷序号（上卷时新取，卡上 C:\AWWW\ROLLID.DAT 记同一个）  [2] 张数 n（0..36）
 *   [3] SH：下限 = 上卷时最近一张的编号（只收比它新的）；VD：作废后要装的卷（0 = 关开关）
 *   [4] SH：0；VD：下一张要删第几个（发删除之前先 +1 写回文件：断电最多少删一张，不会重删）
 *   [5..40] 编号：存储 << 24 | 文件夹号（100..999）<< 14 | 文件号（1..9999）   [41] 校验
 * 编号（拍摄文件信息字）里第 26–31 位是序号，清单里存的一律清掉。
 */
typedef unsigned int u32;

#define REC_WORDS 42
#define R_MAGIC 0
#define R_SERIAL 1
#define R_N 2
#define R_BASE 3
#define R_K 4
#define R_E 5
#define R_SUM 41
#define MAX_N 36
#define SH_MAGIC 0x38314853u /* "SH18" */
#define VD_MAGIC 0x38314456u /* "VD18" */
#define ENT_MASK 0x03FFFFFFu
#define POS_MASK 0x00FFFFFFu /* 文件夹 + 文件：新的照片这个数更大 */

static u32 rsum(const u32 *b)
{
    u32 h = 0x41570018u;
    for (u32 i = 0; i < R_SUM; i++)
        h = (h ^ b[i]) * 0x01000193u + i;
    return h;
}

/* 编号合格：序号位为 0、文件夹 100..999、文件 1..9999 */
u32 rec_ent_ok(u32 w)
{
    u32 dir = (w >> 14) & 0x3FFu, file = w & 0x3FFFu;
    return (w & ~ENT_MASK) == 0 && dir >= 100 && dir <= 999 && file >= 1 && file <= 9999;
}

/* 清单格式对：标志、n ≤ 36、k ≤ n、编号都合格、校验 */
u32 rec_ok(const u32 *b, u32 magic)
{
    if (!b || ((u32)b & 3) || b[R_MAGIC] != magic || b[R_N] > MAX_N || b[R_K] > b[R_N] || b[R_SUM] != rsum(b))
        return 0;
    for (u32 i = 0; i < b[R_N]; i++)
        if (!rec_ent_ok(b[R_E + i]))
            return 0;
    return 1;
}

void rec_seal(u32 *b)
{
    b[R_SUM] = rsum(b);
}

/* 新的一卷：序号 serial、下限 base（拍摄文件信息字，不合格 = 0 不设下限） */
void rec_init(u32 *b, u32 serial, u32 base)
{
    for (u32 i = 0; i < REC_WORDS; i++)
        b[i] = 0;
    b[R_MAGIC] = SH_MAGIC;
    b[R_SERIAL] = serial;
    base &= ENT_MASK;
    b[R_BASE] = rec_ent_ok(base) ? base : 0;
    rec_seal(b);
}

/* 往这一卷的清单里加一张（拍摄文件信息字）。不合格、不比下限新、已经有了、满 36 → 不加。返回 1 = 加了 */
u32 rec_add(u32 *b, u32 w)
{
    if (!rec_ok(b, SH_MAGIC))
        return 0;
    w &= ENT_MASK;
    if (!rec_ent_ok(w))
        return 0;
    if (b[R_BASE] && (w & POS_MASK) <= (b[R_BASE] & POS_MASK))
        return 0;
    u32 n = b[R_N];
    for (u32 i = 0; i < n; i++)
        if (b[R_E + i] == w)
            return 0;
    if (n >= MAX_N)
        return 0;
    b[R_E + n] = w;
    b[R_N] = n + 1;
    rec_seal(b);
    return 1;
}

/* 这一卷的清单 → 删除队列（就地改）：标志 VD、[3] = 作废后要装的卷、从第 0 张删起。清单不对 → 0 */
u32 rec_to_void(u32 *b, u32 target)
{
    if (!rec_ok(b, SH_MAGIC))
        return 0;
    b[R_MAGIC] = VD_MAGIC;
    b[R_BASE] = target;
    b[R_K] = 0;
    rec_seal(b);
    return 1;
}

/* 队列里下一张：→ 编号（k 已 +1、重新封好），没有了 / 队列不对 → 0 */
u32 rec_next(u32 *b)
{
    if (!rec_ok(b, VD_MAGIC) || b[R_K] >= b[R_N])
        return 0;
    u32 w = b[R_E + b[R_K]];
    b[R_K]++;
    rec_seal(b);
    return w;
}

/* 队列标成做完（k = n） */
void rec_finish(u32 *b)
{
    if (rec_ok(b, VD_MAGIC)) {
        b[R_K] = b[R_N];
        rec_seal(b);
    }
}

/* 新卷序号：两个数搅一下，保证不是 0 */
u32 rec_serial(u32 a, u32 b)
{
    u32 h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u);
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    h *= 0x297A2D39u;
    h ^= h >> 15;
    return h ? h : 1;
}

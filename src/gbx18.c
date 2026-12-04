/* V18：src/gbx.c 复制来（V12–V17 那份不动），只改 gbx_insert 名字存大写（机主卡是 exFAT，列目录原样给小写）。以下是 V12 的说明：V12 定稿：关机画面多张（reports/v11-plan.md 22.11.1）——卡上 AWWW_SHUTDOWN\ 和机内已导入的对账（纯计算，不碰文件）。
 * 机内 I:\AWWW\GB.IDX = Idx（固定大小）：已导入的图，按文件名排序；每张占一个"槽"1..GB_MAX，机内文件 GBss.JPG（关机图）/ GBss.THM（缩略图）。
 * conf = 已配置那张的槽（0 = 原厂）。ok = 0 的项：导入过但不认识（不是本机 JPG、也不是 720x480 baseline），列着免得每次重试，菜单里不显示。
 * 同步：打开 AWWW 菜单时 readdir 卡上文件夹 → gbx_insert 逐个放进新表（只收 .JPG / .JPEG，跳过 . 开头的，按名字排序取前 GB_MAX 个）
 *       → gbx_merge 和旧表对账：名字和大小都一样的沿用旧槽，别的分新槽、列进待导入；配置的那张没了 → 配置回原厂。
 */
typedef unsigned char u8;
typedef unsigned int u32;

#define GB_MAX 20
#define GB_NAME 52
#define GBI_MAGIC 0x31494247u /* "GBI1" */

typedef struct {
    u8 name[GB_NAME]; /* 0 结尾 */
    u32 size;
    u8 slot, ok, pad0, pad1;
} Ent;

typedef struct {
    u32 magic, n, conf;
    Ent e[GB_MAX];
} Idx;

u32 gbx_bytes(void)
{
    return (u32)sizeof(Idx);
}

static u32 lower(u32 c)
{
    return (c >= 'A' && c <= 'Z') ? c + 32 : c;
}

static u32 slen(const u8 *s, u32 max)
{
    u32 n = 0;
    while (n < max && s[n])
        n++;
    return n;
}

static int ncmp(const u8 *a, const u8 *b)
{
    for (u32 i = 0; i < GB_NAME; i++) {
        u32 x = lower(a[i]), y = lower(b[i]);
        if (x != y)
            return x < y ? -1 : 1;
        if (x == 0)
            return 0;
    }
    return 0;
}

/* 名字（0 结尾，最多 max 字节看）：.jpg / .jpe / .jpeg 结尾（不分大小写），不以 . 开头（macOS 的 ._ 文件）。
 * 原厂列目录只给 8.3 短名：IMG_20240101.jpeg 列出来是 IMG_20~1.JPE（tools/emu_dir12_probe.py 实测） */
u32 gbx_is_jpg(const u8 *name, u32 max)
{
    u32 n = slen(name, max);
    if (n < 5 || n >= max || name[0] == '.')
        return 0;
    if (lower(name[n - 4]) == '.' && lower(name[n - 3]) == 'j' && lower(name[n - 2]) == 'p' &&
        (lower(name[n - 1]) == 'g' || lower(name[n - 1]) == 'e'))
        return 1;
    if (n >= 6 && lower(name[n - 5]) == '.' && lower(name[n - 4]) == 'j' && lower(name[n - 3]) == 'p' && lower(name[n - 2]) == 'e' &&
        lower(name[n - 1]) == 'g')
        return 1;
    return 0;
}

/* 根目录列出来的一项是不是关机画面文件夹：AWWW_SHUTDOWN 的短名 AWWW_S~n（n 1..9），或者用户自己起的 8.3 名 AWWWSHUT */
u32 gbx_is_dir(const u8 *name, u32 max)
{
    static const u8 a[] = "awww_s~", b[] = "awwwshut";
    u32 n = slen(name, max);
    if (n == 8) {
        u32 i = 0;
        while (i < 7 && lower(name[i]) == a[i])
            i++;
        if (i == 7 && name[7] >= '1' && name[7] <= '9')
            return 1;
        i = 0;
        while (i < 8 && lower(name[i]) == b[i])
            i++;
        if (i == 8)
            return 1;
    }
    return 0;
}

void gbx_clear(Idx *x)
{
    u8 *p = (u8 *)x;
    for (u32 i = 0; i < sizeof(Idx); i++)
        p[i] = 0;
    x->magic = GBI_MAGIC;
}

/* 旧表能不能用（读进来的文件 size 字节） */
u32 gbx_valid(const Idx *x, u32 size)
{
    if (size != sizeof(Idx) || x->magic != GBI_MAGIC || x->n > GB_MAX || x->conf > GB_MAX)
        return 0;
    u32 used = 0;
    for (u32 i = 0; i < x->n; i++) {
        const Ent *e = &x->e[i];
        if (e->slot < 1 || e->slot > GB_MAX || (used >> e->slot) & 1 || e->name[GB_NAME - 1] != 0 || e->ok > 1)
            return 0;
        used |= 1u << e->slot;
    }
    return 1;
}

/* 按名字插进 x（排好序，最多 GB_MAX 个，多的丢掉最后的）。返回 1 = 放进去了 */
u32 gbx_insert(Idx *x, const u8 *name, u32 max, u32 size)
{
    Ent t;
    u32 n = slen(name, max);
    if (n > GB_NAME - 1)
        n = GB_NAME - 1;
    for (u32 i = 0; i < GB_NAME; i++) /* V18：存成大写（exFAT 卡原样返回 b.jpg 这种小写；打开不分大小写，菜单字形只有大写） */
        t.name[i] = i < n ? (name[i] >= 'a' && name[i] <= 'z' ? name[i] - 32 : name[i]) : 0;
    t.size = size;
    t.slot = t.ok = t.pad0 = t.pad1 = 0;
    u32 k = 0;
    while (k < x->n && ncmp(x->e[k].name, t.name) <= 0)
        k++;
    if (k >= GB_MAX)
        return 0;
    u32 last = x->n < GB_MAX ? x->n : GB_MAX - 1;
    for (u32 i = last; i > k; i--)
        x->e[i] = x->e[i - 1];
    x->e[k] = t;
    if (x->n < GB_MAX)
        x->n++;
    return 1;
}

/* nw（卡上刚列出来的，槽未定）和 old 对账：沿用的槽 ok 照旧，新的分空槽、下标记进 todo[]。
 * 返回 待导入个数 | 0x100（配置的那张没了，配置回原厂）| 0x200（和旧表完全一样，什么都不用写） */
u32 gbx_merge(Idx *nw, const Idx *old, u8 *todo)
{
    u32 used = 0, nt = 0, same = old->n == nw->n;
    for (u32 i = 0; i < nw->n; i++) {
        Ent *e = &nw->e[i];
        e->slot = 0;
        for (u32 j = 0; j < old->n; j++) {
            const Ent *o = &old->e[j];
            if (o->size == e->size && ncmp(o->name, e->name) == 0 && !((used >> o->slot) & 1)) {
                e->slot = o->slot;
                e->ok = o->ok;
                used |= 1u << o->slot;
                if (j != i)
                    same = 0;
                break;
            }
        }
        if (!e->slot)
            same = 0;
    }
    for (u32 i = 0; i < nw->n; i++) {
        Ent *e = &nw->e[i];
        if (e->slot)
            continue;
        u32 s = 1;
        while (s <= GB_MAX && ((used >> s) & 1))
            s++;
        e->slot = (u8)s; /* nw->n ≤ GB_MAX，一定有空槽 */
        e->ok = 0;
        used |= 1u << s;
        todo[nt++] = (u8)i;
    }
    nw->conf = 0;
    u32 lost = 0;
    if (old->conf) {
        if ((used >> old->conf) & 1) {
            for (u32 i = 0; i < nw->n; i++)
                if (nw->e[i].slot == old->conf && nw->e[i].ok)
                    nw->conf = old->conf;
        }
        if (nw->conf == 0)
            lost = 0x100;
    }
    return nt | lost | (same && nt == 0 ? 0x200 : 0);
}

/* 菜单里显示的张数（ok 的） */
u32 gbx_count(const Idx *x)
{
    u32 c = 0;
    for (u32 i = 0; i < x->n && i < GB_MAX; i++)
        c += x->e[i].ok;
    return c;
}

/* 第 k 张（1..count）在表里的下标；没有 = GB_MAX */
u32 gbx_at(const Idx *x, u32 k)
{
    for (u32 i = 0; i < x->n && i < GB_MAX; i++)
        if (x->e[i].ok && --k == 0)
            return i;
    return GB_MAX;
}

/* 槽 s 是第几张（1..count）；不在 / 0 = 0 */
u32 gbx_pos_of_slot(const Idx *x, u32 s)
{
    u32 k = 0;
    for (u32 i = 0; i < x->n && i < GB_MAX; i++) {
        if (!x->e[i].ok)
            continue;
        k++;
        if (x->e[i].slot == s)
            return k;
    }
    return 0;
}

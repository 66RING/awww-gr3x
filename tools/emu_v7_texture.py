"""V7 质感出图仿真：用 V7 完整补丁（菜单 + 35 卷出图 + 质感挂钩），按 V7 的存法（+0x55 颗粒、+0x56 HDF、+0x63 标志、+0x69 校验）核对颗粒和 HDF。
由 work/texture/emu_grain_hdf.py（调研稿）改来。

只读项目里的 RTOS 和 tools/（import，不改）；补丁只在仿真内存里打。
用法（在项目目录下）：
  .venv/bin/python -I tools/emu_v7_texture.py
核对：
  A. 原厂行为：标准色调(11) 即使属性里给了颗粒，0x536DB7D8 也写回 0；0x535131C0 对标准色调不看颗粒 → 不执行 DIGITAL_FILTER。
  B. 打补丁但质感全关（含没有主记录、校验不对、录像）：12 个原厂色调的 Make 输出（info 整块 + 拍摄属性 0x700..0x800）
     与原厂逐字节相同；0x535131C0 在一组属性组合上与原厂结果相同。
  C. 颗粒 弱/中/强：Make 后 prop+0x795 = 3/2/1，R2Y 块 +0x1F8 同步；DIGITAL_FILTER 被打开；
     原厂 SetEffectParameter(0x5350304C) 产出的 Effect 参数 +4（颗粒）= 3/2/1，其余（暗角/清晰度/HDR）不变。
  D. HDF 弱/中/强：prop+0x794 = 3/2/0，SetEffectParameter 产出清晰度 -1/-2/-4。
  E. 原厂带颗粒参数的色调（负片 22、高反差 16）：质感关时保留用户自己的颗粒；质感开时用质感的档位。
"""
import struct
import sys
from pathlib import Path

LAB = Path.cwd()
sys.path.insert(0, str(LAB / 'tools'))
import emu_tuning as T                       # noqa: E402
from build_awww import build                 # noqa: E402

from build_v7 import blob_and_patches     # noqa: E402

USER_REC = 0x55063F34
NEED_DF = 0x535131C0
SET_EFFECT = 0x5350304C
TEX_OFFS = (0x55, 0x56, 0x57, 0x61, 0x62)


def patches():
    base, blob, pt, syms, _ = blob_and_patches()
    p = dict(pt)
    cut = (base + 0xFFF) & ~0xFFF               # 追加区开头和 RTOS 末尾同一页：页内这段直接写，其余整页映射
    p[base] = blob[:cut - base]
    p[cut] = blob[cut - base:]
    return p, {k: syms[k] for k in ('tex_fx', 'tex_tune_wrap', 'tex_need_df')}


def rec_cb(tex=None, movie=0, bad_sum=False, aspect=0):
    """tex = (颗粒, HDF)；tex=None 表示不挂主记录。按 V7 质感存法封好。"""
    def f(e, st):
        if tex is None:
            e.w32(USER_REC, 0)
            return
        rec = e.alloc(0xB28)
        e.uc.mem_write(rec + 0x44, bytes([movie]))
        lv = [tex[0], tex[1], 0, 0, aspect]
        s = 0x51
        for o, v in zip(TEX_OFFS, lv):
            e.uc.mem_write(rec + o, bytes([v]))
            s ^= v
        e.uc.mem_write(rec + 0x63, bytes([0x3E]))
        e.uc.mem_write(rec + 0x69, bytes([(s ^ (1 if bad_sum else 0)) & 0xFF]))
        e.w32(USER_REC, rec)
    return f


def with_prop(cb, **bytes_at):
    def f(e, st):
        if cb:
            cb(e, st)
        for k, v in bytes_at.items():
            e.uc.mem_write(st + int(k[1:], 16), bytes([v]))
    return f


def run_make(tu, tone, extra):
    from unicorn import UC_HOOK_CODE
    from unicorn import arm_const as A
    tu.blk = []
    if not getattr(tu, 'hooked', False):
        tu.e.uc.hook_add(UC_HOOK_CODE, lambda uc, a, s, _: tu.blk.append(uc.reg_read(A.UC_ARM_REG_R0)),
                         begin=0x536DB7D8, end=0x536DB7D8)
        tu.hooked = True
    info = tu.make(tone, extra)
    st = tu.si + T.SI_STILL
    prop = bytes(tu.e.uc.mem_read(st, 0x800))
    return info, prop, st


def need_df(e, st):
    cfg = e.alloc(0x40)
    e.call(NEED_DF, cfg, st)
    return e.uc.mem_read(cfg + 0x24, 1)[0]


def effect_params(e, st):
    obj, par = e.alloc(0x40), e.alloc(0x20)
    e.w32(obj + 0x10, par)
    e.uc.mem_write(st + 0x7B6, bytes([0]))              # 画幅 3:2
    e.uc.mem_write(st + 0x7B8, struct.pack('<f', 1.0))
    e.call(SET_EFFECT, obj, st, 1)
    sh, cl, gr, hd = struct.unpack('<4h', e.uc.mem_read(par, 8))
    return dict(暗角=sh, 清晰度=cl, 颗粒=gr, HDR=hd)


def tex(grain=0, hdf=0):
    return (grain, hdf)


def main():
    P, syms = patches()
    print('补丁：', {k: hex(v) for k, v in syms.items()})
    ok = True

    # ---- A. 原厂 ----
    tu = T.Tuning()
    _, prop, st = run_make(tu, 11, with_prop(None, x795=2))
    a_g, a_df = prop[0x795], need_df(tu.e, st)
    print(f'A 原厂 标准色调、属性预置颗粒 2 → Make 后 prop+0x795={a_g}，DIGITAL_FILTER={a_df}')
    ok &= (a_g == 0 and a_df == 0)

    # ---- B. 质感关：与原厂逐字节相同 ----
    offs = [None, rec_cb((0, 0)), rec_cb(tex(3, 3), movie=1), rec_cb(tex(3, 3), bad_sum=True)]
    same = True
    for tone in range(11, 23):
        ref = run_make(T.Tuning(), tone, None)[:2]
        for cb in offs:
            got = run_make(T.Tuning(rom_patch=P), tone, cb)[:2]
            if got[0] != ref[0] or got[1][0x700:] != ref[1][0x700:]:
                same = False
                print('  B 不同：色调', tone, T.diff_ranges(ref[0], got[0])[:4])
    print('B 质感关（无主记录/全关/录像/校验错）× 12 个原厂色调：Make 输出与原厂', '逐字节相同' if same else '不同')
    ok &= same

    stock, pt = T.Tuning(), T.Tuning(rom_patch=P)
    rec_cb((0, 0))(pt.e, None)
    grid_same, n = True, 0
    for tone in list(range(0, 25)):
        for s793 in (4, 2):
            for s794 in (4, 6):
                for s795 in (0, 2):
                    for s796 in (0, 1):
                        r = []
                        for tu in (stock, pt):
                            st = tu.si + T.SI_STILL
                            tu.e.uc.mem_write(st + 0x77C, bytes([tone]))
                            tu.e.uc.mem_write(st + 0x793, bytes([s793, s794, s795, s796]))
                            r.append(need_df(tu.e, st))
                        n += 1
                        grid_same &= r[0] == r[1]
    print(f'B 0x535131C0：质感关时 {n} 种属性组合与原厂', '全部相同' if grid_same else '有不同')
    ok &= grid_same

    # ---- C/D. 颗粒、HDF ----
    names = ['关', '弱', '中', '强']
    for g in range(4):
        tu = T.Tuning(rom_patch=P)
        info, prop, st = run_make(tu, 11, rec_cb(tex(grain=g)))
        df, ep = need_df(tu.e, st), effect_params(tu.e, st)
        r2y = struct.unpack('<h', tu.e.uc.mem_read(tu.blk[-1] + 0x1F8, 2))[0]
        print(f'C 颗粒{names[g]}：prop+0x795={prop[0x795]} 参数块+0x1F8={r2y} DIGITAL_FILTER={df} Effect={ep}')
        exp = [0, 3, 2, 1][g]
        ok &= prop[0x795] == exp and r2y == exp and ep['颗粒'] == exp and df == (1 if g else 0) and ep['清晰度'] == 0
    for h in range(4):
        tu = T.Tuning(rom_patch=P)
        info, prop, st = run_make(tu, 11, rec_cb(tex(hdf=h)))
        df, ep = need_df(tu.e, st), effect_params(tu.e, st)
        print(f'D HDF{names[h]}：prop+0x794={prop[0x794]} DIGITAL_FILTER={df} Effect={ep}')
        exp = [0, -1, -2, -4][h]
        ok &= ep['清晰度'] == exp and df == (1 if h else 0) and ep['颗粒'] == 0

    # ---- E. 原厂带颗粒的色调 ----
    for tone in (22, 16):
        for t in ((0, 0), tex(grain=3)):
            tu = T.Tuning(rom_patch=P)
            info, prop, st = run_make(tu, tone, with_prop(rec_cb(t), x795=3))
            ep = effect_params(tu.e, st)
            print(f'E 色调 {tone} 用户颗粒=3(原厂最弱) 质感颗粒={"强" if t[0] else "关"} → Effect 颗粒={ep["颗粒"]}')
            ok &= ep['颗粒'] == (1 if t[0] else 3)

    # ---- F. 选了胶片再开质感：胶片出图不受影响，只多颗粒 / 清晰度 ----
    from emu_film_tone import user_record, both

    def tex_on_rec(g, h):
        def f(e, st):
            rec = e.r32(USER_REC) if hasattr(e, 'r32') else struct.unpack('<I', e.uc.mem_read(USER_REC, 4))[0]
            lv, sm = [g, h, 0, 0, 0], 0x51
            for o, v in zip(TEX_OFFS, lv):
                e.uc.mem_write(rec + o, bytes([v]))
                sm ^= v
            e.uc.mem_write(rec + 0x63, bytes([0x3E, 0, 0, 0, 0, 0, sm]))
        return f
    for n in (5, 13, 35):
        only = run_make(T.Tuning(rom_patch=P), 11, user_record((n, 0, 0)))
        off = run_make(T.Tuning(rom_patch=P), 11, both(user_record((n, 0, 0)), tex_on_rec(0, 0)))
        tu = T.Tuning(rom_patch=P)
        on = run_make(tu, 11, both(user_record((n, 0, 0)), tex_on_rec(3, 2)))
        ep = effect_params(tu.e, on[2])
        dif = T.diff_ranges(only[0], on[0])
        f_ok = off[0] == only[0] and off[1][0x700:] == only[1][0x700:] and on[1][0x795] == 1 and on[1][0x794] == 2 \
            and ep['颗粒'] == 1 and ep['清晰度'] == -2 and need_df(tu.e, on[2]) == 1
        print(f'F 第 {n} 卷：质感全关 = 只选胶片 {off[0] == only[0]}；颗粒强 + HDF 中 → 颗粒 {ep["颗粒"]} 清晰度 {ep["清晰度"]}；出图块差异 {dif[:4]}', '通过' if f_ok else '失败')
        ok &= f_ok

    print('全部通过' if ok else '有失败项')
    (LAB / 'work/build').mkdir(exist_ok=True)
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)

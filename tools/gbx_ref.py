"""src/gbx.c 电脑端自测（clang 编成动态库，ctypes 调）：卡上 AWWW_SHUTDOWN\\ 和机内已导入表的对账。
用法：.venv/bin/python -I tools/gbx_ref.py"""
import ctypes
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB

GB_MAX, GB_NAME = 20, 52


class Ent(ctypes.Structure):
    _fields_ = [('name', ctypes.c_ubyte * GB_NAME), ('size', ctypes.c_uint32), ('slot', ctypes.c_ubyte), ('ok', ctypes.c_ubyte),
                ('p0', ctypes.c_ubyte), ('p1', ctypes.c_ubyte)]


class Idx(ctypes.Structure):
    _fields_ = [('magic', ctypes.c_uint32), ('n', ctypes.c_uint32), ('conf', ctypes.c_uint32), ('e', Ent * GB_MAX)]


def lib():
    so = Path(tempfile.mkdtemp()) / 'gbx.dylib'
    subprocess.run(['xcrun', 'clang', '-O2', '-Wall', '-Werror', '-shared', '-o', str(so), str(LAB / 'src/gbx.c')], check=True)
    return ctypes.CDLL(str(so))


def names(x):
    return [(bytes(x.e[i].name).rstrip(b'\0').decode(), x.e[i].slot, x.e[i].ok) for i in range(x.n)]


def main():
    L = lib()
    ok = True

    def check(c, msg):
        nonlocal ok
        print(('通过 ' if c else '失败 ') + msg)
        ok &= bool(c)

    check(L.gbx_bytes() == ctypes.sizeof(Idx) == 1212, f'表大小 {L.gbx_bytes()}')
    for n, want in [(b'R0001234.JPG', 1), (b'IMG_20~1.JPE', 1), (b'a.jpeg', 1), (b'B.JPG', 1), (b'._R01.JPG', 0), (b'NOTE.TXT', 0),
                    (b'.JPG', 0), (b'X.JPGX', 0)]:
        check(L.gbx_is_jpg(n, 13) == want, f'is_jpg {n}')
    for n, want in [(b'AWWW_S~1', 1), (b'awww_s~2', 1), (b'AWWWSHUT', 1), (b'AWWW_S~0', 0), (b'AWWW', 0), (b'DCIM', 0)]:
        check(L.gbx_is_dir(n, 13) == want, f'is_dir {n}')

    def fresh(items):
        x = Idx()
        L.gbx_clear(ctypes.byref(x))
        for nm, sz in items:
            L.gbx_insert(ctypes.byref(x), nm, 13, sz)
        return x

    x = fresh([(b'R3.JPG', 3), (b'b.jpg', 2), (b'A1.JPG', 1)])
    check([n for n, _, _ in names(x)] == ['A1.JPG', 'b.jpg', 'R3.JPG'], f'排序（不分大小写） {names(x)}')
    many = fresh([(f'F{k:02d}.JPG'.encode(), k) for k in range(30, 0, -1)])
    check(many.n == 20 and names(many)[0][0] == 'F01.JPG' and names(many)[-1][0] == 'F20.JPG', '多于 20 张取前 20')

    old = Idx()
    L.gbx_clear(ctypes.byref(old))
    todo = (ctypes.c_ubyte * GB_MAX)()
    nw = fresh([(b'A1.JPG', 1), (b'B2.JPG', 2)])
    r = L.gbx_merge(ctypes.byref(nw), ctypes.byref(old), todo)
    check(r == 2 and list(todo[:2]) == [0, 1] and [s for _, s, _ in names(nw)] == [1, 2], f'首次：2 张待导入 r={r:#x} {names(nw)}')
    for i in range(nw.n):
        nw.e[i].ok = 1
    nw.conf = 2
    old = nw
    nw = fresh([(b'A1.JPG', 1), (b'B2.JPG', 2)])
    r = L.gbx_merge(ctypes.byref(nw), ctypes.byref(old), todo)
    check(r == 0x200 and nw.conf == 2, f'没变化 r={r:#x}')
    nw = fresh([(b'A0.JPG', 9), (b'A1.JPG', 1), (b'B2.JPG', 2)])
    r = L.gbx_merge(ctypes.byref(nw), ctypes.byref(old), todo)
    check(r == 1 and todo[0] == 0 and names(nw) == [('A0.JPG', 3, 0), ('A1.JPG', 1, 1), ('B2.JPG', 2, 1)] and nw.conf == 2,
          f'新加一张插在前面，旧槽沿用 r={r:#x} {names(nw)}')
    nw = fresh([(b'A1.JPG', 1)])
    r = L.gbx_merge(ctypes.byref(nw), ctypes.byref(old), todo)
    check(r == 0x100 and nw.conf == 0, f'配置的那张删了 → 回原厂 r={r:#x}')
    nw = fresh([(b'A1.JPG', 1), (b'B2.JPG', 5)])
    r = L.gbx_merge(ctypes.byref(nw), ctypes.byref(old), todo)
    check(r == 0x101 and names(nw)[1] == ('B2.JPG', 2, 0) and nw.conf == 0, f'同名换了图（大小变）→ 重新导入、配置回原厂 r={r:#x} {names(nw)}')
    old.e[0].ok = 0
    check(L.gbx_count(ctypes.byref(old)) == 1 and L.gbx_at(ctypes.byref(old), 1) == 1 and L.gbx_at(ctypes.byref(old), 2) == 20 and
          L.gbx_pos_of_slot(ctypes.byref(old), 2) == 1 and L.gbx_pos_of_slot(ctypes.byref(old), 1) == 0, '不认识的不算张数')
    check(L.gbx_valid(ctypes.byref(old), 1212) == 1 and L.gbx_valid(ctypes.byref(old), 1000) == 0, 'valid')
    old.e[1].slot = 1
    old.e[0].slot = 1
    check(L.gbx_valid(ctypes.byref(old), 1212) == 0, '槽重复 → 表作废')
    print('全部通过' if ok else '有失败')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()

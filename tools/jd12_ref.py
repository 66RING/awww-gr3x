"""src/jd12.c 的电脑版（同一份 C 用本机 clang 编成动态库，ctypes 调）：固件里跑的结果要和它逐字节相同；
另外和 PIL（libjpeg）解出来、同样居中裁切 + 面积平均缩小的结果比，误差要小。
用法：.venv/bin/python -I tools/jd12_ref.py [--selftest]
"""
import ctypes
import io
import subprocess
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB

SRC = LAB / 'src/jd12.c'
_lib = None


def lib():
    global _lib
    if _lib is None:
        td = Path(tempfile.mkdtemp())
        so = td / 'jd12.dylib'
        subprocess.run(['xcrun', 'clang', '-O2', '-fwrapv', '-shared', '-o', str(so), str(SRC)], check=True)
        _lib = ctypes.CDLL(str(so))
        _lib.jd_work_bytes.restype = ctypes.c_uint32
        _lib.jd_thumb.restype = ctypes.c_uint32
        _lib.jd_thumb.argtypes = [ctypes.c_char_p, ctypes.c_uint32, ctypes.c_char_p, ctypes.c_uint32, ctypes.c_uint32, ctypes.c_void_p]
    return _lib


def thumb(jpg, ow, oh):
    L = lib()
    out = ctypes.create_string_buffer(ow * oh * 3)
    work = ctypes.create_string_buffer(L.jd_work_bytes())
    ok = L.jd_thumb(jpg, len(jpg), out, ow, oh, work)
    return out.raw if ok else None


def pil_thumb(jpg, ow, oh):
    im = Image.open(io.BytesIO(jpg)).convert('RGB')
    W, H = im.size
    if W * oh > H * ow:
        cw = H * ow // oh
        x0, y0, ch = (W - cw) // 2, 0, H
    else:
        ch = W * oh // ow
        x0, y0, cw = 0, (H - ch) // 2, W
    a = np.asarray(im).astype(np.int64)
    xm = np.full(W, -1)
    ym = np.full(H, -1)
    xm[x0:x0 + cw] = (np.arange(cw) * ow) // cw
    ym[y0:y0 + ch] = (np.arange(ch) * oh) // ch
    acc = np.zeros((oh, ow, 3), np.int64)
    cnt = np.zeros((oh, ow), np.int64)
    for y in range(H):
        if ym[y] < 0:
            continue
        sel = xm >= 0
        np.add.at(acc[ym[y]], xm[sel], a[y, sel])
        np.add.at(cnt[ym[y]], xm[sel], 1)
    return ((acc + cnt[..., None] // 2) // cnt[..., None]).astype(np.uint8).tobytes()


def selftest():
    samples = sorted((LAB / 'work/v12/样张_只读_勿外传').glob('*.JPG'))
    from make_goodbye12 import from_file
    cases = []
    for p in samples[:3]:
        gb = from_file(p)
        if gb:
            cases.append((p.name + ' 内嵌预览', gb))
    src = Image.open(LAB / 'work/v12/AWWW相机/S06_关机画面_选择（已配置）.png').convert('RGB')
    for name, kw in (('4:2:0', dict(subsampling=2)), ('4:2:2', dict(subsampling=1)), ('4:4:4', dict(subsampling=0)),
                     ('灰度', None), ('重启间隔', dict(subsampling=2, restart_marker_blocks=3)), ('竖图', 'tall'),
                     ('渐进（应拒绝）', dict(progressive=True))):
        b = io.BytesIO()
        im = src
        if kw == 'tall':
            im, kw = src.transpose(Image.ROTATE_90), dict(subsampling=2)
        if kw is None:
            src.convert('L').save(b, 'JPEG', quality=90)
        else:
            im.save(b, 'JPEG', quality=90, **kw)
        cases.append((name, b.getvalue()))
    ok_all = True
    for name, jpg in cases:
        got = thumb(jpg, 300, 200)
        if '渐进' in name:
            ok = got is None
            print(f'{name}: 返回 {"失败（对）" if ok else "成功（不对）"}')
        else:
            ref = pil_thumb(jpg, 300, 200)
            d = np.abs(np.frombuffer(got, np.uint8).astype(int) - np.frombuffer(ref, np.uint8).astype(int)) if got else None
            ok = got is not None and d.mean() < 1.0 and (d.max() <= 2 if name in ('4:4:4', '灰度') else True)   # 色度放大：PIL 平滑插值、我们最近邻，只在彩色锐边差得多
            print(f'{name}: {"解出" if got else "失败"}', f'和 PIL 平均差 {d.mean():.2f} 最大 {d.max()}' if got else '')
        ok_all &= ok
    print('结论：', '通过' if ok_all else '失败')
    return ok_all


if __name__ == '__main__':
    sys.exit(0 if selftest() else 1)

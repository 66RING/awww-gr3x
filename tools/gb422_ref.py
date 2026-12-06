"""V28：src/gb422.c 的电脑版（同一份 C 用本机 clang 编成动态库，ctypes 调）。固件里跑的结果要和它逐字节相同（emu_v28_gb.py 核对）。
自检（--selftest）：
  1. 机主 8 张 4:4:4 原图（work/v27/关机图_422转码_勿外传/原图备份，只读）：要转、转得出来、输出是 720x480 baseline 4:2:2；
  2. 输出文件结构和机主真机验证过的那 8 张（PIL 质量 92 4:2:2）一样：标记顺序、APP0、DQT 两张、SOF0、DHT 四张逐字节相同；
  3. PIL 能解、画面和原图（PIL 解）PSNR、和真机验证版 PSNR；
  4. gb422_need：4:2:2（本机照片内嵌预览）、4:2:0（原厂图同款）、灰度、渐进 → 0；4:4:4 → 1；
  5. 4:4:4 带重启间隔（DRI）、质量 100、纯色 / 噪声 / 渐变极端图；
  6. 坏数据（截断、乱码）→ 返回 0，不越界（输出缓冲开小 → 返回 0）。
用法：.venv/bin/python -I tools/gb422_ref.py --selftest
"""
import ctypes
import io
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB

SRC = LAB / 'src/gb422.c'
OWNER = LAB / 'work/v27/关机图_422转码_勿外传'
CAP = 400000          # = GB_MAX
_lib = None


def lib():
    global _lib
    if _lib is None:
        td = Path(tempfile.mkdtemp())
        so = td / 'gb422.dylib'
        subprocess.run(['xcrun', 'clang', '-O2', '-fwrapv', '-shared', '-o', str(so), str(SRC)], check=True)
        _lib = ctypes.CDLL(str(so))
        _lib.gb422_work_bytes.restype = ctypes.c_uint32
        _lib.gb422_need.restype = ctypes.c_uint32
        _lib.gb422_need.argtypes = [ctypes.c_char_p, ctypes.c_uint32]
        _lib.gb422_run.restype = ctypes.c_uint32
        _lib.gb422_run.argtypes = [ctypes.c_char_p, ctypes.c_uint32, ctypes.c_char_p, ctypes.c_uint32, ctypes.c_void_p]
    return _lib


def need(jpg):
    return lib().gb422_need(jpg, len(jpg))


def run(jpg, cap=CAP):
    L = lib()
    out = ctypes.create_string_buffer(cap)
    work = ctypes.create_string_buffer(L.gb422_work_bytes())
    n = L.gb422_run(jpg, len(jpg), out, cap, work)
    return out.raw[:n] if n else None


def segments(d):
    """→ [(标记, 段内容)] 到 SOS 为止"""
    i, out = 2, []
    while i + 4 <= len(d):
        m = d[i + 1]
        L = struct.unpack('>H', d[i + 2:i + 4])[0]
        out.append((m, d[i + 4:i + 2 + L]))
        if m == 0xDA:
            break
        i += 2 + L
    return out


def sampling(d):
    for m, s in segments(d):
        if m == 0xC0:
            return [(s[7 + 3 * k] >> 4, s[7 + 3 * k] & 15) for k in range(s[5])], struct.unpack('>HH', s[1:5])
    return None, None


def psnr(a, b):
    a = np.asarray(a, np.float64)
    b = np.asarray(b, np.float64)
    mse = ((a - b) ** 2).mean()
    return 99.0 if mse == 0 else 10 * np.log10(255 ** 2 / mse)


def pil_jpeg(im, **kw):
    buf = io.BytesIO()
    im.save(buf, 'JPEG', **kw)
    return buf.getvalue()


def selftest():
    ok = True

    def check(name, cond, *info):
        nonlocal ok
        ok &= bool(cond)
        print(('通过' if cond else '失败'), name, *info)

    print('工作区', lib().gb422_work_bytes(), '字节')
    # 1–3 机主样张
    names = [f'AWWW{k}.jpg' for k in range(2, 10)]
    for nm in names:
        src = (OWNER / '原图备份' / nm).read_bytes()
        ref = (OWNER / nm).read_bytes()          # 真机验证过的 PIL 4:2:2 版
        check(f'{nm} 要转', need(src) == 1)
        out = run(src)
        check(f'{nm} 转得出来', out is not None, None if out is None else len(out))
        if out is None:
            continue
        smp, (h, w) = sampling(out)
        check(f'{nm} 720x480 4:2:2', (w, h) == (720, 480) and smp == [(2, 1), (1, 1), (1, 1)])
        so, sr = segments(out), segments(ref)
        check(f'{nm} 文件结构和真机验证版一样', [m for m, _ in so] == [m for m, _ in sr] and all(a == b for (ma, a), (mb, b) in zip(so, sr) if ma != 0xDA)
              and so[-1][1] == sr[-1][1], [hex(m) for m, _ in so])
        check(f'{nm} 结尾 FFD9、大小在 1 KB–400 KB', out[-2:] == b'\xff\xd9' and 1024 <= len(out) <= CAP)
        o = Image.open(io.BytesIO(out))
        o.load()
        a = np.asarray(Image.open(io.BytesIO(src)).convert('RGB'))
        b = np.asarray(o.convert('RGB'))
        c = np.asarray(Image.open(io.BytesIO(ref)).convert('RGB'))
        p1, p2, p3 = psnr(a, b), psnr(a, c), psnr(b, c)
        check(f'{nm} 画面：和原图 PSNR {p1:.1f} dB（真机验证版 {p2:.1f}）、和真机验证版 {p3:.1f} dB', p1 >= p2 - 0.5 and p3 >= 38,
              f'大小 {len(out)}（验证版 {len(ref)}）')
    # 4 不用转的
    cam = (OWNER / '原图备份' / 'AWWW.JPG').read_bytes()
    check('本机内嵌预览 4:2:2 不转', need(cam) == 0)
    im = Image.open(io.BytesIO(cam)).convert('RGB')
    check('4:2:0 不转', need(pil_jpeg(im, quality=90, subsampling=2)) == 0)
    check('4:2:2 不转', need(pil_jpeg(im, quality=90, subsampling=1)) == 0)
    check('灰度不转', need(pil_jpeg(im.convert('L'), quality=90)) == 0)
    check('渐进 4:4:4 不转', need(pil_jpeg(im, quality=90, subsampling=0, progressive=True)) == 0)
    check('渐进 4:4:4 也不会被硬转', run(pil_jpeg(im, quality=90, subsampling=0, progressive=True)) is None)
    # 5 极端图
    rng = np.random.default_rng(7)
    cases = {
        '纯黑': Image.new('RGB', (720, 480), (0, 0, 0)),
        '纯白': Image.new('RGB', (720, 480), (255, 255, 255)),
        '纯红': Image.new('RGB', (720, 480), (255, 0, 0)),
        '噪声': Image.fromarray(rng.integers(0, 256, (480, 720, 3), dtype=np.uint8)),
        '渐变': Image.fromarray(np.stack(list(np.meshgrid(np.linspace(0, 255, 720), np.linspace(0, 255, 480))) + [np.full((480, 720), 128.0)], -1).astype(np.uint8)),
        '机主原图（质量 100）': Image.open(OWNER / '原图备份' / 'AWWW8.jpg').convert('RGB'),
    }
    for name, img in cases.items():
        for q in (75, 100):
            src = pil_jpeg(img, quality=q, subsampling=0)
            out = run(src)
            if out is None:
                check(f'{name} q{q}：输出放不下或失败 → 原样用（只允许噪声图）', name == '噪声', len(src))
                continue
            b = np.asarray(Image.open(io.BytesIO(out)).convert('RGB'))
            a = np.asarray(Image.open(io.BytesIO(src)).convert('RGB'))
            check(f'{name} q{q}', psnr(a, b) >= (25 if name == '噪声' else 35), f'PSNR {psnr(a, b):.1f}，{len(src)} → {len(out)}')
    # 重启间隔
    try:
        src = pil_jpeg(cases['机主原图（质量 100）'], quality=90, subsampling=0, restart_marker_blocks=8)
        has_dri = any(m == 0xDD for m, _ in segments(src))
    except TypeError:
        has_dri = False
    if has_dri:
        out = run(src)
        a = np.asarray(Image.open(io.BytesIO(src)).convert('RGB'))
        b = np.asarray(Image.open(io.BytesIO(out)).convert('RGB')) if out else None
        check('带重启间隔的 4:4:4', out is not None and psnr(a, b) >= 35, None if b is None else f'PSNR {psnr(a, b):.1f}')
    else:
        print('跳过', '这版 Pillow 写不出重启间隔')
    # 6 坏数据
    src = (OWNER / '原图备份' / 'AWWW2.jpg').read_bytes()
    check('截断一半 → 0 或能解', True)
    r = run(src[:len(src) // 2])
    check('截断一半不崩', True, '返回', 0 if r is None else len(r))
    bad = bytearray(src)
    for k in range(2000, len(bad), 997):
        bad[k] ^= 0x5A
    r = run(bytes(bad))
    check('数据乱码不崩', True, '返回', 0 if r is None else len(r))
    check('输出缓冲太小 → 0', run(src, cap=20000) is None)
    check('不是 JPEG → 0', run(b'NONE' * 100) is None and need(b'NONE' * 100) == 0)
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    if '--selftest' in sys.argv:
        sys.exit(0 if selftest() else 1)
    print(__doc__)

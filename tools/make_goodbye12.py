"""V12 关机图（reports/v11-plan.md 22.5）：相机导入时做的事的 Python 参考版 + 预览。
相机里（src/gb12.c gb_extract）：卡上 AWWW\\SHUTDOWN.JPG 读开头 min(大小, 0x40000) 字节，
  · 本机拍的 JPG：APP7「RICOH\\0」段里内嵌的 720x480 baseline JPEG 预览原样抠出来；
  · 或者文件本身就是 720x480 baseline JPEG（整个读进来、FFD9 结尾）：整个用；
  · 其他：不认识（关机用原厂图）。
用法：
  .venv/bin/python -I tools/make_goodbye12.py <JPG> [输出.png]   打印能不能用、抠出来多大，可选把关机图存成 PNG 看
  .venv/bin/python -I tools/make_goodbye12.py --selftest         C 版（src/gb12.c，本机编译）和这里逐字节比
"""
import io
import struct
import sys
from pathlib import Path

HEAD = 0x40000
W, H = 720, 480
SOF_OTHER = {m for m in range(0xC1, 0xD0) if m not in (0xC4, 0xC8, 0xCC)}


def is_gb_jpeg(a):
    if len(a) < 4 or a[:2] != b'\xff\xd8':
        return False
    i = 2
    while i + 4 <= len(a):
        if a[i] != 0xFF:
            return False
        m = a[i + 1]
        if m == 0xFF:
            i += 1
            continue
        n = struct.unpack_from('>H', a, i + 2)[0]
        if n < 2 or i + 2 + n > len(a):
            return False
        if m == 0xC0:
            return n >= 17 and a[i + 4] == 8 and struct.unpack_from('>HH', a, i + 5) == (H, W) and a[i + 9] == 3
        if m in SOF_OTHER or m == 0xDA:
            return False
        i += 2 + n
    return False


def extract(head, total):
    """head = 文件开头（≤ HEAD 字节），total = 文件总长 → 关机图字节 / None"""
    if len(head) < 4 or len(head) > total or head[:2] != b'\xff\xd8':
        return None
    i = 2
    while i + 4 <= len(head):
        if head[i] != 0xFF:
            return None
        m = head[i + 1]
        if m == 0xFF:
            i += 1
            continue
        n = struct.unpack_from('>H', head, i + 2)[0]
        if n < 2 or i + 2 + n > len(head):
            return None
        b = head[i + 4:i + 2 + n]
        if m == 0xE7 and len(b) > 6 and b[:6] == b'RICOH\0':
            s = b.find(b'\xff\xd8\xff', 6)
            if s < 0 or s + 3 > len(b):
                return None
            e = b.rfind(b'\xff\xd9', s + 2)
            if e < 0:
                return None
            jp = b[s:e + 2]
            return jp if is_gb_jpeg(jp) else None
        if m == 0xDA or 0xC0 <= m <= 0xCF and m not in (0xC4, 0xC8, 0xCC):
            if len(head) == total and head[-2:] == b'\xff\xd9' and is_gb_jpeg(head):
                return bytes(head)
            return None
        i += 2 + n
    return None


def from_file(path):
    d = Path(path).read_bytes()
    return extract(d[:HEAD], len(d))


def selftest():
    import ctypes
    import subprocess
    import tempfile
    lab = Path(__file__).resolve().parent.parent
    with tempfile.TemporaryDirectory() as td:
        lib = Path(td) / 'gb12.dylib'
        subprocess.run(['xcrun', 'clang', '-O1', '-shared', '-o', str(lib), str(lab / 'src/gb12.c')], check=True)
        c = ctypes.CDLL(str(lib))
        c.gb_extract.restype = ctypes.c_uint32
        c.gb_extract.argtypes = [ctypes.c_char_p, ctypes.c_uint32, ctypes.c_uint32]

        def run_c(head, total):
            buf = ctypes.create_string_buffer(bytes(head), len(head))
            n = c.gb_extract(buf, len(head), total)
            return buf.raw[:n] if n else None
        cases = []
        samples = sorted((lab / 'work/v12/样张_只读_勿外传').glob('*.JPG'))
        for p in samples:
            d = p.read_bytes()
            cases.append((p.name, d[:HEAD], len(d)))
            cases.append((p.name + ' 只读 0x9000', d[:0x9000], len(d)))         # 预览段没读全
        from PIL import Image
        im = Image.new('RGB', (W, H), (30, 60, 90))
        for name, kw in (('720x480 baseline', {}), ('720x480 渐进', {'progressive': True})):
            bio = io.BytesIO()
            im.save(bio, 'JPEG', quality=90, **kw)
            d = bio.getvalue()
            cases += [(name, d, len(d)), (name + ' 没读全', d[:len(d) // 2], len(d))]
        bio = io.BytesIO()
        Image.new('RGB', (640, 480)).save(bio, 'JPEG')
        cases.append(('640x480', bio.getvalue(), len(bio.getvalue())))
        cases.append(('不是 JPEG', b'NONE' * 300, 1200))
        stock = lab / 'work/v12/关机图/原厂_GoodBye.jpg'
        if stock.exists():
            d = stock.read_bytes()
            cases.append(('原厂 GoodBye.jpg', d, len(d)))
        ok = True
        for name, head, total in cases:
            py, cc = extract(head, total), run_c(head, total)
            same = py == cc
            ok &= same
            print(f'{name}: Python {len(py) if py else 0} 字节，C {len(cc) if cc else 0} 字节，一致 {same}')
        want = {'720x480 baseline': True, '720x480 渐进': False, '640x480': False, '不是 JPEG': False}
        for name, head, total in cases:
            if name in want:
                ok &= (extract(head, total) is not None) == want[name]
        for p in samples:
            ok &= from_file(p) is not None
        print('自检全部通过' if ok else '自检有失败')
        return ok


def main():
    if sys.argv[1:] == ['--selftest']:
        return selftest()
    jp = from_file(sys.argv[1])
    if jp is None:
        print('不能用：既没有本机内嵌的 720x480 预览，本身也不是 720x480 baseline JPEG（关机会用原厂图）')
        return False
    print(f'能用：关机图 {len(jp)} 字节')
    if len(sys.argv) > 2:
        from PIL import Image
        Image.open(io.BytesIO(jp)).save(sys.argv[2])
        print('存到', sys.argv[2])
    return True


if __name__ == '__main__':
    sys.exit(0 if main() else 1)

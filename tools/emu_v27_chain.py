"""整条链：原厂 makernote 读取器（0x535F1300）读真机 PXMN 字节 → IFD → 原厂 H264 提取器 Extract（0x536183F8，内部走原厂遍历 0x535C1B64）→ 内容 +0x180 表格子 0x85。"""
import sys, struct
sys.path.insert(0, sys.argv[1] + '/tools')
import importlib
EV = importlib.import_module(sys.argv[2])           # emu_v26 / emu_v27
from emu import Emu
from pathlib import Path
e = Emu(verbose=False)
EV.load_v8(e)
pool, pvt, fake_alloc = e.alloc(0x40), e.alloc(0x40), e.alloc(0x10)
e.w32(pool, pvt); e.w32(pvt + 8, fake_alloc)
e.uc.mem_write(fake_alloc, struct.pack('<I', 0xE12FFF1E))
e.stub(0x536ABF18, lambda em: pool)
e.stub(fake_alloc, lambda em: em.alloc(em.r(1)))
LOG = []
class IO:
    def __init__(s, data): s.d, s.pos, s.end = data, 0, 0
io = IO(b'')
# 假流对象：虚表各格指向一小段 bx lr，用桩实现
vt = e.alloc(0x40); obj = e.alloc(0x40); e.w32(obj, vt)
codes = e.alloc(0x40 * 4)
def slot(k, fn):
    a = codes + 8 * k
    e.uc.mem_write(a, struct.pack('<I', 0xE12FFF1E)); e.w32(vt + 4 * k, a); e.stub(a, fn)
def rd(em):
    dst, n, pos = em.r(1), em.r(2), em.r(3)
    LOG.append(('read', n, pos)); em.uc.mem_write(dst, io.d[pos:pos + n].ljust(n, b'\0')); io.pos = pos + n; return n
def seek(em): LOG.append(('seek', em.r(1))); io.pos = em.r(1); return 0
def tell(em): LOG.append(('tell', io.pos)); return io.pos
def setend(em): LOG.append(('setend', em.r(1))); io.end = em.r(1); return 0
def getend(em): LOG.append(('getend',)); return io.end
for k in range(16): slot(k, (lambda k: (lambda em: (LOG.append(('slot', k)), 0)[1]))(k))
def rdn(sz):
    def f(em):
        dst, cnt, pos = em.r(1), em.r(2), em.r(3)
        LOG.append(('rd%d' % sz, pos, cnt)); em.uc.mem_write(dst, io.d[pos:pos + sz * cnt].ljust(sz * cnt, bytes(1))); io.pos = pos + sz * cnt; return 0
    return f
slot(3, rdn(2)); slot(4, rdn(4))
slot(2, rd); slot(5, seek); slot(6, tell); slot(7, setend); slot(8, getend)
reader = e.alloc(0x40); e.call(0x535F0E94, reader)
e.w32(reader + 0xC, e.call(0x535D0D6C))           # 建项工厂（同 BuildPackage）
EXT, CON, PCB = e.alloc(0x40), e.alloc(0x800), e.alloc(0x1000)
want = {9917: 1, 9918: 2, 9919: 3, 9920: 0, 9921: 5, 9922: 6, 9923: 7}
RD = Path(sys.argv[1]) / 'work/v25/真机录像注释_勿外传'
ok = True
for no, asp in want.items():
    raw = (RD / f'R000{no}_PXMN.bin').read_bytes(); LOG.clear()
    # 0x5 / 0x230 两项（时间信息）原厂处理要相机里别的对象，仿真里拿掉这两项（其余字节、偏移不变）
    n = struct.unpack_from('<H', raw, 8)[0]
    ents = [raw[10 + 12 * k:22 + 12 * k] for k in range(n)]
    keep = [x for x in ents if struct.unpack_from('<H', x)[0] not in (0x5, 0x230)]
    io.d = raw[:8] + struct.pack('<H', len(keep)) + b''.join(keep) + bytes(12 * (n - len(keep))) + raw[10 + 12 * n:]
    ifd = e.call(e.u32(e.u32(reader) + 8), reader, 0, obj)
    for a, n in ((EXT, 0x40), (CON, 0x800), (PCB, 0x1000)): e.uc.mem_write(a, bytes(n))
    e.call(0x53617B78, EXT); e.w32(CON + 0x47C, PCB)
    e.w32(CON + 0x180 + 4 * 0x85, 0xDEADBEEF)
    try:
        r = e.call(e.u32(e.u32(EXT) + 8), EXT, ifd, CON)
    except RuntimeError as x:
        r = '崩 ' + str(x)[-60:]
    cell = e.u32(CON + 0x180 + 4 * 0x85)
    good = cell == ((0x41575600 | asp) if asp else 0)
    ok &= good
    print(f'R000{no} IFD {ifd:#x} Extract 返回 {r} 格子 {cell:#x} 应为 {(0x41575600 | asp) if asp else 0:#x} {"对" if good else "不对"}  流调用 {LOG[:4]}…')
print('整条链', '全对' if ok else '有不对')

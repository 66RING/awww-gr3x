"""仿真测试：用原厂 Resource 读文件代码从 SD 卡（C: 盘）读 AWWW 页面。

原厂接口（src/Resource.cpp，开机检查 C:\\%08ld.%03ld 工厂入口文件时就是这样用的）：
  res = [0x53627BDC() + 4]
  0x5362D714(res, 路径, 缓冲区, 大小)   直接读进调用者给的缓冲区，返回 1 成功 / 0 失败
  0x5362DAA0(res, 路径, 大小)           TryLoadBytes：自己分配内存再读（>512KB 用 res+0x30 的大内存池），
                                        返回缓冲区指针；用完 0x5362D478(res, 缓冲区) 释放
它们下面调用文件系统对象 fs = [res+0x38] 的虚函数：
  +0x1C Open(fs, 路径, 模式=1, &句柄, [sp]=&错误码) -> 1/0
  +0x24 Read(fs, 句柄, 缓冲区, 大小, [sp]=&错误码) -> 1/0
  +0x20 Close(fs, 句柄, &错误码)
仿真里只把这一层换成"电脑上的一个文件夹当 SD 卡"，上面全部跑原厂代码。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image
from unicorn import UC_PROT_ALL

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu, LAB

READ_INTO = 0x5362D714
TRY_LOAD = 0x5362DAA0
FREE_BYTES = 0x5362D478
STUBS = 0x7FFE0000
CARD = LAB / 'work/emu/sdcard'
W, H = 720, 480


class FakeCard:
    """SD 卡（C:）→ 电脑上的 CARD 文件夹。"""

    def __init__(self, e):
        self.e = e
        self.handles = {}
        self.log = []
        self.next = 1
        self.allocs = []
        e.uc.mem_map(STUBS, 0x1000, UC_PROT_ALL)
        slot = iter(range(STUBS, STUBS + 0x1000, 4))

        def method(fn):
            a = next(slot)
            e.stub(a, fn)
            return a

        unknown = {}

        def make_unknown(k):
            def f(em):
                raise RuntimeError(f'文件系统虚函数 +{k:#x} 还没仿真')
            return f
        # 文件系统对象和虚表
        vt = e.alloc(0x80)
        for k in range(0, 0x80, 4):
            e.w32(vt + k, method(make_unknown(k)))
        e.w32(vt + 0x1C, method(self.open))
        e.w32(vt + 0x20, method(self.close))
        e.w32(vt + 0x24, method(self.read))
        e.w32(vt + 0x50, method(self.stat))      # Resource Exists 用
        e.w32(vt + 0x28, method(self.write))     # V10：Resource Write（拷进相机）用
        e.w32(vt + 0x3C, method(self.mkdir))
        e.w32(vt + 0x74, method(self.opendir))   # V12 定稿：列目录（reports/v11-plan.md 22.11.2，冷启动实测的行为）
        e.w32(vt + 0x78, method(self.readdir))
        e.w32(vt + 0x7C, method(self.closedir))
        self.fs = e.alloc(0x20)
        e.w32(self.fs, vt)
        # 两个内存池（res+0x30 大块，+0x34 小块）：虚表 +8 分配(this, 大小, 对齐)，+0xC 释放(this, 指针)
        pvt = e.alloc(0x20)
        e.w32(pvt + 8, method(self.pool_alloc))
        e.w32(pvt + 0xC, method(self.pool_free))
        e.w32(pvt + 0x18, method(self.pool_owns))     # FreeBytes 先问"这块是不是你分的"
        self.owner = {}
        self.big, self.small = e.alloc(8), e.alloc(8)
        e.w32(self.big, pvt)
        e.w32(self.small, pvt)
        # 资源对象：只填用得到的字段
        self.res = e.alloc(0x100)
        # TryLoadBytes 先拿 res+0x40 处的锁：0x536AE71C(锁, 超时) 返回非 0 = 拿到，0x536AE870 释放
        e.w32(self.res + 0x40, e.alloc(0x20))
        self.locks = []
        e.stub(0x536AE71C, lambda em: self.locks.append('加锁') or 1)
        e.stub(0x536AE870, lambda em: self.locks.append('解锁') or 0)
        e.w32(self.res + 0x30, self.big)
        e.w32(self.res + 0x34, self.small)
        e.w32(self.res + 0x38, self.fs)

    internal = None         # V10：设成一个文件夹 = 机内存储 I:（不设时只仿真 C:，和以前一样）
    card_present = True     # V10：False = 卡拔了（C: 上什么都没有）
    fail_write_at = None    # V10：第几次写文件时失败（模拟机内存储满）
    pull_card_at = None     # V10：第几次打开 C: 上的文件读时卡没了

    @staticmethod
    def short_name(name, taken=()):
        """FAT 8.3 短名（原厂列目录只给这个）：本来就是 8.3 → 大写；否则 前 6 个字符 + ~n + 扩展名前 3 个（空格、点去掉）"""
        stem, dot, ext = name.rpartition('.') if '.' in name[1:] else (name, '', '')
        ok = lambda s, n: 0 < len(s) <= n and all(c.isalnum() or c in '_-~!#$%&()' for c in s)
        if ok(stem, 8) and (not dot or ok(ext, 3)) and name == name.upper():
            return name
        if ok(stem, 8) and (not dot or ok(ext, 3)) and name.upper() not in taken:
            return name.upper()
        clean = ''.join(c for c in stem.upper() if c.isalnum() or c in '_-')
        ext3 = ''.join(c for c in ext.upper() if c.isalnum())[:3]
        for n in range(1, 10):
            s = f'{clean[:6]}~{n}' + (f'.{ext3}' if ext3 else '')
            if s not in taken:
                return s
        raise ValueError(name)

    def listing(self, folder):
        """[(短名, 电脑上的路径)]，按目录里的顺序（按名字排）"""
        out, taken = [], set()
        for q in sorted(folder.iterdir(), key=lambda q: q.name):
            if q.name.startswith('._') or q.name == '.DS_Store':
                continue
            s = self.short_name(q.name, taken)
            taken.add(s)
            out.append((s, q))
        return out

    def resolve(self, root, parts):
        cur = root
        for part in [x for x in parts if x]:
            nxt = cur / part
            if not nxt.exists() and cur.is_dir():
                for s, q in self.listing(cur):
                    if s.upper() == part.upper() or q.name.upper() == part.upper():
                        nxt = q
                        break
            cur = nxt
        return cur

    def path(self, addr):
        p = self.e.cstr(addr)
        drive = p[:3].upper()
        if drive == 'I:\\' and self.internal is not None:
            return p, self.resolve(Path(self.internal), p[3:].split('\\'))
        assert drive == 'C:\\', f'只仿真 SD 卡（C:）{"和机内（I:）" if self.internal else ""}，收到 {p}'
        if not self.card_present:
            return p, Path('/nonexistent-card').joinpath(*p[3:].split('\\'))
        return p, self.resolve(CARD, p[3:].split('\\'))

    def open(self, e):
        p, host = self.path(e.r(1))
        mode, out = e.r(2), e.r(3)
        sp = e.uc.reg_read(__import__('unicorn').arm_const.UC_ARM_REG_SP)
        err = e.u32(sp)
        self.log.append(('打开', p, mode))
        if mode in (0, 4) and self.internal is not None:            # 写：0 = 新建，4 = 已存在（原厂实测：截断重写）
            if not host.parent.is_dir():
                if err:
                    e.w32(err, 3)
                return 0
            h = self.next
            self.next += 1
            self.handles[h] = [bytearray(), 'w', host]
            e.w32(out, h)
            return 1
        if mode == 1 and p[:2].upper() == 'C:':
            self.reads = getattr(self, 'reads', 0) + 1
            if self.pull_card_at is not None and self.reads >= self.pull_card_at:
                self.card_present = False
                host = Path('/nonexistent-card')
        if mode != 1 or not host.is_file():
            if err:
                e.w32(err, 2)
            return 0
        h = self.next
        self.next += 1
        self.handles[h] = [host.read_bytes(), 0]
        e.w32(out, h)
        return 1

    def stat(self, e):
        # (fs, 路径, 结果缓冲, 错误码指针)：原厂 0x5362E5B8 调用时 r3 = 栈上局部变量的地址（str r5,[r3,#-0x44]! 之后）。
        # 以前这里误取 [sp] 当错误码指针——那是没初始化的栈槽，里面碰巧是上一层留下的页面指针时会把页面头改成 2（收藏功能的仿真里撞到）。
        p, host = self.path(e.r(1))
        err = e.r(3)
        self.log.append(('查询', p))
        if host.is_file():
            if e.r(2):
                e.w32(e.r(2) + 0x18, host.stat().st_size)    # 原厂 GetFileSize 0x5362E160 读结果缓冲 +0x18
            return 1
        if err:
            e.w32(err, 2)
        return 0

    def read(self, e):
        h, buf, size = e.r(1), e.r(2), e.r(3)
        data, pos = self.handles[h]
        chunk = data[pos:pos + size]
        self.log.append(('读', h, size, len(chunk)))
        e.uc.mem_write(buf, chunk)
        self.handles[h][1] = pos + len(chunk)
        return 1 if len(chunk) == size else 0

    def close(self, e):
        self.log.append(('关闭', e.r(1)))
        h = self.handles.pop(e.r(1), None)
        if h and len(h) == 3 and h[1] == 'w':
            h[2].write_bytes(bytes(h[0]))
        return 1

    def write(self, e):
        h, buf, size = e.r(1), e.r(2), e.r(3)
        self.writes = getattr(self, 'writes', 0) + 1
        self.log.append(('写', h, size))
        if self.fail_write_at is not None and self.writes >= self.fail_write_at:
            return 0
        self.handles[h][0] += bytes(e.uc.mem_read(buf, size))
        return 1

    def mkdir(self, e):
        p, host = self.path(e.r(1))
        self.log.append(('建目录', p))
        if p[:2].upper() != 'I:':
            return 0
        host.mkdir(parents=True, exist_ok=True)              # 原厂实测：已存在也算成功
        return 1

    def opendir(self, e):
        # (fs, 路径, &句柄, &错误)：成功 1；不存在 0、错误 2（长名路径、通配符都打不开：真机只认短名）
        p, host = self.path(e.r(1))
        self.log.append(('列目录', p))
        last = p.rstrip('\\').split('\\')[-1]
        if not host.is_dir() or '*' in p or (len(p.rstrip('\\')) > 3 and self.short_name(last) != last.upper()):
            if e.r(3):
                e.w32(e.r(3), 2)
            return 0
        h = self.next
        self.next += 1
        self.handles[h] = [[('.', None), ('..', None)] + self.listing(host), 'd']
        e.w32(e.r(2), h)
        return 1

    def readdir(self, e):
        h, ent, err = e.r(1), e.r(2), e.r(3)
        lst = self.handles[h][0]
        if not lst:
            if err:
                e.w32(err, 0x1B)
            return 0
        s, q = lst.pop(0)
        raw = bytearray(0x30)
        raw[0:len(s)] = s.encode('ascii')
        raw[0x0D] = 0x10 if q is None or q.is_dir() else 0x20
        if q is not None and q.is_file():
            struct.pack_into('<I', raw, 0x10, q.stat().st_size)
        e.uc.mem_write(ent, bytes(raw))
        return 1

    def closedir(self, e):
        self.log.append(('关目录', e.r(1)))
        self.handles.pop(e.r(1), None)
        return 1

    max_live = None         # V9 仿真：同时在用的块数到这个数就分配失败（模拟内存池放不下第二页）

    def pool_alloc(self, e):
        size = e.r(1)
        if self.max_live is not None:
            n = sum(1 for x in self.allocs if x[0] == '分配') - sum(1 for x in self.allocs if x[0] == '释放')
            if n >= self.max_live:
                self.allocs.append(('失败', 'big' if e.r(0) == self.big else 'small', size))
                return 0
        spare = getattr(self, 'spare', {}).get(size)      # V10：放掉的同样大小的块重用（页面 479 KB，仿真堆不够一直往后分）
        a = spare.pop() if spare else e.alloc(size, 64)
        self.owner[a] = e.r(0)
        self.sizes = getattr(self, 'sizes', {})
        self.sizes[a] = size
        self.allocs.append(('分配', 'big' if e.r(0) == self.big else 'small', size))
        return a

    def pool_owns(self, e):
        return 1 if self.owner.get(e.r(1)) == e.r(0) else 0

    def pool_free(self, e):
        self.allocs.append(('释放', 'big' if e.r(0) == self.big else 'small', e.r(1)))
        if self.owner.pop(e.r(1), None) is not None and e.r(1) in getattr(self, 'sizes', {}):
            self.spare = getattr(self, 'spare', {})
            self.spare.setdefault(self.sizes.pop(e.r(1)), []).append(e.r(1))
        return 0


def make_card():
    """把几页 AWWW 页面写成 SD 卡上的原始像素文件 C:\\AWWW\\xxxx.RGB（720x480x4，R,G,B,A）。"""
    folder = CARD / 'AWWW'
    folder.mkdir(parents=True, exist_ok=True)
    for name in ('R08A', 'S05D'):
        rgb = np.asarray(Image.open(LAB / f'work/pages720/tuned/{name}.png').convert('RGB'))
        rgba = np.dstack([rgb, np.full((H, W), 255, np.uint8)])
        (folder / f'{name}.RGB').write_bytes(rgba.tobytes())


def main():
    make_card()
    e = Emu(verbose=False)
    card = FakeCard(e)
    path = e.alloc(64)
    ok = True

    # 1. 读进自己的缓冲区
    want = (CARD / 'AWWW/R08A.RGB').read_bytes()
    buf = e.alloc(len(want))
    e.uc.mem_write(path, b'C:\\AWWW\\R08A.RGB\0')
    r = e.call(READ_INTO, card.res, path, buf, len(want))
    same = bytes(e.uc.mem_read(buf, len(want))) == want
    print(f'1. 读进自己的缓冲区：返回 {r}，内容一致={same}，调用={card.log}，断言={e.asserts}')
    ok &= r == 1 and same and not e.asserts

    # 2. 文件不存在：返回 0，不崩
    card.log.clear(); e.asserts.clear()
    e.uc.mem_write(path, b'C:\\AWWW\\NONE.RGB\0')
    r = e.call(READ_INTO, card.res, path, buf, 16)
    print(f'2. 文件不存在：返回 {r}，调用={card.log}')
    ok &= r == 0

    # 3. TryLoadBytes：原厂自己分配（1.38MB > 512KB，应走大内存池）再读，最后释放
    card.log.clear(); e.asserts.clear()
    e.uc.mem_write(path, b'C:\\AWWW\\S05D.RGB\0')
    want = (CARD / 'AWWW/S05D.RGB').read_bytes()
    p = e.call(TRY_LOAD, card.res, path, len(want))
    same = p != 0 and bytes(e.uc.mem_read(p, len(want))) == want
    print(f'3. TryLoadBytes：缓冲区 {p:#x}，内容一致={same}，内存池={card.allocs}，锁={card.locks}，断言={e.asserts}')
    ok &= same and card.allocs == [('分配', 'big', len(want))] and card.locks == ['加锁', '解锁']
    try:
        e.call(FREE_BYTES, card.res, p)
        print(f'   释放：内存池={card.allocs[-1]}')
        ok &= card.allocs[-1] == ('释放', 'big', p)
    except RuntimeError as ex:
        print('   释放没跑通：', ex)
        ok = False
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)

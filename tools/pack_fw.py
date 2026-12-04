"""把改动打成 GR IIIx 固件包（离线；产物在 work/build/<名字>/，只放电脑上）。

做法照 GRLife（同一台机器上刷过、能开机）的包：
  · 解码后的映像 = 原厂映像，RTOS 段里改几处指令（原地，不挪位置），RTOS 段末尾追加我们的代码（段长度跟着改）；
    映像最后 4 个字（修正字）重算，使解码后 sum32 = 0；其余 13 段一个字节不动；
  · 压缩流：原厂 2430 帧逐帧判断能不能原样复用——这一帧解出来的字节和它回溯引用到的字节都没变、
    也没跨过插入点，就原样照搬（帧之间共用历史，回溯是相对距离，插入点之后整体后移也没关系）；
    不能复用的连续几帧合起来按新内容重写成字面帧（每帧最多 0x6000 字节，和原厂字面帧一样大）；
  · 文件头 0x80 字节原样（GRLife 也是原样），尾部 24 字节：压缩长度、解码长度、整包修正字重算。
最后用 tools/gr3x_fw.py 的 inspect 把产物完整解一遍：8 项检查全过，而且解出来的映像和预期逐字节相同，才算打好。

用法（Python 里）：pack(名字, patches={地址: 字节}, append=(装载地址, 字节))
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gr3x_fw
from gr3x_fw import HDR, FOOTER, parse, sections, sum32

LAB = Path(__file__).resolve().parents[1]
STOCK = LAB / 'firmware/original/v1.60/fwdc243b.bin'
RTOS_LOAD = 0x53000000
LIT_MAX = 0x6000
MAX_APPEND = 0x55000000 - 0x540B55C0       # 整段空地（2026-11-26 核实：只读映射、运行时没人用）；实际受 MAX_PKG 限制
# 原厂升级程序把包读到 0x5DF9EB40 起，0x60000000 往后被别的模块改写（2026-11-26 升级开机仿真）→ 包不能超过这个长度；留 256 KB 余量
MAX_PKG = 0x60000000 - 0x5DF9EB40 - 0x40000


def stock_frames(data):
    """原厂压缩流逐帧：raw（含 2 字节帧头）、解码范围 [d0, d1)、回溯引用到的最小位置 lo"""
    h, ft = parse(data)
    pay = data[HDR:HDR + ft['encoded_size']]
    out = bytearray()
    pos = 0
    fr = []
    while True:
        pre = int.from_bytes(pay[pos:pos + 2], 'big')
        if pre == 0:
            break
        size = pre & 0x7FFF
        body = pay[pos + 2:pos + 2 + size]
        d0 = len(out)
        lo = d0
        if pre & 0x8000:
            out += body
        else:
            p = 0
            done = False
            while p < size and not done:
                flags = int.from_bytes(body[p:p + 2], 'big')
                p += 2
                for bit in range(15, -1, -1):
                    if p >= size and not (flags >> bit) & 1:
                        break
                    if not (flags >> bit) & 1:
                        out.append(body[p])
                        p += 1
                        continue
                    b0, b1 = body[p], body[p + 1]
                    p += 2
                    off = ((b0 & 0xF8) << 5) | b1
                    ln = b0 & 7
                    if ln == 7:
                        ln += body[p]
                        p += 1
                    if off == 0:
                        done = True
                        break
                    if ln == 262:
                        x = 255
                        while x == 255:
                            x = body[p]
                            p += 1
                            ln += x
                    ln += 3
                    src = len(out) - off
                    lo = min(lo, src)
                    for _ in range(ln):
                        out.append(out[-off])
        fr.append((pay[pos:pos + 2 + size], d0, len(out), lo))
        pos += 2 + size
    return fr, bytes(out), ft


def build_image(dec, patches, append, sec_patches=None):
    """新映像 + 原映像里改过的字节范围 D + 插入点 P + 插入长度 K。
    sec_patches = {(段名, 段内偏移): 字节}：别的段原地改字节（长度不变），例如把取景图标写进 ICONBIN。"""
    rows = {r['name']: r for r in sections(dec)}
    rt = rows['RTOS']
    body0 = rt['start'] + 16
    P = rt['end']
    old_len = rt['length']
    img = bytearray(dec)
    D = []
    for addr, b in patches.items():
        o = body0 + addr - RTOS_LOAD
        assert body0 <= o and o + len(b) <= P, f'{addr:#x} 不在 RTOS 段里'
        img[o:o + len(b)] = b
        D.append((o, o + len(b)))
    K = 0
    if append:
        load, blob = append
        start = RTOS_LOAD + old_len
        assert load >= start and load % 0x40 == 0, f'{load:#x}'
        add = bytes(load - start) + blob
        add += bytes(-len(add) % 0x40)
        assert len(add) <= MAX_APPEND, f'追加 {len(add)} 字节，超过 GRLife 验证过的 {MAX_APPEND}'
        img[P:P] = add
        K = len(add)
        struct.pack_into('<I', img, rt['start'] + 12, old_len + K)
        D.append((rt['start'] + 12, rt['start'] + 16))
    for (sec, off), b in (sec_patches or {}).items():   # D 记原映像坐标；RTOS 之后的段在新映像里整体后移 K
        assert sec != 'RTOS', 'RTOS 用 patches'
        r = rows[sec]
        o = r['start'] + 16 + off
        assert r['start'] + 16 <= o and o + len(b) <= r['end'], f'{sec}+{off:#x} 超出段'
        n = o + (K if o >= P else 0)
        img[n:n + len(b)] = b
        D.append((o, o + len(b)))
    struct.pack_into('<I', img, len(img) - 4, 0)
    struct.pack_into('<I', img, len(img) - 4, (-sum32(img)) & 0xFFFFFFFF)
    D.append((len(dec) - 4, len(dec)))
    return bytes(img), D, P, K


def encode(frames, img, D, P, K):
    def hit(a, b):
        return any(a < y and x < b for x, y in D)
    out = bytearray()
    pending = None                      # 待重写的新映像范围 [s, e)
    reused = rewritten = 0

    def flush():
        nonlocal pending, rewritten
        if pending:
            s, e = pending
            for q in range(s, e, LIT_MAX):
                chunk = img[q:min(q + LIT_MAX, e)]
                out.extend(struct.pack('>H', 0x8000 | len(chunk)) + chunk)
                rewritten += 1
            pending = None
    for raw, d0, d1, lo in frames:
        ns = d0 if d0 <= P else d0 + K
        ne = d1 if d1 <= P else d1 + K
        if d0 == P:
            ns = P                      # 插入的内容并进插入点之后的第一帧
        ok = (not hit(min(lo, d0), d1) and (d1 <= P or min(lo, d0) >= P)
              and (ne - ns) == (d1 - d0))
        if ok:
            flush()
            out.extend(raw)
            reused += 1
        else:
            pending = (pending[0], ne) if pending else (ns, ne)
    flush()
    out.extend(b'\0\0')
    return bytes(out), reused, rewritten


def pack(name, patches, append=None, note='', sec_patches=None):
    data = STOCK.read_bytes()
    frames, dec, ft = stock_frames(data)
    img, D, P, K = build_image(dec, patches, append, sec_patches)
    enc, reused, rewritten = encode(frames, img, D, P, K)
    res = bytearray(data[:HDR]) + enc
    res += bytes(-len(res) % 4)
    res += struct.pack('<6I', ft['project'], ft['marker'], ft['fw_type'], len(enc), len(img), 0)
    struct.pack_into('<I', res, len(res) - 4, (-sum32(res[:-4])) & 0xFFFFFFFF)
    assert len(res) <= MAX_PKG or name.endswith('仅仿真_勿刷'), f'包 {len(res)} 字节，超过升级程序能收的 {MAX_PKG}'
    out_dir = LAB / 'work/build' / name
    out_dir.mkdir(parents=True, exist_ok=True)
    path = out_dir / 'fwdc243b.bin'
    path.write_bytes(res)
    info, _, dec2 = gr3x_fw.inspect(str(path))
    same = dec2 == img
    rows_new = {r['name']: r for r in sections(img)}
    rows_old = {r['name']: r for r in sections(dec)}
    untouched = [n for n in rows_old if n != 'RTOS' and n != 'RES' and rows_old[n]['body'] == rows_new[n]['body']]
    rt_old, rt_new = rows_old['RTOS']['body'], rows_new['RTOS']['body']
    diff = [i for i in range(len(rt_old)) if rt_old[i] != rt_new[i]] if len(rt_old) < 0 else None
    manifest = dict(
        name=name, note=note, file=str(path.relative_to(LAB)), bytes=len(res),
        sha256=hashlib.sha256(res).hexdigest(), checks=info['checks'], decoded_matches_plan=same,
        frames=dict(stock=len(frames), reused=reused, rewritten_literal=rewritten),
        rtos=dict(old_len=hex(len(rt_old)), new_len=hex(len(rt_new)), appended=K,
                  appended_at=hex(RTOS_LOAD + len(rt_old)),
                  patches={hex(a): b.hex() for a, b in patches.items()},
                  stock_bytes_before_patch={hex(a): rt_old[a - RTOS_LOAD:a - RTOS_LOAD + len(b)].hex()
                                            for a, b in patches.items()}),
        sections_byte_identical_to_stock=untouched,
        rtos_prefix_identical_except_patches=all(
            rt_new[i] == rt_old[i] for i in range(len(rt_old))
            if not any(a - RTOS_LOAD <= i < a - RTOS_LOAD + len(b) for a, b in patches.items())),
        header_identical_to_stock=bytes(res[:HDR]) == data[:HDR],
    )
    (out_dir / 'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=1))
    return manifest, img

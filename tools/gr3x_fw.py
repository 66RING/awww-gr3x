#!/usr/bin/env python3
"""GR IIIx 固件容器离线分析工具（只读输入，独立实现）。

用法：
  python3 -I gr3x_fw.py inspect <fwdc243b.bin> [--json out.json] [--dump-dir DIR]
  python3 -I gr3x_fw.py roundtrip <fwdc243b.bin> <out.bin>

roundtrip 只在电脑上生成"全字面帧"重打包文件并重新校验，用来证明
"能否重打包、校验能否修正"。生成的文件严禁拷到 SD 卡或刷进相机。

格式依据：yeahnope/gr_unpack 的帧格式说明 + gr3-film-mods FINDINGS §8
（更新器检查项）+ 本地字节观察。代码为本项目独立编写。
"""
import argparse, hashlib, json, os, struct, sys
from array import array

HDR = 0x80
FOOTER = 24


def sum32(b):
    if len(b) % 4:
        raise ValueError("长度不是 4 的倍数")
    a = array("I"); a.frombytes(bytes(b))
    if sys.byteorder != "little":
        a.byteswap()
    return sum(a) & 0xFFFFFFFF


def decode(payload, limit):
    out = bytearray(); frames = 0; lit = 0; pos = 0
    while True:
        pre = int.from_bytes(payload[pos:pos+2], "big"); pos += 2
        if pre == 0:
            return bytes(out), frames, lit, pos
        size = pre & 0x7FFF; end = pos + size; frames += 1
        if pre & 0x8000:
            out += payload[pos:end]; lit += 1; pos = end; continue
        p = pos
        done = False
        while p < end and not done:
            flags = int.from_bytes(payload[p:p+2], "big"); p += 2
            for bit in range(15, -1, -1):
                if p >= end and not (flags >> bit) & 1:
                    break
                if not (flags >> bit) & 1:
                    out.append(payload[p]); p += 1; continue
                b0, b1 = payload[p], payload[p+1]; p += 2
                off = ((b0 & 0xF8) << 5) | b1
                ln = b0 & 7
                if ln == 7:
                    ln += payload[p]; p += 1
                if off == 0:
                    done = True; break
                if ln == 262:
                    e = 255
                    while e == 255:
                        e = payload[p]; p += 1; ln += e
                ln += 3
                if off > len(out):
                    raise ValueError("回溯越界 @%#x" % p)
                for _ in range(ln):
                    out.append(out[-off])
        if p != end:
            raise ValueError("帧边界不一致 @%#x" % (HDR + pos))
        pos = end
        if len(out) > limit:
            raise ValueError("解码长度超出声明")


def sections(dec):
    rows = []; pos = 0
    while pos + 16 <= len(dec) - 4:
        name = dec[pos:pos+8].split(b"\0", 1)[0].decode("ascii", "replace")
        flags, length = struct.unpack_from("<II", dec, pos + 8)
        if name == "RES":
            rows.append(dict(name=name, start=pos, end=len(dec) - 4, flags=flags, count=length,
                             body=dec[pos+16:len(dec)-4]))
            return rows
        end = pos + 16 + length
        rows.append(dict(name=name, start=pos, end=end, flags=flags, length=length,
                         body=dec[pos+16:end]))
        pos = end
    raise ValueError("找不到 RES 段")


def parse(data):
    h = {}
    h["magic"] = data[0:8].rstrip(b"\0").decode()
    h["model"] = data[8:16].rstrip(b"\0").decode()
    h["vendor"] = data[16:48].rstrip(b"\0").decode()
    h["project"], h["word34"], h["version_raw"] = struct.unpack_from("<III", data, 0x30)
    h["record_count_0x3c"] = struct.unpack_from("<I", data, 0x3C)[0]
    h["version_raw_0x50"], h["word54"] = struct.unpack_from("<II", data, 0x50)
    h["build_time"] = data[0x58:0x78].split(b"\0", 1)[0].decode()
    h["proj_pair_0x78"], h["marker_0x7c"] = struct.unpack_from("<II", data, 0x78)
    f = struct.unpack_from("<6I", data, len(data) - FOOTER)
    ft = dict(project=f[0], marker=f[1], fw_type=f[2], encoded_size=f[3], decoded_size=f[4], fixer=f[5])
    return h, ft


def inspect(path, dump_dir=None):
    data = open(path, "rb").read()
    h, ft = parse(data)
    checks = {}
    checks["文件长度 4 字节对齐"] = len(data) % 4 == 0
    checks["整包 sum32 == 0"] = sum32(data) == 0
    checks["头 0x78 == project|project<<16"] = h["proj_pair_0x78"] == (h["project"] | h["project"] << 16)
    checks["头 0x7C == 0xA55A5AA5"] = h["marker_0x7c"] == 0xA55A5AA5
    checks["尾 project/marker 与头一致"] = (ft["project"] == h["proj_pair_0x78"] and ft["marker"] == 0xA55A5AA5)
    payload = data[HDR:HDR + ft["encoded_size"]]
    dec, nframes, nlit, used = decode(payload, ft["decoded_size"])
    checks["压缩流长度 == 尾部声明"] = used == ft["encoded_size"]
    checks["解码长度 == 尾部声明"] = len(dec) == ft["decoded_size"]
    checks["解码后 sum32 == 0"] = sum32(dec) == 0
    meta_start = (HDR + ft["encoded_size"] + 3) & ~3
    meta = data[meta_start:len(data) - FOOTER]
    rows = sections(dec)
    v = h["version_raw"].to_bytes(4, "little")
    out = dict(
        file=os.path.basename(path), bytes=len(data), sha256=hashlib.sha256(data).hexdigest(),
        header=h, version_bytes=list(v), footer=ft, checks=checks,
        frames=nframes, literal_frames=nlit, compressed_frames=nframes - nlit,
        decoded_bytes=len(dec), decoded_sha256=hashlib.sha256(dec).hexdigest(),
        metadata=dict(offset=meta_start, length=len(meta), sha256=hashlib.sha256(meta).hexdigest()),
        sections=[dict(name=r["name"], start=hex(r["start"]), end=hex(r["end"]), flags=hex(r["flags"]),
                       bytes=len(r["body"]), sha256=hashlib.sha256(r["body"]).hexdigest()) for r in rows],
    )
    if dump_dir:
        os.makedirs(dump_dir, exist_ok=True)
        for i, r in enumerate(rows):
            open(os.path.join(dump_dir, "%02d_%s.bin" % (i, r["name"])), "wb").write(r["body"])
        open(os.path.join(dump_dir, "decoded.bin"), "wb").write(dec)
    return out, data, dec


def roundtrip(path, outpath):
    info, data, dec = inspect(path)
    ft = info["footer"]
    enc = bytearray()
    for p in range(0, len(dec), 0x6000):
        chunk = dec[p:p+0x6000]
        enc += struct.pack(">H", 0x8000 | len(chunk)) + chunk
    enc += b"\0\0"
    res = bytearray(data[:HDR]) + enc
    res += bytes((-len(res)) % 4)
    res += data[info["metadata"]["offset"]:len(data) - FOOTER]
    res += struct.pack("<6I", ft["project"], ft["marker"], ft["fw_type"], len(enc), len(dec), 0)
    struct.pack_into("<I", res, len(res) - 4, (-sum32(res[:-4])) & 0xFFFFFFFF)
    open(outpath, "wb").write(res)
    info2, _, dec2 = inspect(outpath)
    return dict(output=outpath, output_bytes=len(res), output_sha256=info2["sha256"],
                checks=info2["checks"], decoded_identical=dec2 == dec,
                encoded_size=len(enc))


def main():
    ap = argparse.ArgumentParser()
    sp = ap.add_subparsers(dest="cmd", required=True)
    a = sp.add_parser("inspect"); a.add_argument("fw"); a.add_argument("--json"); a.add_argument("--dump-dir")
    b = sp.add_parser("roundtrip"); b.add_argument("fw"); b.add_argument("out")
    args = ap.parse_args()
    if args.cmd == "inspect":
        info, _, _ = inspect(args.fw, args.dump_dir)
        s = json.dumps(info, ensure_ascii=False, indent=2)
        if args.json:
            open(args.json, "w").write(s)
        print(s)
    else:
        print(json.dumps(roundtrip(args.fw, args.out), ensure_ascii=False, indent=2))


if __name__ == "__main__":
    main()

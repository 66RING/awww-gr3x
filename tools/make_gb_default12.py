"""V12：卡上默认带一张关机图（机主 2026-11-29："关机图我们默认带一个，作为到时候增加关机图的时候，可以找到的位置提醒"）。
原图 work/v12/关机默认图/原图_机主提供.jpg（720x480，4:2:0 + DRI + EXIF/Photoshop 段）→ 重编成和本机内嵌预览同一种格式：
720x480 baseline、4:2:2、没有重启间隔、没有任何 APP 段（原厂关机画图拿到的和本机预览一样，最稳）。
输出 work/awww_card_v12/AWWW_SHUTDOWN/AWWW.JPG（8.3 名，排在本机照片 R*.JPG 前面 = 第 1 张）。只放卡上文件夹、不改默认配置（仍是原厂）。
用法：.venv/bin/python -I tools/make_gb_default12.py
"""
import io
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB

SRC = LAB / 'work/v12/关机默认图/原图_机主提供.jpg'
DST = LAB / 'work/awww_card_v12/AWWW_SHUTDOWN/AWWW.JPG'


def strip_app(b):
    """去掉 FFD8 之后、SOS 之前的 APPn / COM 段"""
    out, i = bytearray(b[:2]), 2
    while True:
        m, n = b[i + 1], (b[i + 2] << 8) | b[i + 3]
        if m == 0xDA:
            return bytes(out + b[i:])
        if not (0xE0 <= m <= 0xEF or m == 0xFE):
            out += b[i:i + 2 + n]
        i += 2 + n


def make():
    im = Image.open(SRC).convert('RGB')
    assert im.size == (720, 480), im.size
    buf = io.BytesIO()
    im.save(buf, 'JPEG', quality=95, subsampling=1, optimize=False, progressive=False)
    b = strip_app(buf.getvalue())
    chk = Image.open(io.BytesIO(b))
    assert chk.size == (720, 480) and chk.layer[0][1:3] == (2, 1) and b.find(b'\xff\xdd') < 0 and b.find(b'\xff\xc0') > 0
    assert 1024 <= len(b) <= 400000, len(b)
    DST.parent.mkdir(parents=True, exist_ok=True)
    DST.write_bytes(b)
    return b


if __name__ == '__main__':
    b = make()
    print(DST, len(b), '字节')

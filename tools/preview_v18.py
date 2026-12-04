"""V18 给机主看的图：作废三页（卡上页面 + 固件同一份 src/menu18.c menu_void 画的张数）+ 片边状态小图（tools/make_roll18.py 预览）。
输出 work/v18/给机主看_作废页.png。用法：.venv/bin/python -I tools/preview_v18.py"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import menu13_ref as MR
from build_awww import LAB
from make_pages10 import decode as decode_page

CARD = LAB / 'work/awww_card_v18/AWWW'
MR.SRC = LAB / 'src/menu18.c'
MR.art = lambda: (LAB / 'src/menu18_art.bin').read_bytes()


def shot(name, kind=None, n=0):
    px = np.ascontiguousarray(decode_page((CARD / f'{name}.AWP').read_bytes())).view('<u4').reshape(480, 720).copy()
    if kind is not None:
        a = MR.art()
        MR.lib().menu_void(MR.ptr(px), 720, a, len(a), kind, n)
    return Image.fromarray(px.view(np.uint8).reshape(480, 720, 4)[..., :3])


items = [('关开关 / 中途换卷：确认（拍了 12 张）', shot('C01C', 0, 12)), ('按 OK 作废：正在删除', shot('C01D', 1, 12)),
         ('删完', shot('C01E', 2, 12)), ('换过卡：一张不删', shot('C01F'))]
sheet = Image.new('RGB', (720 * 2, (480 + 40) * 2), (10, 10, 10))
d = ImageDraw.Draw(sheet)
for k, (t, im) in enumerate(items):
    x, y = (k % 2) * 720, (k // 2) * 520
    d.text((x + 360, y + 28), t, font=D.font(20, 'Medium'), fill=(230, 215, 190), anchor='ms')
    sheet.paste(im, (x, y + 40))
out = LAB / 'work/v18/给机主看_作废页.png'
sheet.save(out)
print(out)

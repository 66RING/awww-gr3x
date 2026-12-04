"""V18 卡上页面：V13 那 125 页（tools/pages13.py 照出，不改那份）+ 作废四页（机主 2026-11-30："作废全删除"）：
  · C01C 改成作废确认：「你确定要把胶片全扯出来吗？」「那拍的这 N 张就作废啦！！！」，OK = 作废、DISP = 继续拍（N 固件画，tools/make_menu18.py）；
    关开关、中途换卷都用这一页（胶片页的 M01A「没拍满不能换」不再用，页还留着）。
  · C01D 删除中：「正在删除这一卷的 N 张照片」（N = 要删的张数，固件画）；
  · C01E 删完：「已删除这一卷的 N 张照片」（N = 实际发出删除的张数，固件画）；
  · C01F 换过卡：卡上的标记对不上，一张没删。
输出 work/pages720/v18（png + blocks.json）和卷盒 KnnA.CAN；再跑 tools/make_pages18.py。
用法：.venv/bin/python -I tools/pages18.py
"""
import json
import sys
from pathlib import Path

from PIL import ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import design_cam13 as C
import make_menu18 as MN
import pages13 as P13
from build_awww import LAB

OUT = LAB / 'work/pages720/v18'
BOX = (C.PX0 - 8, 100, C.PX1 + 8, 340)
CX = (C.PX0 + C.PX1) / 2
RED_LINE, GOLD_LINE = (150, 70, 52), (120, 96, 58)


def box(d, outline):
    d.rounded_rectangle(BOX, 10, fill=MN.BOX_BG, outline=outline, width=2)


def n_line(d, page):
    """「左段 [N] 右段」：N 的位置留框底色（固件画），左右两段照 make_menu18.slot 排"""
    left, right, fill = MN.LINES[page]
    x0, _, xr = MN.slot(page)
    f = MN.v_font()
    d.text((x0, MN.V_BASE), left, font=f, fill=fill, anchor='ls')
    d.text((xr, MN.V_BASE), right, font=f, fill=fill, anchor='ls')


def button(d, x0, x1, key, label, filled):
    b = (x0, 254, x1, 298)
    if filled:
        d.rounded_rectangle(b, 8, fill=(196, 72, 52))
        kc, lc = (255, 226, 200), D.INK
    else:
        d.rounded_rectangle(b, 8, outline=(110, 103, 95), width=2)
        kc, lc = D.GOLD, D.TEXT2
    fk, fl = D.font(16, 'Semibold'), D.font(20, 'Semibold')
    w = fk.getlength(key) + 8 + fl.getlength(label)
    x = (x0 + x1) / 2 - w / 2
    d.text((x, 284), key, font=fk, fill=kc, anchor='ls')
    d.text((x + fk.getlength(key) + 8, 284), label, font=fl, fill=lc, anchor='ls')


def confirm_void(im, d):
    box(d, RED_LINE)
    d.text((CX, 158), '你确定要把胶片全扯出来吗？', font=D.font(25, 'Semibold'), fill=D.INK, anchor='ms')
    n_line(d, 'C01C')
    button(d, CX - 176, CX - 12, 'OK', '作废', True)
    button(d, CX + 12, CX + 176, 'DISP', '继续拍', False)
    d.text((CX, 326), '作废后，这一卷拍的照片会从卡上删掉', font=D.font(15, 'Medium'), fill=D.SUB, anchor='ms')
    return [('OK', '作废'), ('DISP', '继续拍')]


def deleting(im, d):
    box(d, GOLD_LINE)
    d.text((CX, 158), '胶片见光了……', font=D.font(25, 'Semibold'), fill=D.INK, anchor='ms')
    n_line(d, 'C01D')
    d.text((CX, 270), '请稍候，别关机、别拔卡', font=D.font(17, 'Medium'), fill=D.TEXT2, anchor='ms')
    return [('请稍候', '正在删除')]


def done(im, d):
    box(d, GOLD_LINE)
    d.text((CX, 158), '胶片已见光，这一卷作废了', font=D.font(25, 'Semibold'), fill=D.INK, anchor='ms')
    n_line(d, 'C01E')
    d.text((CX, 270), '按 OK 返回', font=D.font(17, 'Medium'), fill=D.GOLD, anchor='ms')
    return [('OK', '返回'), ('DISP', '回到拍摄')]


def wrong_card(im, d):
    box(d, RED_LINE)
    d.text((CX, 158), '照片一张都没删', font=D.font(25, 'Semibold'), fill=D.INK, anchor='ms')
    f = D.font(18, 'Medium')
    d.text((CX, 210), '现在的卡不是装这一卷时用的卡', font=f, fill=(236, 120, 96), anchor='ms')
    d.text((CX, 242), '为了不删错，照片都留着；这一卷已作废', font=f, fill=D.TEXT2, anchor='ms')
    d.text((CX, 290), '按 OK 返回', font=D.font(17, 'Medium'), fill=D.GOLD, anchor='ms')
    return [('OK', '返回'), ('DISP', '回到拍摄')]


def void_pages():
    return {'C01C': P13.cam_page(0, True, confirm_void), 'C01D': P13.cam_page(0, True, deleting),
            'C01E': P13.cam_page(0, True, done), 'C01F': P13.cam_page(0, True, wrong_card)}


def card_pages():
    out0 = P13.OUT
    P13.OUT = OUT                       # pages13 把 png 和 blocks.json 写到它的 OUT：改到 v18，v13 那份不碰
    try:
        pages = P13.card_pages()
        cans = P13.cans()
    finally:
        P13.OUT = out0
    blocks = json.loads((OUT / 'blocks.json').read_text())
    for name, im in void_pages().items():
        pages[name] = im
        blocks[name] = []
        im.save(OUT / f'{name}.png')
    (OUT / 'blocks.json').write_text(json.dumps(blocks, indent=0))
    return pages, cans


def preview(pages):
    from PIL import Image
    names = ['C01C', 'C01D', 'C01E', 'C01F']
    sheet = Image.new('RGB', (D.W * 2, (D.H + 36) * 2), (10, 10, 10))
    sd = ImageDraw.Draw(sheet)
    for k, n in enumerate(names):
        x, y = (k % 2) * D.W, (k // 2) * (D.H + 36)
        sd.text((x + D.W / 2, y + 26), n, font=D.font(20, 'Medium'), fill=(220, 210, 190), anchor='ms')
        sheet.paste(pages[n], (x, y + 36))
    p = LAB / 'work/v18/作废四页.png'
    p.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(p)
    return p


if __name__ == '__main__':
    pages, cans = card_pages()
    print(len(pages), '页 →', OUT, '卷盒', cans)
    print(preview(pages))

"""V19 方案图（给机主定稿用，不进固件）：文字换图标。
输出 work/v19/方案_图标库.png、方案_*.png（左 = 现在 V18，右 = V19 方案）。
用法：.venv/bin/python -I tools/v19_mock.py
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import design_cam13 as C
import icons19 as I
from build_awww import LAB

OUT = LAB / 'work/v19'
V18 = LAB / 'work/pages720/v18'
PX0, PX1 = D.PX0, D.PX1
CX = (PX0 + PX1) / 2
RED = C.RED


def put(im, name, cx, cy, size=56, no=False, color=I.GOLD):
    ic = I.icon(name, size, color, no)
    im.paste(ic, (int(cx - size / 2), int(cy - size / 2)), ic)


def label(d, cx, y, text, color=None, size=15):
    d.text((cx, y), text, font=D.font(size, 'Medium'), fill=color or D.TEXT2, anchor='ms')


def chip(im, d, cx, cy, name, text, no=False, size=52, color=I.GOLD):
    put(im, name, cx, cy, size, no, color)
    label(d, cx, cy + size / 2 + 20, text)


def arrow(d, x0, x1, y, c=(110, 103, 95)):
    d.line((x0, y, x1, y), fill=c, width=2)
    d.polygon([(x1, y), (x1 - 7, y - 5), (x1 - 7, y + 5)], fill=c)


def cam_page(sel, on=True):
    im, d = D.new_page()
    C.header(d, 0)
    C.left_rows(d, sel, on)
    C.panel(d)
    return im, d


# ---------------------------------------------------------------- AWWW 相机四页
def p_switch(on):
    im, d = cam_page(0, on)
    C.title(d, 122, 'AWWW 相机')
    d.text((PX0, 160), '把 GR 变成一台胶片机。', font=D.font(20, 'Semibold'), fill=D.GOLD, anchor='ls')
    xs = [PX0 + 60, CX, PX1 - 60]
    for x, (n, t, no) in zip(xs, (('can36', '一卷 36 张', False), ('advance', '拍一张 过一张', False), ('play', '拍满才能看', True))):
        chip(im, d, x, 218, n, t, no, 60)
    d.line((PX0, 296, PX1, 296), fill=D.PANEL_LINE)
    C.toggle(d, CX - 100, 326, on)
    D.footer(d, [('↑↓', '选条目'), ('←→', '开 / 关'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def p_roll_none():
    im, d = cam_page(1)
    C.empty_can(d, PX0 + 22, 104, 188)
    x = PX0 + 150
    d.text((x, 136), '还没有上卷', font=D.font(26, 'Semibold'), fill=D.INK, anchor='ls')
    # 去上卷：胶片页 → OK
    put(im, 'tab_film', x + 34, 186, 60)
    arrow(d, x + 70, x + 96, 186)
    put(im, 'ok', x + 132, 186, 60)
    arrow(d, x + 168, x + 194, 186)
    put(im, 'can36', x + 228, 186, 52)
    big = __import__('PIL.ImageFont', fromlist=['x']).truetype(D.STAMP_FONT, 60)
    d.text((x, 270), '0', font=big, fill=(78, 73, 66), anchor='ls')
    d.text((x + big.getlength('0') + 8, 270), '/ 36', font=__import__('PIL.ImageFont', fromlist=['x']).truetype(D.STAMP_FONT, 28), fill=(78, 73, 66), anchor='ls')
    C.strip36(d, PX0 + 4, 322, 0, False)
    C.lamp(im, PX0 + 9, 383, (110, 103, 95), 6)
    d = ImageDraw.Draw(im)
    d.text((PX0 + 24, 390), '未上卷', font=D.font(18, 'Semibold'), fill=D.INK, anchor='ls')
    D.footer(d, [('↑↓', '选条目'), ('OK', '去上卷'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def p_howto():
    im, d = cam_page(2)
    C.title(d, 122, '怎么拍')
    steps = [('power', '打开'), ('can36', '上卷'), ('shutter', '拍一张'), ('adj', '过片'), ('strip36', '拍满看片')]
    n = len(steps)
    xs = [PX0 + 34 + k * (PX1 - PX0 - 68) / (n - 1) for k in range(n)]
    for k, (x, (ic, t)) in enumerate(zip(xs, steps)):
        d.ellipse((x - 11, 158, x + 11, 180), outline=D.GOLD, width=2)
        d.text((x, 175), str(k + 1), font=D.font(14, 'Semibold'), fill=D.GOLD, anchor='ms')
        put(im, ic, x, 232, 58)
        label(d, x, 294, t, D.INK, 17)
        if k < n - 1:
            arrow(d, x + 36, xs[k + 1] - 36, 232)
    # 拍一张 ↔ 过片 循环
    d.arc((xs[2] - 4, 306, xs[3] + 4, 350), 0, 180, fill=(110, 103, 95), width=2)
    d.polygon([(xs[2] - 4, 328), (xs[2] - 10, 320), (xs[2] + 2, 320)], fill=(110, 103, 95))
    label(d, (xs[2] + xs[3]) / 2, 372, '× 36', D.SUB, 15)
    D.footer(d, [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def p_rules():
    im, d = cam_page(3)
    C.title(d, 122, '拍摄规则')
    rules = [('play', '不能回放', True), ('menu', '原厂菜单', True), ('can_lock', '换卷 = 作废', False),
             ('burst', '不连拍', True), ('timer', '不定时', True),
             ('movie', '不录像', True), ('udial', 'U 档不拍', True), ('jpg', '只出 JPG', False),
             ('half', '过片前不对焦', True), ('resume', '关机续拍', False)]
    cols = 5
    for k, (ic, t, no) in enumerate(rules):
        x = PX0 + 30 + (k % cols) * (PX1 - PX0 - 60) / (cols - 1)
        y = 186 + (k // cols) * 104
        chip(im, d, x, y, ic, t, no, 46)
    d.text((PX0, 404), '不开 AWWW 相机：胶片、质感照样能用', font=D.font(15, 'Medium'), fill=D.GOLD, anchor='ls')
    D.footer(d, [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


# ---------------------------------------------------------------- 作废四页（N 由固件画，这里画成 12）
BOX = (C.PX0 - 8, 100, C.PX1 + 8, 340)


def void_page(kind):
    im, d = cam_page(0)
    red = kind in ('confirm', 'card')
    d.rounded_rectangle(BOX, 10, fill=(30, 22, 18), outline=(150, 70, 52) if red else (120, 96, 58), width=2)
    if kind == 'confirm':
        put(im, 'trash', CX - 60, 168, 64, color=RED)
        d.text((CX - 14, 184), '12', font=__import__('PIL.ImageFont', fromlist=['x']).truetype(D.STAMP_FONT, 52), fill=RED, anchor='ls')
        d.text((CX + 46, 184), '张', font=D.font(20, 'Semibold'), fill=RED, anchor='ls')
        d.text((CX, 236), '你确定要把胶片全扯出来吗？', font=D.font(20, 'Semibold'), fill=D.INK, anchor='ms')
        for x, (k, t, hot) in zip((CX - 74, CX + 74), (('OK', '作废', True), ('DISP', '继续拍', False))):
            bx = (x - 64, 262, x + 64, 298)
            d.rounded_rectangle(bx, 8, fill=RED if hot else (30, 22, 18), outline=RED if hot else D.PANEL_LINE, width=2)
            d.text((x, 287), f'{k}  {t}', font=D.font(17, 'Semibold'), fill=D.INK if hot else D.TEXT2, anchor='ms')
        foot = [('OK', '作废'), ('DISP', '继续拍')]
    elif kind == 'deleting':
        put(im, 'trash', CX, 176, 70)
        for k in range(3):
            d.ellipse((CX - 22 + k * 18, 238, CX - 14 + k * 18, 246), fill=D.GOLD if k < 2 else D.DIM)
        d.text((CX, 290), '正在删除 12 张', font=D.font(20, 'Semibold'), fill=D.GOLD, anchor='ms')
        label(d, CX, 318, '别关机、别拔卡', D.SUB)
        foot = [('请稍候', '正在删除')]
    elif kind == 'done':
        put(im, 'check', CX, 178, 72)
        d.text((CX, 268), '已删除 12 张', font=D.font(22, 'Semibold'), fill=D.GOLD, anchor='ms')
        foot = [('OK', '返回'), ('DISP', '回到拍摄')]
    else:
        put(im, 'card', CX, 176, 70, no=True)
        d.text((CX, 268), '换过卡 · 一张没删', font=D.font(22, 'Semibold'), fill=D.INK, anchor='ms')
        foot = [('OK', '返回'), ('DISP', '回到拍摄')]
    D.footer(d, foot)
    return im


# ---------------------------------------------------------------- 装卷确认、没拍完不能换
def load_page():
    im, d = D.new_page()
    C.header(d, 2)
    D.row(d, (D.M, 76, 208, 132), '装卷', True)
    C.panel(d)
    put(im, 'can36', CX, 170, 80)
    d.text((CX, 250), '装这一卷？', font=D.font(24, 'Semibold'), fill=D.INK, anchor='ms')
    for x, (t, hot) in zip((CX - 70, CX + 70), (('装', True), ('不装', False))):
        bx = (x - 56, 272, x + 56, 306)
        d.rounded_rectangle(bx, 8, fill=D.GOLD if hot else D.PANEL, outline=D.GOLD if hot else D.PANEL_LINE, width=2)
        d.text((x, 296), t, font=D.font(18, 'Semibold'), fill=(30, 22, 18) if hot else D.TEXT2, anchor='ms')
    f14 = D.font(14, 'Medium')
    put(im, 'strip36', CX - 150, 362, 34)
    d.text((CX - 126, 367), '拍满才能换', font=f14, fill=D.SUB, anchor='ls')
    put(im, 'trash', CX + 28, 362, 30, color=RED)
    d.text((CX + 50, 367), '中途换 = 作废', font=f14, fill=D.SUB, anchor='ls')
    D.footer(d, [('←→', '装 / 不装'), ('OK', '确定'), ('DISP', '不装')])
    return im


def locked_page():
    im, d = D.new_page()
    C.header(d, 2)
    box = (180, 150, 540, 330)
    d.rounded_rectangle(box, 10, fill=(30, 22, 18), outline=(120, 96, 58), width=2)
    put(im, 'can_lock', 360, 208, 72)
    d.text((360, 286), '12 / 36', font=__import__('PIL.ImageFont', fromlist=['x']).truetype(D.STAMP_FONT, 34), fill=D.GOLD, anchor='ms')
    label(d, 360, 312, '拍满 36 张才能换', D.SUB)
    D.footer(d, [('OK', '返回胶片页'), ('DISP', '退出')])
    return im


# ---------------------------------------------------------------- 关机图两页
def sd_page(sel):
    im, d = D.new_page()
    C.header(d, C.SD_TAB)
    for j, name in enumerate(C.SD_ITEMS):
        D.row(d, (D.M, 76 + j * 64, 208, 132 + j * 64), name, sel == j)
    C.panel(d)
    if sel == 1:
        C.title(d, 122, '怎么导入')
        xs = [PX0 + 56, CX, PX1 - 56]
        put(im, 'folder', xs[0], 186, 58)
        label(d, xs[0], 238, 'AWWW_SHUTDOWN', D.GOLD, 13)
        put(im, 'image', xs[1], 186, 58)
        label(d, xs[1], 238, '放 JPG', D.TEXT2)
        put(im, 'ok', xs[2], 186, 58)
        label(d, xs[2], 238, '选一张 按 OK', D.TEXT2)
        arrow(d, xs[0] + 40, xs[1] - 40, 186)
        arrow(d, xs[1] + 40, xs[2] - 40, 186)
        # 文件名规则
        d.line((PX0, 266, PX1, 266), fill=D.PANEL_LINE)
        d.text((PX0, 296), '文件名', font=D.font(16, 'Semibold'), fill=D.SUB, anchor='ls')
        f = D.font(17, 'Semibold')
        for y, name, ok in ((330, 'R0001234.JPG', True), (366, 'Holiday photo 2024.jpg', False)):
            put(im, 'check' if ok else 'image', PX0 + 14, y - 6, 26, no=not ok, color=D.GOLD if ok else D.DIM)
            d.text((PX0 + 38, y), name, font=f, fill=D.INK if ok else D.DIM, anchor='ls')
        d.text((PX1, 330), '最多 8 个字母或数字 + .JPG', font=D.font(14, 'Medium'), fill=D.GOLD, anchor='rs')
        d.text((PX1, 366), '太长会被跳过', font=D.font(14, 'Medium'), fill=D.SUB, anchor='rs')
    else:
        C.title(d, 122, '注意事项')
        items = [('frame32', '720 × 480', False), ('stack', '最多 20 张', False), ('image', '≤ 400 KB', False),
                 ('chip', '存在机内', False), ('card', '拔卡照常', False), ('folder', '没文件夹 不动', False)]
        for k, (ic, t, no) in enumerate(items):
            x = PX0 + 40 + (k % 3) * (PX1 - PX0 - 80) / 2
            y = 190 + (k // 3) * 106
            chip(im, d, x, y, ic, t, no, 48)
        d.text((PX0, 404), '图读不出来 → 关机照原厂画面', font=D.font(15, 'Medium'), fill=D.SUB, anchor='ls')
    D.footer(d, [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


# ---------------------------------------------------------------- 取景片边提示（只画提示条）
def hints():
    im = Image.new('RGB', (720, 300), D.BG)
    d = ImageDraw.Draw(im)
    rows = [('待拍摄', [('lamp', C.GREEN), ('text', '待拍摄')], [('lamp', C.GREEN)]),
            ('待过片', [('lamp', RED), ('text', '待过片')], [('lamp', RED), ('icon', 'adj')]),
            ('已拍满', [('lamp', RED), ('text', '已拍满 · 请换卷')], [('lamp', RED), ('icon', 'can36')]),
            ('录像', [('text', 'AWWW 相机开着 · 不能录像')], [('icon!', 'movie')]),
            ('U 档', [('text', 'U 档不能拍 · 请转到 P / Av / Tv / M')], [('icon!', 'udial'), ('arrow', None), ('icon', 'pasm')])]
    d.text((24, 26), '现在 V18', font=D.font(15, 'Semibold'), fill=D.SUB, anchor='ls')
    d.text((470, 26), 'V19 方案', font=D.font(15, 'Semibold'), fill=D.GOLD, anchor='ls')
    for k, (name, old, new) in enumerate(rows):
        y = 64 + k * 50
        d.rounded_rectangle((16, y - 20, 704, y + 20), 6, fill=(28, 26, 23))
        for side, items in ((24, old), (470, new)):
            x = side
            for kind, v in items:
                if kind == 'lamp':
                    d.ellipse((x, y - 6, x + 12, y + 6), fill=v); x += 22
                elif kind == 'text':
                    d.text((x, y + 6), v, font=D.font(16, 'Medium'), fill=D.TEXT2, anchor='ls'); x += D.font(16, 'Medium').getlength(v) + 10
                elif kind == 'arrow':
                    arrow(d, x, x + 18, y); x += 26
                else:
                    put(im, v, x + 16, y, 32, no=kind == 'icon!'); x += 40
    return im


# ---------------------------------------------------------------- 质感页脚注
def tex_note():
    im = Image.open(V18 / 'S01A.png').convert('RGB')
    d = ImageDraw.Draw(im)
    d.rectangle((0, 330, 720, 430), fill=D.BG)
    put(im, 'films', 42, 366, 40)
    d.text((70, 373), '所有胶片通用', font=D.font(16, 'Medium'), fill=D.GOLD, anchor='ls')
    return im


# ---------------------------------------------------------------- 输出
def icon_sheet():
    names = I.NAMES
    cols = 8
    im = Image.new('RGB', (cols * 120, (len(names) + cols - 1) // cols * 130 + 60), D.BG)
    d = ImageDraw.Draw(im)
    d.text((20, 36), 'V19 图标库（草稿）· 斜杠 = 不能 / 关掉', font=D.font(20, 'Semibold'), fill=D.GOLD, anchor='ls')
    for k, n in enumerate(names):
        x, y = (k % cols) * 120 + 60, (k // cols) * 130 + 110
        no = n in ('play', 'movie', 'burst', 'timer', 'udial')
        put(im, n, x, y, 64, no)
        d.text((x, y + 52), n, font=D.font(13, 'Medium'), fill=D.SUB, anchor='ms')
    return im


def pair(name, old, new, note):
    W, H = 720, 480
    im = Image.new('RGB', (W * 2 + 30, H + 96), (12, 11, 10))
    d = ImageDraw.Draw(im)
    d.text((0, 30), name, font=D.font(22, 'Semibold'), fill=D.INK, anchor='ls')
    d.text((0, 62), note, font=D.font(16, 'Medium'), fill=D.SUB, anchor='ls')
    d.text((0, 88), '现在 V18', font=D.font(14, 'Semibold'), fill=D.DIM, anchor='ls')
    d.text((W + 30, 88), 'V19 方案', font=D.font(14, 'Semibold'), fill=D.GOLD, anchor='ls')
    old = old if isinstance(old, Image.Image) else Image.open(V18 / f'{old}.png').convert('RGB')
    im.paste(old.resize((W, H)), (0, 96))
    im.paste(new, (W + 30, 96))
    return im


def stack(imgs, path):
    w = max(i.width for i in imgs)
    out = Image.new('RGB', (w, sum(i.height for i in imgs) + 40 * (len(imgs) - 1)), (12, 11, 10))
    y = 0
    for i in imgs:
        out.paste(i, (0, y))
        y += i.height + 40
    out.save(path)
    print(path.relative_to(LAB), out.size)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    icon_sheet().save(OUT / '方案_图标库.png')
    P = [
        pair('相机开关', 'C01B', p_switch(True), '两段说明 → 三个图标：一卷 36 张 / 拍一张过一张 / 拍满才能看'),
        pair('当前胶卷 · 未上卷', 'C02A', p_roll_none(), '「在胶片或收藏页选一卷，按 OK 上卷…」→ 胶片页 → OK → 上卷'),
        pair('怎么拍', 'C03A', p_howto(), '四步文字 → 五个图标一条线：打开 → 上卷 → 拍一张 ⇄ 过片（×36）→ 拍满看片'),
        pair('拍摄规则', 'C04A', p_rules(), '七行规则 → 十个图标，斜杠 = 不能；只留一句「不开 AWWW 相机也能用胶片、质感」'),
    ]
    stack(P, OUT / '方案_1_AWWW相机.png')
    P = [
        pair('作废确认（保留一句话）', 'C01C', void_page('confirm'), '不可撤回的一页，按约定保留一句话；张数做大、配垃圾桶'),
        pair('删除中', 'C01D', void_page('deleting'), '图标 + 张数 + 「别关机、别拔卡」'),
        pair('删完', 'C01E', void_page('done'), '对勾 + 已删除 N 张'),
        pair('换过卡', 'C01F', void_page('card'), '卡打斜杠 + 一句'),
    ]
    stack(P, OUT / '方案_2_作废.png')
    P = [
        pair('装卷确认', 'D01A', load_page(), '两行说明 → 卷盒 + 两个小图标（拍满才能换 / 中途换 = 作废）'),
        pair('没拍完不能换', 'M01A', locked_page(), '锁住的卷盒 + 进度'),
        pair('关机 · 怎么导入', 'G02A', sd_page(1), '三步图标 + 新的文件名规则（对 / 错示例）；「不用改名」删掉'),
        pair('关机 · 注意事项', 'G03A', sd_page(2), '六行 → 六个图标'),
    ]
    stack(P, OUT / '方案_3_装卷与关机.png')
    P = [pair('质感页脚注', 'S01A', tex_note(), '「注意：质感页面所有效果作用于任何胶片」→ 两卷图标 + 所有胶片通用')]
    h = hints()
    hh = Image.new('RGB', (1470, h.height + 70), (12, 11, 10))
    dd = ImageDraw.Draw(hh)
    dd.text((0, 30), '取景片边提示', font=D.font(22, 'Semibold'), fill=D.INK, anchor='ls')
    dd.text((0, 60), '提示字 → 状态灯 + 图标（录像、U 档打斜杠）', font=D.font(16, 'Medium'), fill=D.SUB, anchor='ls')
    hh.paste(h, (0, 70))
    P.append(hh)
    stack(P, OUT / '方案_4_片边与质感.png')


if __name__ == '__main__':
    main()

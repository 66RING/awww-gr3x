"""把页面里写着 GR1 的文字改成 IIIx 的内容（在 relayout720 之后运行，原地修改）。

用法：.venv/bin/python -I tools/patch_text_iiix.py work/pages720/orig work/pages720/tuned
字体、字号、颜色是对着原文逐行比出来的（见 retext.py）。
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from retext import font, replace

BOX_BG = np.array([28, 25, 21.])      # 关于页信息框底色
PAGE_BG = np.array([16, 16, 15.])     # 页面底色


def at(face, size, left, top, color, bg, bold):
    """让文字左边缘落在 left、汉字顶端落在 top。"""
    f = font(size, face)
    return dict(size=size, face=face, x=left - f.getbbox('理')[0], y=top - f.getbbox('理')[1],
                color=np.array(color, float), bg=bg, bold=bold)


ABOUT = at('Regular', 17, 339, 164, (240, 236, 226), BOX_BG, .2)
LEAK = at('Semibold', 16, 174, 359, (248, 244, 232), PAGE_BG, .3)

EDITS = {
    # 关于页·本机信息：适用机型、基础固件
    'A01A': [((334, 158, 560, 186), ABOUT, '理光 GR IIIx'),
             ((334, 191, 500, 219), dict(ABOUT, y=ABOUT['y'] + 33), '理光原厂 1.60')],
    # 关于页·开发目的：第一行末尾的"初代"去掉，变成"是想让这台 / GR可以继续发光发热。"
    'A03A': [((606, 127, 640, 147), None, None)],
    # 质感页·漏光（三个档位的页面）
    'S03A': [((170, 354, 330, 384), LEAK, '成片效果还在开发中。')],
    'S03B': [((170, 354, 330, 384), LEAK, '成片效果还在开发中。')],
    'S03C': [((170, 354, 330, 384), LEAK, '成片效果还在开发中。')],
}


def patch(folder):
    folder = Path(folder)
    for name, edits in EDITS.items():
        path = folder / f'{name}.png'
        a = np.asarray(Image.open(path).convert('RGB'))
        for erase, p, text in edits:
            if p is None:
                x0, y0, x1, y1 = erase
                a = a.copy()
                a[y0:y1, x0:x1] = BOX_BG.astype(np.uint8)
            else:
                a = replace(a, p, erase, text)
        Image.fromarray(a).save(path)
    print(folder, '改了', len(EDITS), '页')


if __name__ == '__main__':
    for f in sys.argv[1:]:
        patch(f)

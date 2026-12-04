"""V19 卡上页面（tools/make_pages18.py 复制来，只换路径、标记；格式、编码同 V18）：
work/pages720/v19/*.png → work/awww_card_v19/AWWW。V19 = V18 的 128 页，改了 A02A / A03A / G02A / G03A（tools/pages19.py）。
标记文件换成 PAGES.V19：机内是 V18 那套时不会被当成完整，卡上放了 V19 文件夹就重拷。
写 src/awww19_pages.inc（PAGE_FILE）、src/awww19_names.inc（页名表）。V18 的 src/awww18_*.inc 不动。
用法：.venv/bin/python -I tools/make_pages19.py（先跑 tools/pages19.py）
"""
import json
import shutil
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from make_pages import STEP
from make_pages13 import encode, decode, HEADROOM, LIMIT

SRC = LAB / 'work/pages720/v19'
DST = LAB / 'work/awww_card_v19/AWWW'
NAMES_INC = LAB / 'src/awww19_names.inc'
MARK_NAME = 'PAGES.V19'
MARK = b'AWWW V19 pages 128 cans 52'.ljust(32, b'\0')
INC = LAB / 'src/awww19_pages.inc'
PREVIEW = LAB / 'work/pages_awp_v19'
N_PAGES = 128


def load(name, card=DST):
    data = (card / f'{name}.AWP').read_bytes()
    return data, decode(data)


def build():
    blocks = json.loads((SRC / 'blocks.json').read_text())
    DST.mkdir(parents=True, exist_ok=True)
    for p in list(DST.glob('*.AWP')) + list(DST.glob('PAGES.*')) + list(DST.glob('*.CAN')):
        p.unlink()
    PREVIEW.mkdir(parents=True, exist_ok=True)
    enc = {}
    for name in sorted(blocks):
        rgb = np.asarray(Image.open(SRC / f'{name}.png').convert('RGB'))
        enc[name] = encode(rgb, [tuple(b) for b in blocks[name]])
    biggest = max(len(b) for b in enc.values())
    size = -(-(biggest + HEADROOM) // STEP) * STEP
    assert size <= LIMIT, (size, LIMIT)
    INC.write_text('@ tools/make_pages19.py 生成，别手改；改了要重新汇编固件，卡上的页面也要一起换\n'
                   f'    .equ PAGE_FILE, {size}          @ 卡上每页 .AWP 文件的大小（AWP2）\n')
    names = sorted(enc)
    assert all(len(n) == 4 for n in names), [n for n in names if len(n) != 4]
    assert len(names) == N_PAGES, len(names)   # V19：页数同 V18
    cans = sorted(SRC.glob('K*.CAN'))
    assert len(cans) == 52 and len({p.stat().st_size for p in cans}) == 1
    for p in cans:
        shutil.copy(p, DST / p.name)
    NAMES_INC.write_text('@ tools/make_pages19.py 生成，别手改：卡上 AWWW\\ 里的全部页面（拷进相机时逐张拷），每个 4 字符\n'
                         f'    .equ PAGE_COUNT, {len(names)}\n'
                         f'    .equ CAN_COUNT, {len(cans)}             @ 卷盒文件 K01A.CAN–K{len(cans):02d}A.CAN（胶片号 = 文件号），每个 CAN_FILE 字节\n'
                         f'    .equ CAN_FILE, {cans[0].stat().st_size}\n' + ''.join(f'    .ascii "{n}"\n' for n in names))
    (DST / MARK_NAME).write_bytes(MARK)
    stats = []
    for name, b in enc.items():
        data = b + bytes(size - len(b))
        (DST / f'{name}.AWP').write_bytes(data)
        rgba = decode(data)
        Image.fromarray(rgba[..., :3]).save(PREVIEW / f'{name}.png')
        src = np.asarray(Image.open(SRC / f'{name}.png').convert('RGB')).astype(int)
        err = np.abs(rgba[..., :3].astype(int) - src)
        stats.append((name, len(b), err.mean(), err.max()))
    return size, stats


NOTE = LAB / 'src/awww19_note.txt'        # V19：给拆包的人看的一段话，卡上也放一份（固件不读，拷页面只认 .AWP / .CAN / PAGES.*）


if __name__ == '__main__':
    size, stats = build()
    shutil.copyfile(NOTE, DST / 'README.TXT')
    print(f'{len(stats)} 页，每页文件 {size} 字节；数据 {min(s[1] for s in stats)}–{max(s[1] for s in stats)}，'
          f'平均误差最大 {max(s[2] for s in stats):.2f}')

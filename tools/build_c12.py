"""V12：把 src/mov12.c（录像画幅 SPS 改写）、src/gb12.c（关机图导入）编成能并进 src/v12_film.s 的 src/mov12.inc、src/gb12.inc。
编译参数和检查同 tools/build_tex.py（不碰 VFP / NEON、没有对外调用、没有 .data / .bss），另外：
  · 局部标号 .L… 一律改成 .Lm12… / .Lg12…，和同一个汇编文件里 tex_fx11.inc 的标号不撞；
  · 函数名不能和 src/v12_film.s 里已有的标号、两个 .inc 之间互相重名（这里检查）。
用法：tools/build_v12.py 打包前自动调用；单独跑 .venv/bin/python -I tools/build_c12.py
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from build_tex import FLAGS, DROP

SRC = LAB / 'src/mov12.c'
OUT = LAB / 'src/mov12.inc'
HOST = LAB / 'src/v12_film.s'
UNITS = [(SRC, OUT, '.Lm12', 'mov_avcc_crop'), (LAB / 'src/gb12.c', LAB / 'src/gb12.inc', '.Lg12', 'gb_extract'),
         (LAB / 'src/roll12.c', LAB / 'src/roll12.inc', '.Lr12', 'roll_paint'),
         (LAB / 'src/menu12.c', LAB / 'src/menu12.inc', '.Lu12', 'menu_sd'),                  # V12 定稿：菜单动态部分
         (LAB / 'src/jd12.c', LAB / 'src/jd12.inc', '.Lj12', 'jd_thumb'),                       # V12 定稿：关机图缩略图解码
         (LAB / 'src/gbx.c', LAB / 'src/gbx.inc', '.Lx12', 'gbx_merge')]                        # V12 定稿：关机图对账
EXTRA = {'jd12.c': ['-fwrapv']}         # 解码器：坏数据时整数溢出按回绕算（不让编译器按"未定义"优化）


def compile_c(src=SRC, prefix='.Lm12', must='mov_avcc_crop'):
    flags = [*FLAGS, '-mno-unaligned-access', *EXTRA.get(Path(src).name, [])]
    with tempfile.TemporaryDirectory() as td:
        s = Path(td) / 'mov12.s'
        subprocess.run(['xcrun', 'clang', *flags, '-S', str(src), '-o', str(s)], check=True)
        raw = s.read_text()
    out = [f'@ 由 tools/build_c12.py 从 {src.relative_to(LAB)} 生成，别手改。clang 参数：{" ".join(flags)}', '    .arm',
           '    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）']
    funcs, calls = set(), set()
    for line in raw.splitlines():
        t = line.strip()
        word = t.split()[0] if t else ''
        if word in DROP:
            continue
        if word == '.section':
            if '.note.GNU-stack' in t:
                continue
            assert '.rodata' in t, f'不认识的段：{t}'
            out.append('    .p2align 4                          @ 原来的只读常量段，并进 .text')
            continue
        assert word not in ('.data', '.bss', '.comm', '.lcomm'), f'不能有可写数据：{t}'
        assert not re.match(r'v[a-z0-9]+(\.[a-z0-9]+)*$', word), f'有 VFP / NEON 指令：{t}'
        m = re.match(r'\.type\s+(\w+),%function', t)
        if m:
            funcs.add(m.group(1))
        m = re.match(r'(b|bl)(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?\s+(\S+)$', t)
        if m and not m.group(3).startswith('.L'):
            calls.add(m.group(3))
        assert not word.startswith('blx'), f'不该有 blx：{t}'
        out.append(re.sub(r'\.L', prefix, line))
    assert calls <= funcs, f'对外调用：{calls - funcs}'
    assert must in funcs
    host = set(re.findall(r'^([A-Za-z_]\w*):', HOST.read_text(), re.M))
    host |= set(re.findall(r'^([A-Za-z_]\w*):', (LAB / 'src/tex_fx11.inc').read_text(), re.M))   # 同一个汇编文件里并进来的质感出图
    labels = funcs | set(re.findall(r'^(\w+):', '\n'.join(out), re.M))
    clash = labels & host
    assert not clash, f'和 v12_film.s 重名：{clash}'
    return '\n'.join(out) + '\n', sorted(labels)


def generate():
    seen, allf = set(), []
    for src, out, prefix, must in UNITS:
        text, labels = compile_c(src, prefix, must)
        assert not seen & set(labels), f'两个 .inc 重名：{seen & set(labels)}'
        seen |= set(labels)
        allf += labels
        if not out.exists() or out.read_text() != text:
            out.write_text(text)
    return allf


if __name__ == '__main__':
    print(generate())

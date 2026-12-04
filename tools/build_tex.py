"""把 src/tex_fx.c 编成能并进 src/v8_film.s 的汇编 src/tex_fx.inc，并重新生成 src/tex_tables.bin（tools/tex_model.py）。

编译：Xcode clang，-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fropi
  · -mfloat-abi=soft：只用整数寄存器，不碰 VFP / NEON（JPEG 编码任务里不动浮点上下文）；
  · -fropi：只读常量用 PC 相对寻址；常量段改放进 .text（和代码同一段），汇编时直接算出偏移，不留重定位；
  · Cortex-A7 有硬件除法，除法编成 udiv / sdiv，不调运行库。
生成后检查：没有 VFP / NEON 指令，没有对外调用（bl 只到本文件里的函数，blx 只经寄存器 = 刷缓存回调），没有 .data / .bss。
用法：.venv/bin/python -I tools/build_tex.py（tools/build_v8.py 每次打包前自动调用）
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
import importlib

SRC = LAB / 'src/tex_fx.c'
OUT = LAB / 'src/tex_fx.inc'
# 每一版自己的源文件、生成文件、参考模型（V8 已放行，保持能原样重打）：版本 → (C 源, 生成的汇编, 模型模块名)
VARIANTS = {8: (SRC, OUT, 'tex_model'), 9: (LAB / 'src/tex_fx9.c', LAB / 'src/tex_fx9.inc', 'tex_model9'),
            10: (LAB / 'src/tex_fx10.c', LAB / 'src/tex_fx10.inc', 'tex_model10'),
            11: (LAB / 'src/tex_fx11.c', LAB / 'src/tex_fx11.inc', 'tex_model11')}
FLAGS = ['-target', 'armv7a-none-eabi', '-mcpu=cortex-a7', '-marm', '-mfloat-abi=soft', '-O2', '-ffreestanding',
         '-fno-builtin', '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-fno-exceptions', '-fropi',
         '-fno-stack-protector', '-fomit-frame-pointer', '-fno-common', '-Wall', '-Wextra', '-Werror']
# V10：主图可能是从整幅中间切出来的一块（机内 1:1、裁切变焦），起点不再 16 对齐，禁止编译器把相邻字节读写合并成
# 可能不对齐的宽访问（V8 / V9 不加，保持原样重打）
EXTRA = {10: ['-mno-unaligned-access'], 11: ['-mno-unaligned-access']}
DROP = ('.file', '.ident', '.addrsig', '.eabi_attribute', '.cpu', '.fpu', '.syntax', '.fnstart', '.fnend', '.cantunwind',
        '.text', '.code', '.save', '.vsave', '.pad', '.setfp', '.movsp', '.personality', '.personalityindex', '.handlerdata')


def compile_c(src=SRC, extra=()):
    with tempfile.TemporaryDirectory() as td:
        s = Path(td) / 'tex_fx.s'
        subprocess.run(['xcrun', 'clang', *FLAGS, *extra, '-S', str(src), '-o', str(s)], check=True)
        raw = s.read_text()
    out = [f'@ 由 tools/build_tex.py 从 {src.relative_to(LAB)} 生成，别手改。clang 参数：{" ".join([*FLAGS, *extra])}', '    .arm',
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
            calls.add(m.group(3))                       # 直接跳转 / 调用（含尾调用）：只能到本文件的函数
        if word.startswith('blx'):
            assert re.match(r'blx\w*\s+(r\d+|ip|lr)$', t), f'blx 只能经寄存器：{t}'
        out.append(line)
    assert calls <= funcs, f'对外调用：{calls - funcs}'
    assert 'tex_run' in funcs
    return '\n'.join(out) + '\n', sorted(funcs)


def generate(verbose=False, version=8):
    src, out, model = VARIANTS[version]
    tex_model = importlib.import_module(model)
    text, funcs = compile_c(src, EXTRA.get(version, ()))
    old = out.read_text() if out.exists() else None
    if old != text:
        out.write_text(text)
    tb = tex_model.tables()
    oldt = tex_model.TABLES.read_bytes() if tex_model.TABLES.exists() else None
    if oldt != tb:
        tex_model.TABLES.write_bytes(tb)
    if verbose:
        print(f'{out.relative_to(LAB)}：{len(text.splitlines())} 行，函数 {", ".join(funcs)}', '（未变）' if old == text else '（已更新）')
        print(f'{tex_model.TABLES.relative_to(LAB)}：{len(tb)} 字节', '（未变）' if oldt == tb else '（已更新）')
    return funcs


if __name__ == '__main__':
    generate(verbose=True, version=int(sys.argv[1]) if len(sys.argv) > 1 else 8)

"""胶片编号、名称和显示顺序（唯一来源；src/awww_view.s 的 film_order 和 preview/index.html 要和这里一致）。

胶片编号 = 卡上文件名 R{编号:02d}A.AWP 里的数字，也是 GR1 母版页面的编号；第 31 卷（高反差黑白，原厂模式）和
32–35 卷（2026-11-25 补的四卷经典胶片）是 IIIx 新加的。拟合的胶片 = 3..30 和 32..35（FITTED）。
"""
NAMES = {
    1: '理光正片', 2: '理光负片', 3: 'UltraMax 400', 4: 'Superia 400', 5: 'Portra 400', 6: 'Ektar 100',
    7: 'Vision3 250D', 8: 'Gold 200', 9: 'Pro 400H', 10: 'CineStill 800T', 11: 'ColorPlus 200',
    12: 'Provia 100F', 13: 'Velvia 50', 14: 'Eterna 250D', 15: 'Portra 160', 16: 'Ektachrome E100',
    17: 'Lomo 800', 18: 'Kodak TRI-X 400', 19: 'Kodachrome 64', 20: 'Astia 100', 21: 'Portra 800',
    22: 'Superia 800', 23: 'Vista 200', 24: 'Kodak 2383', 25: 'Kodak 2393', 26: 'Vision3 5219',
    27: 'Classic Neg NC', 28: 'Classic Chrome CC', 29: '电影黄', 30: '电影绿', 31: '高反差黑白',
    32: 'Ilford HP5 Plus 400', 33: 'Kodak T-MAX 400', 34: 'Fuji Acros 100 II', 35: 'Fujicolor C200',
}

# GR1 原来的 30 卷顺序（母版页角写的是这个顺序里的位置）
OLD = [1, 2, 29, 30, 8, 11, 3, 15, 5, 21, 6, 19, 16, 7, 26, 24, 25, 4, 22, 9, 20, 12, 13, 14, 27, 28, 10, 17, 23, 18]

# 新顺序：理光 → 正片（反转片）→ 负片
GROUPS = [
    ('理光', [1, 2, 31, 29, 30]),
    ('正片', [13, 12, 20, 28, 16, 19]),
    ('负片', [15, 5, 21, 6, 8, 11, 3, 35, 9, 4, 22, 23, 27, 17,  # 民用 / 专业彩负
              7, 26, 14, 10,                                    # 电影负片
              24, 25,                                           # 电影拷贝片
              18, 32, 33, 34]),                                 # 黑白负片
]
ORDER = [n for _, g in GROUPS for n in g]
FILMS = len(ORDER)
FITTED = [n for n in range(3, FILMS + 1) if n != 31]

assert sorted(ORDER) == list(range(1, FILMS + 1)) and sorted(OLD) == list(range(1, 31))

# ---- V8 起：加 GR1 AWWW V49 新增的胶片（机主 2026-11-27："V49 里新增的胶片模拟都加进来"）----
# IIIx 编号接着排（36 起），V49 编号不同（V49 的 31–35 和我们的 31–35 是不同的卷）。配方：V49 卡上 LUTS\L{V49 编号}.G2P，
# 其中 V49 37 / 40 / 41 / 50 是新配方头，用同一配方哈希对应的 64³ 样表（work/g2p_v49/SOURCE.json）。
# V49 38 ILFORD HP5 PLUS 400 和我们的 32 同名，不重复加（我们的 32 用的是 2026-11-25 选定的 HaldCLUT 版）。
V49 = {36: 31, 37: 32, 38: 33, 39: 34, 40: 35, 41: 36, 42: 37, 43: 39, 44: 40, 45: 41,
       46: 44, 47: 46, 48: 47, 49: 48, 50: 49, 51: 50, 52: 51}
NAMES.update({
    36: 'CineStill 400D', 37: 'LomoChrome Color ’92', 38: 'Kodak Pro Image 100', 39: 'HARMAN Phoenix II 200',
    40: 'Kodak VISION3 50D 5203', 41: 'Kodak VISION3 200T 5213', 42: 'Kodak EASTMAN DOUBLE-X 5222', 43: 'Kodak T-MAX 100',
    44: 'ILFORD DELTA 3200', 45: 'ILFORD ORTHO PLUS 80', 46: 'LomoChrome Metropolis', 47: 'SantaColor 100',
    48: '乐凯 C200', 49: '乐凯 C400', 50: '乐凯 SHD100', 51: '上海牌 GP3 100', 52: 'Kodak TRI-X 400 森山特制版',
})
MONO8 = {18, 32, 33, 34, 42, 43, 44, 45, 50, 51, 52}          # 黑白卷（31 高反差是原厂模式，另算）
GROUPS8 = [
    ('理光', [1, 2, 31, 29, 30]),
    ('正片', [13, 12, 20, 28, 16, 19]),
    ('负片', [15, 5, 21, 6, 8, 11, 3, 35, 9, 4, 22, 23, 27, 17,    # 民用 / 专业彩负
              38, 47, 39, 36, 48, 49, 37, 46,                      # V49 新增彩负
              7, 26, 14, 10, 40, 41,                               # 电影负片（含 V49 的 50D、200T）
              24, 25,                                              # 电影拷贝片
              18, 52, 32, 33, 34, 43, 44, 45, 42, 50, 51]),        # 黑白负片（含 V49 新增）
]
ORDER8 = [n for _, g in GROUPS8 for n in g]
FILMS8 = len(ORDER8)
FITTED8 = [n for n in range(3, FILMS8 + 1) if n != 31]
assert sorted(ORDER8) == list(range(1, FILMS8 + 1)) and set(V49) == set(range(36, FILMS8 + 1))

# ---- V10 起：按品牌排（机主 2026-11-28："按品牌排序会不会好一些，理光在最前面，下来富士，柯达，其它这样"）----
# 同一品牌里保持 ORDER8 的先后（正片 → 彩负 → 电影 → 拷贝片 → 黑白）；其他品牌：CineStill、Ilford、Harman、Lomography、
# Agfa、SantaColor、乐凯、上海。只改显示顺序，胶片编号不变（已选的卷、收藏、照片色调都按编号存）。
BRANDS10 = [
    ('理光', [1, 2, 31, 29, 30]),
    ('富士', [13, 12, 20, 28, 35, 9, 4, 22, 27, 14, 34]),
    ('柯达', [16, 19, 15, 5, 21, 6, 8, 11, 3, 38, 7, 26, 40, 41, 24, 25, 18, 52, 33, 43, 42]),
    ('其他', [36, 10, 32, 44, 45, 39, 17, 37, 46, 23, 47, 48, 49, 50, 51]),
]
ORDER10 = [n for _, g in BRANDS10 for n in g]
assert sorted(ORDER10) == list(range(1, FILMS8 + 1))
assert all(ORDER10.index(a) < ORDER10.index(b) for _, g in BRANDS10 for a, b in zip(g, g[1:]))

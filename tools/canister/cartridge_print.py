"""Artwork for the curved 35 mm sleeves in the desktop preview."""
from functools import lru_cache
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont


FONTS = Path("/System/Library/Fonts/Supplemental")
GOLD = "#f9bf19"
BLACK = "#19191b"
WHITE = "#f1efea"
GREEN = "#139351"


@lru_cache
def face(name, size):
    return ImageFont.truetype(str(FONTS / (name + ".ttf")), size)


class SleevePrint:
    """Place ink in the sleeve's 1536 by 512 layout coordinates."""

    def __init__(self, image, print_mask=None):
        self.image = image
        self.draw = ImageDraw.Draw(image)
        self.print_mask = print_mask

    def y(self, position):
        return round(position * self.image.height / 512)

    def block(self, x0, y0, x1, y1, ink):
        self.draw.rectangle((x0, self.y(y0), x1, self.y(y1)), fill=ink)

    def type(self, text, x, y, size, ink=WHITE, *, limit=295, vertical=False,
             font="Arial Bold", outline=None):
        glyphs = face(font, size)
        while glyphs.getlength(text) > limit:
            size -= 1
            glyphs = face(font, size)
        stroke = 4 if outline else 0
        left, top, right, bottom = glyphs.getbbox(text, stroke_width=stroke)
        mask = Image.new("L", (right - left, bottom - top))
        mask_draw = ImageDraw.Draw(mask)
        mask_draw.text((-left, -top), text, font=glyphs, fill=255, stroke_width=stroke)
        letters = Image.new("RGB", mask.size, outline or ink)
        if outline:
            ImageDraw.Draw(letters).text((-left, -top), text, font=glyphs, fill=ink)
        if vertical:
            letters = letters.transpose(Image.Transpose.ROTATE_270)
            mask = mask.transpose(Image.Transpose.ROTATE_270)
        position = (x - mask.width // 2, self.y(y) - mask.height // 2)
        self.image.paste(letters, position, mask)
        if self.print_mask is not None:
            self.print_mask.paste(255, position + (position[0]+mask.width, position[1]+mask.height), mask)

    def bars(self, x, y0, y1, ink):
        for width, gap in ((4, 4), (9, 3), (2, 4), (5, 4), (3, 7), (8, 3), (3, 4), (7, 4), (4, 5)):
            self.block(x, y0, x + width - 1, y1, ink)
            if self.print_mask is not None:
                ImageDraw.Draw(self.print_mask).rectangle((x, self.y(y0), x+width-1, self.y(y1)), fill=255)
            x += width + gap


RED = "#c8202a"


def kodak_print(p, model, speed):
    """IIIx 版：三卷黄桶各自写上自己的名字（GR1 原版 Gold / UltraMax 只写 Kodak + 数字，ColorPlus 写成了 Kodacolor）"""
    p.block(0, 0, 1535, 511, GOLD)
    if model == "ColorPlus 200":
        for x in range(786, 903, 14):
            p.block(x, 82, x + 4, 318, BLACK)
        p.type("200", 850, 251, 92, vertical=True, outline=BLACK)
        p.type("ColorPlus", 945, 178, 50, RED, vertical=True, font="Arial Bold Italic")
        p.type("Kodak", 721, 185, 56, BLACK, vertical=True)
        p.type("35mm Film for Color Prints", 663, 196, 30, BLACK, vertical=True)
        p.type("DXN", 748, 351, 49, BLACK)
    elif model == "Gold 200":
        p.block(560, 70, 592, 440, RED)
        p.type("Kodak", 640, 150, 56, RED, vertical=True)
        p.type("GOLD", 760, 200, 138, BLACK, vertical=True, limit=300)
        p.type("200", 905, 200, 120, BLACK, vertical=True)
        p.type("C-41  /  36 EXP.", 790, 409, 26, BLACK)
        p.bars(1014, 150, 388, BLACK)
        return GOLD
    else:
        p.type("Kodak", 640, 150, 50, BLACK, vertical=True)
        p.type("ULTRA MAX", 735, 200, 72, RED, vertical=True, limit=330)
        p.type(speed, 880, 200, 138, BLACK, vertical=True)
        p.type("DXN", 735, 380, 40, BLACK)
    p.type("C-41   /   36 EXP.", 790, 420, 26, BLACK)
    p.bars(1014, 150, 388, BLACK)
    return GOLD


def ektar_print(p):
    """IIIx 版：Ektar 不再套 Portra 模板，黑底 + 橙块 + 金色大字 EKTAR"""
    orange = "#e0582a"
    p.block(0, 0, 1535, 511, BLACK)
    p.block(552, 112, 700, 423, orange)
    p.type("C-41", 636, 93, 32)
    p.type("100", 626, 268, 96, BLACK, vertical=True)
    p.type("EKTAR", 790, 220, 118, GOLD, vertical=True, limit=330)
    p.type("Kodak Professional", 898, 200, 30, vertical=True)
    p.type("Color Negative Film", 945, 199, 27, orange, vertical=True, font="Arial")
    p.type("100-36", 1006, 321, 32, vertical=True)
    p.bars(1043, 133, 391, WHITE)
    return BLACK


def kodak_professional(p, model, speed):
    p.block(0, 0, 1535, 511, BLACK)
    note_end = 775 if model in ("Portra 160", "Portra 800") else 711
    p.block(552, 112, note_end, 423, GOLD)
    p.type("C-41", 636, 93, 32)
    p.type("NOTES", note_end - 27, 150, 25, BLACK, vertical=True, font="Arial")
    p.type("Kodak Professional", 918, 183, 32, vertical=True, font="Arial Bold")
    title = f"Ektar {speed}" if model == "Ektar 100" else f"PORTRA {speed}"
    p.type(title, 837 if note_end > 740 else 813, 209, 67, vertical=True, limit=345, font="Arial")
    p.type("Color Negative Film", 754 if note_end < 750 else 970, 199, 31, vertical=True,
           font="Arial", limit=280)
    p.type(f"{speed}-36", 1006, 321, 32, vertical=True)
    p.bars(1043, 133, 391, WHITE)
    return BLACK


def fuji_print(p, model):
    p.block(0, 0, 1535, 511, GREEN)
    p.block(533, 44, 657, 446, WHITE)
    p.type("DX", 617, 287, 30, GREEN, limit=52)
    if model in ("Superia 400", "Superia 800"):
        p.block(672, 83, 829, 346, WHITE)
        p.type(f"X-TRA {model.rsplit(' ', 1)[-1]}", 760, 213, 82, BLACK, limit=358, vertical=True)
        p.type("FILM FOR COLOR PRINTS", 700, 214, 23, BLACK, vertical=True)
        p.type("SUPERIA", 900, 199, 58, vertical=True)
        p.type("FUJICOLOR", 766, 410, 35)
    elif model == "Pro 400H":
        p.block(658, 37, 1535, 230, BLACK)
        p.block(658, 231, 1159, 265, "#82428f")
        p.type("PRO", 802, 112, 92, "#dfc148")
        p.type("400H", 801, 180, 98, "#dfc148")
        p.type("COLOR NEGATIVE FILM", 825, 249, 26, limit=266)
        p.type("FUJICOLOR", 815, 298, 50, limit=275)
        p.type("Professional", 797, 334, 28, font="Arial Italic")
        p.type("FUJIFILM", 786, 407, 43)
    elif model == "Provia 100F":
        p.block(657, 112, 1171, 269, "#2d4293")
        p.block(657, 270, 1171, 365, BLACK)
        p.type("FUJICHROME", 809, 94, 35)
        p.type("PROVIA", 815, 152, 63, font="Arial")
        p.type("100F", 810, 221, 102, font="Arial")
        p.type("DAYLIGHT  /  ISO 100", 794, 292, 25)
        p.type("PROCESS CR-56 / E-6", 794, 321, 25)
        p.type("RDP III     FUJIFILM", 824, 407, 32, limit=265)
    elif model == "Astia 100":
        p.block(657, 81, 1171, 257, "#343683")
        p.block(657, 258, 1171, 295, "#bab7ac")
        p.type("ASTIA", 814, 128, 78)
        p.type("100", 814, 205, 107)
        p.type("DAYLIGHT   /   RAP", 810, 275, 27, BLACK)
        p.type("FUJICHROME", 815, 321, 43, limit=275)
        p.type("PROCESS CR-56 / E-6", 812, 353, 23, limit=265)
        p.type("FUJIFILM", 812, 410, 40)
    else:
        p.block(533, 188, 656, 267, "#2f44a0")
        p.block(657, 320, 1535, 446, WHITE)
        p.type("FUJIFILM", 813, 101, 50)
        p.type("COLOR REVERSAL FILM", 813, 139, 26, limit=265)
        p.type("FUJICHROME", 813, 181, 45, limit=275)
        p.type("FOR PROFESSIONAL", 813, 212, 27, limit=265)
        p.type("ISO 50   /   DAYLIGHT", 813, 251, 29, limit=265)
        p.type("PROCESS CR-56 / E-6", 813, 284, 26, limit=265)
        p.type("Velvia 50", 780, 414, 63, BLACK, limit=244)
    p.bars(1003, 179, 361, WHITE)
    return GREEN


def kodachrome_print(p):
    ruby = "#b52938"
    p.block(0, 0, 1535, 511, GOLD)
    p.block(692, 79, 998, 381, ruby)
    for step in range(3):
        x = 671 - step * 24
        p.draw.polygon([(x, p.y(265)), (x + 10, p.y(265)),
                        (x + 51, p.y(366)), (x + 41, p.y(366))], fill=ruby)
    p.type("Kodak", 635, 183, 50, "#991e2a", vertical=True)
    p.type("Kodachrome", 762, 193, 69, limit=286, vertical=True)
    p.type("64", 881, 237, 118, vertical=True)
    p.type("COLOR SLIDE FILM", 822, 350, 28, limit=263)
    p.type("PROCESS K-14   /   KR 135", 810, 411, 27, BLACK)
    p.bars(1013, 146, 386, BLACK)
    return GOLD


def vista_print(p):
    red = "#bf262c"
    p.block(0, 0, 1535, 511, red)
    p.block(527, 48, 689, 448, "#e4e0d7")
    p.block(987, 48, 1161, 448, "#bcbcb7")
    p.draw.polygon([(627, p.y(99)), (646, p.y(112)), (627, p.y(125)), (608, p.y(112))], fill=red)
    p.type("AGFAPHOTO", 627, 216, 41, BLACK, vertical=True)
    p.type("vista", 774, 195, 111, "#f9d634", vertical=True, font="Arial Bold Italic")
    p.type("200", 911, 227, 93, vertical=True)
    p.type("COLOUR PRINT FILM", 834, 333, 30, limit=258)
    p.type("C-41  /  ISO 200", 836, 405, 26, limit=258)
    p.bars(1020, 157, 383, BLACK)
    return red


def cinestill_print(p):
    p.block(0, 0, 1535, 511, BLACK)
    p.block(741, 38, 1008, 448, "#cf251f")
    for y in (91, 419):
        for x in range(591, 731, 32):
            p.block(x, y - 10, x + 16, y + 10, "#d62725")
    p.type("CineStill", 814, 198, 93, vertical=True, font="Arial")
    p.type("film", 893, 181, 46, vertical=True, font="Arial")
    p.type("800T", 690, 178, 63, "#f94a3a", vertical=True)
    p.type("TUNGSTEN 3200K", 633, 204, 25, vertical=True)
    p.type("C-41", 699, 354, 29)
    p.type("36 EXP.", 923, 420, 26)
    return BLACK


def ektachrome_print(p):
    p.block(0, 0, 1535, 511, "#162d87")
    p.block(579, 112, 748, 438, GOLD)
    p.type("E-6", 660, 92, 35)
    p.type("NOTES", 715, 151, 25, BLACK, vertical=True)
    p.type("E100", 804, 201, 132, vertical=True)
    p.type("EKTACHROME", 913, 169, 36, vertical=True)
    p.type("Color Reversal Film", 961, 176, 25, vertical=True, font="Arial")
    p.type("Kodak Professional", 1004, 212, 26, GOLD, vertical=True)
    return "#162d87"


def motion_print(p, model):
    if model in ("Vision3 250D", "Vision3 5219"):
        p.block(0, 0, 1535, 511, "#ba9b59")
        p.block(543, 51, 1130, 449, GOLD)
        p.block(543, 51, 1130, 176, BLACK)
        p.type("Kodak", 772, 91, 35, "#ed3e26")
        p.type("VISION3", 794, 130, 57, "#d0b47a", font="Arial")
        number = "500T / 5219" if model == "Vision3 5219" else "250D / 5207"
        p.type(number, 783, 230, 63, BLACK)
        p.type("COLOR NEGATIVE FILM", 794, 282, 24, BLACK)
        p.type("35mm   /   ECN-2", 786, 411, 28, BLACK)
        p.bars(1034, 224, 376, BLACK)
        return GOLD
    p.block(0, 0, 1535, 511, "#c7c3bc")
    p.block(548, 67, 1115, 248, BLACK)
    p.draw.polygon([(925, p.y(67)), (1038, p.y(67)), (1090, p.y(179)), (949, p.y(179))],
                   fill="#ed5727")
    p.block(548, 220, 1115, 235, "#ce4924")
    p.type("FUJIFILM", 768, 103, 29)
    p.type("ETERNA", 781, 161, 71, font="Arial")
    p.type("COLOR NEGATIVE FILM", 777, 200, 22)
    p.type("250D   /   8563", 770, 293, 50, BLACK)
    p.type("35mm   /   EI 250", 796, 411, 26, BLACK)
    p.bars(1004, 271, 402, BLACK)
    return "#c7c3bc"


def cinema_print_stock(p, premier):
    shell = "#ac8548" if premier else "#c1a365"
    p.block(0, 0, 1535, 511, shell)
    p.block(553, 74, 1115, 430, GOLD)
    if premier:
        p.block(553, 74, 1115, 207, BLACK)
        p.type("VISION", 820, 113, 57, "#f3e0b9")
        p.type("P R E M I E R", 816, 165, 36, "#f3d287", limit=264)
        p.type("2393", 802, 273, 107, BLACK)
    else:
        p.type("Kodak", 813, 111, 44, "#ad2521")
        p.type("VISION", 817, 168, 53, "#80302a")
        p.type("2383", 803, 261, 114, BLACK)
    p.type("COLOR PRINT FILM", 809, 333, 29, BLACK, limit=270)
    p.type("35mm    /    ECP-2E", 804, 396, 27, BLACK, limit=265)
    p.bars(1005, 238, 384, BLACK)
    return GOLD


def digital_simulation_print(p, negative):
    primary = "#134b48" if negative else "#29364c"
    light = "#f0dfbd" if negative else "#c3ced2"
    p.block(0, 0, 1535, 511, primary)
    p.block(643, 225, 1055, 353, light)
    p.block(643, 213, 1055, 224, "#b54234" if negative else "#65889c")
    p.type("FUJIFILM", 815, 106, 38, light)
    p.type("CLASSIC", 815, 162, 75, light, limit=280)
    if negative:
        p.type("NEG.", 815, 286, 106, primary)
    else:
        p.type("CHROME", 818, 286, 79, primary, limit=279)
    p.type("FILM SIMULATION", 817, 396, 26, light, limit=267)
    return light


def ricoh_effect_print(p, negative):
    body, accent = ("#263d4b", "#8eb6c6") if negative else ("#5b282c", "#e49076")
    p.block(0, 0, 1535, 511, body)
    p.block(643, 213, 1055, 225, accent)
    p.block(643, 226, 1055, 345, "#e8dfcd")
    p.type("RICOH", 821, 110, 54, "#eee9e3")
    p.type("GR  /  2013", 820, 166, 34, "#eee9e3")
    p.type("NEGATIVE" if negative else "POSITIVE", 813, 286, 75, body)
    p.type("FILM EFFECT", 815, 394, 32, "#eee9e3")
    return accent


def ricoh_cinema_print(p, green):
    body, accent = ("#2b463b", "#9caf91") if green else ("#655431", "#e9c77a")
    light = "#f3eddd"
    p.block(0, 0, 1535, 511, body)
    p.block(644, 220, 1053, 329, accent)
    p.type("RICOH  /  GR IV", 819, 115, 42, light)
    p.type("CINEMA", 815, 171, 63, light)
    p.type("GREEN" if green else "YELLOW", 814, 274, 77, body)
    p.type("FILM EFFECT", 815, 394, 30, light)
    return accent


def lomo_print(p):
    p.block(0, 0, 1535, 511, "#7a929d")
    p.block(0, 158, 1535, 511, "#47975e")
    p.block(0, 216, 1535, 316, "#207952")
    p.block(0, 410, 1535, 511, "#3b8454")
    p.block(626, 88, 977, 128, "#b42c23")
    p.type("Lomography", 800, 107, 37, font="Arial Bold Italic")
    for index, (letter, ink) in enumerate(zip("COLOR", ("#e75756", "#d8a62d", "#23a19c", "#637fc5", "#a774a6"))):
        x = 663 + index * 54
        p.block(x, 165, x + 49, 207, ink)
        p.type(letter, x + 24, 185, 41)
    p.type("N E G A T I V E", 790, 246, 46, limit=265, font="Arial")
    p.type("35mm   /   36 EXP.", 785, 280, 25)
    p.type("800", 751, 346, 109, limit=181, font="Arial")
    p.bars(1057, 278, 406, "#d6d8bc")
    return "#427c4f"


def tri_x_print(p):
    p.block(0, 0, 1535, 511, "#b0b0b0")
    p.block(554, 48, 1061, 111, "#e6e6e6")
    p.block(554, 112, 1061, 220, "#242424")
    p.block(1015, 221, 1078, 446, "#e6e6e6")
    ink = "#191919"
    p.type("KODAK PROFESSIONAL", 802, 80, 29, ink, limit=320)
    p.type("TRI-X 400", 813, 164, 71, "#f0f0f0", limit=342)
    p.type("400TX", 799, 268, 81, ink, limit=310)
    p.type("BLACK & WHITE", 800, 330, 36, ink)
    p.type("NEGATIVE FILM", 800, 369, 32, ink)
    p.type("135-36  /  B&W", 798, 422, 30, ink)
    p.bars(1021, 241, 401, ink)
    return "#aeaeae"


def hp5_print(p):
    """IIIx 新增：Ilford HP5 Plus 400。白底黑字大 HP5，黑条 PLUS，红色小块写 400"""
    p.block(0, 0, 1535, 511, "#ececea")
    p.block(552, 70, 1110, 150, BLACK)
    p.type("ILFORD", 830, 110, 56, WHITE, limit=320)
    p.type("HP5", 905, 270, 150, BLACK, vertical=True, limit=300)    # 竖排字从右往左读
    p.block(725, 175, 795, 360, BLACK)
    p.type("PLUS", 760, 268, 52, WHITE, vertical=True)
    p.block(625, 175, 680, 250, "#d6312a")
    p.type("400", 652, 212, 30, WHITE, vertical=True)
    p.type("BLACK & WHITE FILM", 830, 405, 28, BLACK, limit=330)
    p.bars(1040, 280, 390, BLACK)
    return "#ececea"


def tmax_print(p):
    """IIIx 新增：Kodak Professional T-MAX 400。黑底金条，白色大 T-MAX，金色 TMY"""
    p.block(0, 0, 1535, 511, BLACK)
    p.block(552, 70, 1110, 120, GOLD)
    p.type("Kodak Professional", 830, 96, 30, BLACK, limit=330)
    p.type("T-MAX", 905, 250, 104, WHITE, vertical=True, limit=310)
    p.type("400", 785, 250, 104, GOLD, vertical=True)
    p.type("TMY", 680, 200, 44, GOLD, vertical=True)
    p.type("BLACK & WHITE NEGATIVE FILM", 830, 420, 24, WHITE, limit=360)
    p.bars(1043, 260, 391, WHITE)
    return BLACK


def acros_print(p):
    """IIIx 新增：Fujifilm Neopan 100 ACROS II。深灰底白窗，绿色 FUJIFILM，大字 ACROS II"""
    dark = "#2c2e30"
    p.block(0, 0, 1535, 511, dark)
    p.block(552, 70, 1110, 140, WHITE)
    p.type("FUJIFILM", 830, 105, 50, GREEN, limit=300)
    p.type("NEOPAN 100", 955, 280, 40, WHITE, vertical=True)
    p.type("ACROS II", 835, 270, 110, WHITE, vertical=True, limit=330)
    p.type("BLACK & WHITE FILM  ISO 100", 710, 270, 24, "#c9cccf", vertical=True, limit=300)
    p.bars(1040, 300, 420, WHITE)
    return dark


def c200_print(p):
    """IIIx 新增：Fujicolor C200。绿底，大白窗里绿色 C200，FUJICOLOR"""
    p.block(0, 0, 1535, 511, GREEN)
    p.block(533, 44, 657, 446, WHITE)
    p.type("DX", 617, 287, 30, GREEN, limit=52)
    p.block(672, 70, 1000, 360, WHITE)
    p.type("FUJICOLOR", 945, 215, 48, GREEN, vertical=True, limit=300)
    p.type("C200", 835, 215, 120, GREEN, vertical=True, limit=300)
    p.type("FOR COLOR PRINTS", 718, 215, 24, BLACK, vertical=True)
    p.type("FUJIFILM", 830, 410, 40)
    p.bars(1030, 150, 330, WHITE)
    return GREEN


def draw_stock(image, model, print_mask=None):
    sleeve = SleevePrint(image, print_mask)
    speed = model.rsplit(" ", 1)[-1]
    match model:
        case "理光正片" | "理光负片":
            return ricoh_effect_print(sleeve, model == "理光负片")
        case "电影黄" | "电影绿":
            return ricoh_cinema_print(sleeve, model == "电影绿")
        case "UltraMax 400" | "Gold 200" | "ColorPlus 200":
            return kodak_print(sleeve, model, speed)
        case "Ektar 100":
            return ektar_print(sleeve)
        case "Portra 160" | "Portra 400" | "Portra 800":
            return kodak_professional(sleeve, model, speed)
        case "Superia 400" | "Superia 800" | "Pro 400H" | "Provia 100F" | "Velvia 50" | "Astia 100":
            return fuji_print(sleeve, model)
        case "Kodachrome 64":
            return kodachrome_print(sleeve)
        case "Vista 200":
            return vista_print(sleeve)
        case "CineStill 800T":
            return cinestill_print(sleeve)
        case "Vision3 250D" | "Vision3 5219" | "Eterna 250D":
            return motion_print(sleeve, model)
        case "Kodak 2383" | "Kodak 2393":
            return cinema_print_stock(sleeve, model == "Kodak 2393")
        case "Classic Neg NC" | "Classic Chrome CC":
            return digital_simulation_print(sleeve, model == "Classic Neg NC")
        case "Ektachrome E100":
            return ektachrome_print(sleeve)
        case "Lomo 800":
            return lomo_print(sleeve)
        case "Kodak TRI-X 400":
            return tri_x_print(sleeve)
        case "Ilford HP5 Plus 400":
            return hp5_print(sleeve)
        case "Kodak T-MAX 400":
            return tmax_print(sleeve)
        case "Fuji Acros 100 II":
            return acros_print(sleeve)
        case "Fujicolor C200":
            return c200_print(sleeve)
    raise ValueError(f"No sleeve artwork for {model}")

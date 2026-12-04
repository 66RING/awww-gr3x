"""Render original film canisters for the offline preview. Requires Blender and Pillow."""
from pathlib import Path
import json
import math
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
BLENDER = Path("/Applications/Blender.app/Contents/MacOS/Blender")
FONTS = Path("/System/Library/Fonts/Supplemental")
LABELS = {
    "0": ("EKTAR", "100", "#dc987d", "#6a2327"),
    "1": ("GOLD", "200", "#e9c16c", "#85602e"),
    "2": ("PRO 400H", "400", "#a7baaa", "#315c50"),
    "3": ("PORTRA", "400", "#dfc0a3", "#8b4e47"),
    "4": ("VISION3", "250D", "#a7b8c9", "#35496c"),
    "35": ("UMAX", "400", "#bdaab1", "#485265"),
    "36": ("UMAX W", "400", "#c7ae91", "#655050"),
    "1000": ("NIGHT LAB", "800", "#b5aec9", "#704537"),
    "neutral": ("35 MM", "", "#908b82", "#393a3b"),
}
CARTRIDGES = {
    "gold": ("#f3be22", "#201b17"),
    "green": ("#209b47", "#f5f0d8"),
    "blue": ("#446fbe", "#f5f0d8"),
    "red": ("#bd4333", "#f5f0d8"),
    "plum": ("#9b4380", "#f5f0d8"),
    "gray": ("#b0b0b0", "#191919"),
}
CARTRIDGE_LABEL_TOP = 29
CARTRIDGE_LABEL_BOTTOM = 480
CARTRIDGE_TOP_INK = "#252421"
CARTRIDGE_BOTTOM_INK = "#272623"
CARTRIDGE_TEXTURE_WIDTH = 1536
CARTRIDGE_LAYOUT_HEIGHT = 512
NAMED_SLEEVE_RADIUS = .486
NAMED_SLEEVE_BOTTOM = .062
NAMED_SLEEVE_TOP = 1.603
# Match the unwrapped cylinder's physical aspect ratio so the print's pixels
# are square on the sleeve, even though the barrel is tall and narrow.
NAMED_TEXTURE_HEIGHT = round(CARTRIDGE_TEXTURE_WIDTH * (NAMED_SLEEVE_TOP - NAMED_SLEEVE_BOTTOM)
                             / (math.tau * NAMED_SLEEVE_RADIUS))


def label_texture(path, name, speed, paper, ink):
    from PIL import Image, ImageDraw, ImageFont

    image = Image.new("RGB", (1536, 512), paper)
    draw = ImageDraw.Draw(image)
    bold = lambda size: ImageFont.truetype(str(FONTS / "DIN Condensed Bold.ttf"), size)
    draw.rectangle((0, 0, 1536, 37), fill=ink)
    draw.rectangle((0, 317, 1536, 512), fill=ink)
    draw.rectangle((0, 323, 1536, 327), fill=paper)
    draw.text((620, 85), name, font=bold(72), fill="#272320")
    draw.text((613, 156), speed or "FILM", font=bold(150), fill="#272320")
    draw.text((620, 358), "35 MM", font=bold(39), fill="#fff0dc")
    for idx, width in enumerate((3, 6, 2, 4, 8, 4, 2, 7, 4, 2, 6, 2)):
        x = 891 + idx * 12
        draw.rectangle((x, 365, x + width, 448), fill="#eddcca")
    for x in (210, 1110):
        draw.text((x, 365), "135  /  36 EXP", font=bold(40), fill=paper)
        draw.line((x, 417, x + 200, 417), fill=paper, width=2)
    image.save(path)


def add_brand_trim(image, paper, label_top, label_bottom, print_mask=None, *, neutral=False):
    from PIL import Image, ImageColor, ImageDraw

    origin = 638
    width = image.width // 12
    with Image.open(HERE / "awww-wordmark.png") as source:
        height = round(source.height * width / source.width)
        mask = source.resize((width, height), Image.Resampling.LANCZOS)
    top = label_top - 1
    bottom = label_bottom - height + 1
    tile = Image.new("RGB", mask.size, "#000000")
    trim_base = paper if max(ImageColor.getrgb(paper)) > 105 else "#80766b"
    # The AWWW bands sit between the outer edge rings and the inner black rings.
    image.paste(CARTRIDGE_TOP_INK, (0, 0, image.width, top))
    image.paste(CARTRIDGE_BOTTOM_INK, (0, bottom + height, image.width, image.height))
    for y in (top, bottom):
        image.paste(trim_base, (0, y, image.width, y + height))
        for x in range(origin % width - width, image.width, width):
            image.paste(tile, (x, y), mask)
    upper_start = top + height - 1
    lower_end = bottom + 1
    lower_thickness = image.height - label_bottom
    image.paste(CARTRIDGE_TOP_INK, (0, upper_start, image.width, upper_start + label_top))
    image.paste(CARTRIDGE_BOTTOM_INK, (0, lower_end - lower_thickness, image.width, lower_end))
    with Image.open(HERE / "awww-trim-accent.png") as source:
        alpha = source.getchannel("A")
        glyph = alpha.crop(alpha.getbbox())
        accent_width = round(glyph.width * height / glyph.height)
        glyph = glyph.resize((accent_width, height), Image.Resampling.LANCZOS)
    r, g, b = ImageColor.getrgb(trim_base)
    accent = "#9c3609" if r > 170 and g > 110 and b < 90 else "#ffcb90"
    image.paste(Image.new("RGB", glyph.size, "#dedede" if neutral else accent), (origin, bottom), glyph)
    if print_mask is not None:
        bands = ImageDraw.Draw(print_mask)
        bands.rectangle((0, top, image.width-1, upper_start), fill=255)
        bands.rectangle((0, lower_end, image.width-1, bottom+height-1), fill=255)


def cartridge_texture(path, paper, ink, name=None, mask_path=None, *, neutral=False):
    from PIL import Image, ImageDraw, ImageFont

    if name is not None:
        from cartridge_print import draw_stock

        image = Image.new("RGB", (CARTRIDGE_TEXTURE_WIDTH, NAMED_TEXTURE_HEIGHT))
        print_mask = Image.new("L", image.size) if mask_path is not None else None
        trim = draw_stock(image, name, print_mask)
        y = lambda position: round(position * NAMED_TEXTURE_HEIGHT / CARTRIDGE_LAYOUT_HEIGHT)
        add_brand_trim(image, trim, y(CARTRIDGE_LABEL_TOP), y(CARTRIDGE_LABEL_BOTTOM), print_mask, neutral=neutral)
        image.save(path)
        if print_mask is not None:
            print_mask.save(mask_path)
        return

    image = Image.new("RGB", (CARTRIDGE_TEXTURE_WIDTH, CARTRIDGE_LAYOUT_HEIGHT), paper)
    draw = ImageDraw.Draw(image)
    font = FONTS / "DIN Condensed Bold.ttf"
    large = ImageFont.truetype(str(font), 134)
    small = ImageFont.truetype(str(font), 42)
    draw.rectangle((0, 0, image.width - 1, CARTRIDGE_LABEL_TOP - 1), fill=CARTRIDGE_TOP_INK)
    draw.rectangle((0, CARTRIDGE_LABEL_BOTTOM, image.width - 1, image.height - 1), fill=CARTRIDGE_BOTTOM_INK)
    draw.text((615, 79), "COLOR", font=large, fill=ink)
    draw.text((621, 220), "NEGATIVE FILM", font=small, fill=ink)
    draw.line((620, 300, 936, 300), width=3, fill=ink)
    draw.text((621, 330), "135   /   35mm", font=small, fill=ink)
    draw.rectangle((985, 49, 1197, 454), fill="#e9dfbf")
    for x in range(1021, 1173, 15):
        draw.rectangle((x, 236, x + 6, 358), fill="#38332a")
    draw.text((1011, 375), "135", font=small, fill="#38332a")
    image.save(path)


def slot_strip_texture(path, name):
    from PIL import Image, ImageDraw, ImageFont

    strip = Image.new("RGB", (240, 1600), "#1c1d1d")
    models = {"理光正片": "POS", "理光负片": "NEG", "电影黄": "CINE Y", "电影绿": "CINE G",
              "Kodak TRI-X 400": "400TX", "Ilford HP5 Plus 400": "HP5+", "Kodak T-MAX 400": "TMY",
              "Fuji Acros 100 II": "ACROS", "Fujicolor C200": "C200"}
    model = models.get(name, name.rsplit(" ", 1)[-1].upper())
    font = ImageFont.truetype(str(FONTS / "DIN Condensed Bold.ttf"), 268)
    left, top, right, bottom = font.getbbox(model)
    lettering = Image.new("RGBA", (right - left, bottom - top))
    ImageDraw.Draw(lettering).text((-left, -top), model, font=font, fill="#efefeb")
    lettering = lettering.transpose(Image.Transpose.ROTATE_270)
    lettering.thumbnail((197, 510), Image.Resampling.LANCZOS)
    strip.paste(lettering, ((strip.width - lettering.width) // 2, 105), lettering)

    with Image.open(HERE / "awww-play-lockup.png") as source:
        lockup = source.transpose(Image.Transpose.ROTATE_270)
        lockup.thumbnail((180, 735), Image.Resampling.LANCZOS)
    strip.paste(lockup, ((strip.width - lockup.width) // 2, 790), lockup)
    strip.save(path)


def slotted_sleeve(angle, material, channel_material):
    """Keep the barrel cylindrical, with a recessed opening for the film."""
    import bpy

    radius = NAMED_SLEEVE_RADIUS
    bottom, top = NAMED_SLEEVE_BOTTOM, NAMED_SLEEVE_TOP
    slot_edge = .025
    angles = (i * math.tau / 128 for i in range(128))
    wall = tuple((offset, radius) for offset in angles if slot_edge < offset < math.tau - slot_edge)
    columns = ((slot_edge, .453), (slot_edge, radius), *wall,
               (math.tau - slot_edge, radius), (math.tau - slot_edge, .453))
    vertices = [(r * math.cos(angle + offset), r * math.sin(angle + offset), z)
                for z in (bottom, top) for offset, r in columns]
    count = len(columns)
    faces = [(i, (i + 1) % count, (i + 1) % count + count, i + count) for i in range(count)]
    mesh = bpy.data.meshes.new("Sleeve with recessed outlet")
    mesh.from_pydata(vertices, [], faces)
    mesh.update()
    uv = mesh.uv_layers.new()
    for face in mesh.polygons:
        # Keep the fold and channel shaded separately from the round barrel.
        face.use_smooth = 0 < face.index < count - 2
        for index in face.loop_indices:
            row, column = divmod(mesh.loops[index].vertex_index, count)
            delta = columns[column][0]
            if face.index == count - 1 and column == 0:
                delta += math.tau
            uv.data[index].uv = (.5 + (delta - 1.27) / math.tau, row)

    body = bpy.data.objects.new("Paper label", mesh)
    bpy.context.collection.objects.link(body)
    mesh.materials.append(material)
    mesh.materials.append(channel_material)
    for polygon in (mesh.polygons[0], mesh.polygons[-2], mesh.polygons[-1]):
        polygon.material_index = 1


def hoop_mounted_outlet(angle, plate_material, channel_material):
    """Fit a straight printed face over the upper and lower rim seats."""
    import bpy

    def vertex(outward, across, z):
        return (outward * math.cos(angle) - across * math.sin(angle),
                outward * math.sin(angle) + across * math.cos(angle), z)

    # Start at the film-side edge and end over the rolled hoops.
    section = ((.557, .059), (.538, .097), (.510, .137), (.480, .178), (.462, .215))
    rows = ((.028, .012), (.038, 0), (1.636, 0), (1.646, .012))
    width = len(section)
    vertices = []
    for z, inset in rows:
        for index, (outward, across) in enumerate(section):
            if index in (0, width - 1):
                center_outward, center_across = section[width // 2]
                outward += inset * (center_outward - outward)
                across += inset * (center_across - across)
            vertices.append(vertex(outward, across, z))
    faces = []
    for row in range(len(rows) - 1):
        for column in range(width - 1):
            i = row * width + column
            faces.append((i, i + 1, i + 1 + width, i + width))
    mesh = bpy.data.meshes.new("Straight printed outlet")
    mesh.from_pydata(vertices, [], faces)
    mesh.update()
    uv = mesh.uv_layers.new()
    for face in mesh.polygons:
        face.use_smooth = True
        for index in face.loop_indices:
            row, column = divmod(mesh.loops[index].vertex_index, width)
            uv.data[index].uv = (column / (width - 1), (rows[row][0] - .100) / 1.490)
    plate = bpy.data.objects.new("Hoop-mounted printed outlet", mesh)
    bpy.context.collection.objects.link(plate)
    mesh.materials.append(plate_material)
    shell = plate.modifiers.new("Stamped plate thickness", "SOLIDIFY")
    shell.thickness = .006

    # The two seats contact the rolled hoops behind the face; the span between
    # them has clearance all the way along the paper label.
    pad_vertices = []
    pad_faces = []
    for low, high in ((.036, .054), (1.622, 1.641)):
        start = len(pad_vertices)
        for z in (low, high):
            for r, offset in ((.501, .393), (.510, .393), (.509, .430), (.501, .430)):
                pad_vertices.append(vertex(r * math.cos(offset), r * math.sin(offset), z))
        pad_faces.extend(tuple(start + i for i in indices) for indices in
                         ((3, 2, 1, 0), (4, 5, 6, 7), (0, 1, 5, 4), (1, 2, 6, 5),
                          (2, 3, 7, 6), (3, 0, 4, 7)))
    seats = bpy.data.meshes.new("Upper and lower outlet seats")
    seats.from_pydata(pad_vertices, [], pad_faces)
    seats.update()
    mounts = bpy.data.objects.new("Outlet hoop seats", seats)
    bpy.context.collection.objects.link(mounts)
    seats.materials.append(channel_material)

    nodes = plate_material.node_tree.nodes
    lip_print = nodes.new("ShaderNodeTexImage")
    lip_print.extension = "EXTEND"
    plate_material.node_tree.links.new(lip_print.outputs["Color"], nodes["Principled BSDF"].inputs["Base Color"])
    return lip_print


def render(directory, variant):
    import bpy
    from mathutils import Vector

    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete(use_global=False)
    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    scene.cycles.samples = 32
    scene.cycles.use_denoising = True
    print_masks = variant == "print-masks"
    detailed = variant in ("named-cartridges", "roll-canisters", "print-masks")
    cartridges = variant != "reels"
    scene.render.resolution_x = 920 if detailed else 420
    scene.render.resolution_y = 774 if detailed else 520
    scene.render.resolution_percentage = 80 if variant == "roll-canisters" else 100
    scene.render.film_transparent = True
    scene.render.image_settings.file_format = "PNG"
    scene.render.image_settings.color_mode = "RGBA"
    scene.view_settings.view_transform = "Standard" if cartridges and not detailed else "AgX"
    scene.world.use_nodes = True
    scene.world.node_tree.nodes["Background"].inputs["Color"].default_value = (.28, .29, .32, 1)
    scene.world.node_tree.nodes["Background"].inputs["Strength"].default_value = .12 if detailed else .4

    def material(name, color, metallic, roughness):
        result = bpy.data.materials.new(name)
        result.use_nodes = True
        bsdf = result.node_tree.nodes["Principled BSDF"]
        bsdf.inputs["Base Color"].default_value = (*color, 1)
        bsdf.inputs["Metallic"].default_value = metallic
        bsdf.inputs["Roughness"].default_value = roughness
        return result

    cap = material("Brushed steel", (.42, .43, .45), .82, .24)
    dark = (material("Black plastic spool", (.009, .010, .012), .04, .43) if detailed
            else material("Spool", (.047, .048, .054), .12, .34))
    if detailed:
        dark.node_tree.nodes["Principled BSDF"].inputs["Specular IOR Level"].default_value = .16
    sleeve = material("Printed sleeve", (.7, .62, .52), .15, .38)
    nodes = sleeve.node_tree.nodes
    links = sleeve.node_tree.links
    paper_shader = nodes["Principled BSDF"]
    if cartridges:
        paper_shader.inputs["Metallic"].default_value = 0
        paper_shader.inputs["Roughness"].default_value = .52 if detailed else .78
        paper_shader.inputs["Specular IOR Level"].default_value = .22 if detailed else .08
    print_texture = nodes.new("ShaderNodeTexImage")
    links.new(print_texture.outputs["Color"], paper_shader.inputs["Base Color"])
    noise = nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value = 125
    bump = nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = .035 if cartridges else .3
    bump.inputs["Distance"].default_value = .012
    links.new(noise.outputs["Fac"], bump.inputs["Height"])
    links.new(bump.outputs["Normal"], paper_shader.inputs["Normal"])

    def turn_part(name, profile, mat, unwrap=False):
        count = 128
        start = math.atan2(-7.0, 3.5) - math.pi
        verts = [(r * math.cos(start + 2 * math.pi * j / count),
                  r * math.sin(start + 2 * math.pi * j / count), z)
                 for r, z in profile for j in range(count)]
        faces = []
        for row in range(len(profile) - 1):
            for j in range(count):
                next_j = (j + 1) % count
                faces.append((row * count + j, row * count + next_j,
                              (row + 1) * count + next_j, (row + 1) * count + j))
        mesh = bpy.data.meshes.new(name)
        mesh.from_pydata(verts, [], faces)
        mesh.update()
        obj = bpy.data.objects.new(name, mesh)
        bpy.context.collection.objects.link(obj)
        mesh.materials.append(mat)
        if unwrap:
            uv = mesh.uv_layers.new()
            for j, face in enumerate(mesh.polygons):
                for i, point in zip(face.loop_indices, ((j / count, 0), ((j + 1) / count, 0),
                                                       ((j + 1) / count, 1), (j / count, 1))):
                    uv.data[i].uv = point
        for face in mesh.polygons:
            face.use_smooth = True
        return obj

    camera_position = Vector((3.5, -7, 2.99))
    target = Vector((0, 0, .91 if detailed else .88))
    if detailed:
        bottom_rim = turn_part("Rolled lower rim", [
            (.001, .006), (.463, .006), (.492, .012), (.502, .024), (.505, .056),
            (.498, .069), (.485, .076), (.456, .076),
        ], cap)
        lid = turn_part("Stamped top cap", [
            (.467, 1.592), (.485, 1.592), (.501, 1.605), (.506, 1.629), (.504, 1.655),
            (.496, 1.669), (.483, 1.671), (.473, 1.662), (.469, 1.639), (.459, 1.631),
            (.412, 1.625), (.343, 1.622), (.286, 1.625), (.256, 1.633),
            (.234, 1.647), (.207, 1.647), (.196, 1.635), (.001, 1.635),
        ], cap)
        turn_part("Hollow black spool hub", [
            (.205, 1.630), (.226, 1.639), (.224, 1.658), (.201, 1.669),
            (.193, 1.681), (.193, 1.811), (.187, 1.823), (.158, 1.823),
            (.150, 1.815), (.150, 1.681), (.138, 1.664), (.001, 1.664),
        ], dark)

        angle = math.atan2(camera_position.y, camera_position.x) - 1.27
        radial = Vector((math.cos(angle), math.sin(angle), 0))
        channel_material = material("Outlet channel", (.012, .011, .010), .04, .52)
        plate_material = material("Printed outlet face", (.014, .015, .015), 0, .51)
        slotted_sleeve(angle, sleeve, channel_material)
        strip_texture = hoop_mounted_outlet(angle, plate_material, channel_material)

        # Start with a flat perforated ribbon, then bend the whole strip out of the felt slot.
        film_width = 1.30
        film_length = 1.07
        millimeter = film_width / 35
        pitch = 4.75 * millimeter
        hole_width = 1.98 * millimeter
        hole_height = 2.79 * millimeter
        hole_inset = .065
        corner = .011
        hole_centers = tuple(.087 + index * pitch for index in range(6))
        upper_holes = tuple((center - hole_width / 2, center + hole_width / 2)
                            for center in hole_centers)
        lower_holes = upper_holes[:2]
        notch_start, notch_run, notch_rise = .313, .315, .565
        lower_tip_run = .039
        columns = sorted({*(film_length * index / 240 for index in range(241)),
                          *(film_length - lower_tip_run * index / 32 for index in range(33)),
                          *(edge for start, end in upper_holes
                            for edge in (start, start + corner / 3, start + 2 * corner / 3,
                                         start + corner, end - corner, end - 2 * corner / 3,
                                         end - corner / 3, end))})

        front = Vector((camera_position.x, camera_position.y, 0)).normalized()
        outward = Vector((front.y, -front.x, 0))
        upright = Vector((0, 0, 1))
        root = .476 * radial + .84 * upright
        heading_at_slot = math.atan2(radial.dot(front), radial.dot(outward))
        curvature = -1.10 / film_length

        def film_pose(s):
            fraction = s / film_length
            angle = heading_at_slot + curvature * s
            lateral = outward * ((math.sin(angle) - math.sin(heading_at_slot)) / curvature)
            depth = front * ((math.cos(heading_at_slot) - math.cos(angle)) / curvature)
            center = root + lateral + depth + .065 * fraction * fraction * upright
            across = -outward * math.sin(angle) + front * math.cos(angle)
            twist = -.15 * fraction * fraction
            curled_axis = upright * math.cos(twist) + across * math.sin(twist)
            tip = min(1, max(0, (fraction - .76) / .24))
            alignment = tip * tip * (3 - 2 * tip)
            axis = curled_axis.lerp(upright, alignment).normalized()
            # Hold the upper edge in place as the cut becomes parallel to the barrel.
            center += (curled_axis - axis) * (film_width / 2)
            return center, axis

        golden_ratio = (1 + math.sqrt(5)) / 2
        spiral_rate = -2 * math.log(golden_ratio) / math.pi

        def golden_arc(angle):
            sine, cosine = math.sin(angle), math.cos(angle)
            radius = math.exp(spiral_rate * angle)
            return (radius * (spiral_rate * cosine + sine) - spiral_rate,
                    radius * (spiral_rate * sine - cosine) + 1)

        def spiral_rise(run, width, sweep):
            if run <= 0:
                return 0
            end_x, end_z = golden_arc(sweep)
            scale = width / end_x
            if run >= width:
                return scale * end_z
            target_x = run / scale
            low, high = 0, sweep
            for _ in range(24):
                angle = (low + high) / 2
                if golden_arc(angle)[0] < target_x:
                    low = angle
                else:
                    high = angle
            return scale * golden_arc((low + high) / 2)[1]

        notch_sweep = math.radians(72)
        notch_slope = math.tan(notch_sweep)
        arc_x, arc_z = golden_arc(notch_sweep)
        arc_slope = arc_z / arc_x
        # Two tangent-matched arcs round the ends of the steep section of the notch.
        notch_corner_run = (notch_run * notch_slope - notch_rise) / (2 * (notch_slope - arc_slope))

        def notch_height(s):
            run = s - notch_start
            if run <= notch_corner_run:
                return spiral_rise(run, notch_corner_run, notch_sweep)
            if run >= notch_run - notch_corner_run:
                return notch_rise - spiral_rise(notch_run - run, notch_corner_run, notch_sweep)
            return arc_slope * notch_corner_run + notch_slope * (run - notch_corner_run)

        def film_edges(s):
            near_tip = max(0, s - (film_length - .028))
            upper_rounding = .028 - math.sqrt(max(0, .028 ** 2 - near_tip ** 2))
            lower_rounding = spiral_rise(s - (film_length - lower_tip_run), lower_tip_run, math.pi / 2)
            return (film_width / 2 - upper_rounding,
                    -film_width / 2 + notch_height(s) + lower_rounding)

        def perforation_band(s, edge, holes, inward):
            rounding = 0
            for start, end in holes:
                if start <= s <= end:
                    margin = min(corner, s - start, end - s)
                    rounding = corner - math.sqrt(max(0, corner ** 2 - (corner - margin) ** 2))
                    # The upper edge and both perforated parts of the lower edge are flat
                    # before the ribbon is curved. Keep the cutouts rectangular in that plane.
                    edge = math.copysign(film_width / 2, edge)
                    break
            outer = edge + inward * (hole_inset + rounding)
            inner = edge + inward * (hole_inset + hole_height - rounding)
            return min(outer, inner), max(outer, inner)

        vertices, faces, normals = [], [], []
        for s in columns:
            top, bottom = film_edges(s)
            rows = (bottom, *perforation_band(s, bottom, lower_holes, 1),
                    *perforation_band(s, top, upper_holes, -1), top)
            center, axis = film_pose(s)
            before_center, before_axis = film_pose(s - .0001)
            after_center, after_axis = film_pose(s + .0001)
            for z in rows:
                vertices.append(center + axis * z)
                tangent = after_center - before_center + z * (after_axis - before_axis)
                normals.append(axis.cross(tangent).normalized())
        for i, (left, right) in enumerate(zip(columns, columns[1:])):
            middle = (left + right) / 2
            upper_punch = any(start < middle < end for start, end in upper_holes)
            lower_punch = any(start < middle < end for start, end in lower_holes)
            for row in range(5):
                if (row == 3 and upper_punch) or (row == 1 and lower_punch):
                    continue
                at = i * 6 + row
                faces.append((at, at + 1, at + 7, at + 6))
        mesh = bpy.data.meshes.new("Perforated 35 mm film")
        mesh.from_pydata(vertices, [], faces)
        mesh.update()
        for polygon in mesh.polygons:
            polygon.use_smooth = True
        mesh.normals_split_custom_set_from_vertices(normals)
        uv = mesh.uv_layers.new()
        for loop in mesh.loops:
            uv.data[loop.index].uv = (columns[loop.vertex_index // 6] / film_length, 0)
        film = bpy.data.objects.new("Curved 35 mm film leader", mesh)
        bpy.context.collection.objects.link(film)
        film.hide_render = variant == "roll-canisters"

        film_base = bpy.data.materials.new("Amber film base")
        film_base.use_nodes = True
        film_nodes = film_base.node_tree.nodes
        film_links = film_base.node_tree.links
        film_nodes.clear()
        coordinates = film_nodes.new("ShaderNodeTexCoord")
        axis = film_nodes.new("ShaderNodeSeparateXYZ")
        ramp = film_nodes.new("ShaderNodeValToRGB")
        ramp.color_ramp.interpolation = "B_SPLINE"
        stops = ramp.color_ramp.elements
        stops[0].color = (.031, .016, .010, 1)
        stops[1].color = (.036, .019, .012, 1)
        stops.new(.30).color = (.044, .023, .015, 1)
        stops.new(.64).color = (.058, .030, .020, 1)
        acetate = film_nodes.new("ShaderNodeBsdfPrincipled")
        acetate.inputs["Roughness"].default_value = .26
        acetate.inputs["IOR"].default_value = 1.47
        acetate.inputs["Specular IOR Level"].default_value = .35
        acetate.inputs["Coat Weight"].default_value = .07
        acetate.inputs["Coat Roughness"].default_value = .28
        acetate.inputs["Emission Strength"].default_value = .13
        see_through = film_nodes.new("ShaderNodeBsdfTransparent")
        see_through.inputs["Color"].default_value = (.89, .73, .57, 1)
        transmission = film_nodes.new("ShaderNodeMapRange")
        transmission.interpolation_type = "SMOOTHERSTEP"
        transmission.inputs["To Min"].default_value = .12
        transmission.inputs["To Max"].default_value = .31
        surface = film_nodes.new("ShaderNodeMixShader")
        output = film_nodes.new("ShaderNodeOutputMaterial")
        film_links.new(coordinates.outputs["UV"], axis.inputs[0])
        film_links.new(axis.outputs["X"], ramp.inputs["Fac"])
        film_links.new(ramp.outputs["Color"], acetate.inputs["Base Color"])
        film_links.new(ramp.outputs["Color"], acetate.inputs["Emission Color"])
        film_links.new(axis.outputs["X"], transmission.inputs["Value"])
        film_links.new(transmission.outputs["Result"], surface.inputs[0])
        film_links.new(acetate.outputs["BSDF"], surface.inputs[1])
        film_links.new(see_through.outputs["BSDF"], surface.inputs[2])
        film_links.new(surface.outputs["Shader"], output.inputs["Surface"])
        film.data.materials.append(film_base)
    else:
        turn_part("Paper label", [(.591, .132), (.591, 1.498)], sleeve, unwrap=True)
        turn_part("Bottom steel rim", [(.001, .009), (.565, .009), (.61, .021), (.625, .043),
                                       (.628, .102), (.61, .132), (.595, .144), (.542, .144)], cap)
        turn_part("Steel lid", [(.55, 1.474), (.595, 1.474), (.62, 1.49), (.627, 1.514),
                               (.629, 1.562), (.615, 1.58), (.592, 1.592), (.437, 1.592),
                               (.42, 1.576), (.30, 1.576), (.284, 1.594), (.001, 1.594)], cap)
        turn_part("Spool hub", [(.283, 1.575), (.282, 1.639), (.262, 1.655), (.251, 1.735),
                               (.225, 1.763), (.199, 1.766), (.176, 1.745), (.176, 1.675),
                               (.16, 1.659), (.001, 1.659)], dark)

    bpy.ops.object.camera_add(location=camera_position)
    camera = bpy.context.object
    camera.rotation_euler = (target - camera.location).to_track_quat("-Z", "Y").to_euler()
    camera.data.type = "ORTHO"
    if detailed:
        # Preserve the canister scale while allowing the raised tip to extend above it.
        camera.data.ortho_scale = 2.13 * scene.render.resolution_x / 694
        camera.data.shift_x = -.245
    else:
        camera.data.ortho_scale = 2.13
    scene.camera = camera
    black_cap = material("Black enamel cap", (.015, .017, .019), .38, .31) if detailed else None
    brass_cap = material("Gold-tone motion picture can", (.45, .32, .17), .78, .27) if detailed else None
    silver_rim_films = {"Vision3 250D", "Eterna 250D"}
    brass_rim_films = {"Kodak 2383", "Kodak 2393", "Vision3 5219"}
    # V8（tools/render_v49_canisters.py）把含新增卷的片名表放在渲染目录里；没有时照旧用 camera-films.json
    film_list = directory / "films.json"
    film_list = film_list if film_list.exists() else HERE / "camera-films.json"
    films = json.loads(film_list.read_text()) if detailed else None

    if detailed:
        lights = [
            ("Upper-left softbox", (-2.65, -3.05, 3.62), 760, (1.85, 2.65), (1, .96, .91)),
            ("Diffused camera fill", (2.12, -3.92, 1.70), 32, (3.9, 3.0), (1, .98, .95)),
            ("Faint rear rim", (3.15, 1.80, 3.28), 24, (.8, 2.3), (.88, .94, 1)),
        ]
    else:
        lights = [
            ("Warm key", (0.4, -4.6, 4.0), 420, (3.8, 3.8), (1, .88, .75)),
            ("Cool edge", (-3.4, 1.2, 3.3), 510, (2.3, 2.3), (.74, .83, 1)),
            ("Fill", (3.0, -1.1, 1.5), 110, (2.0, 2.0), (.86, .94, 1)),
        ]
    for name, position, power, (width, height), color in lights:
        bpy.ops.object.light_add(type="AREA", location=position)
        light = bpy.context.object
        light.name = name
        light.rotation_euler = (target - light.location).to_track_quat("-Z", "Y").to_euler()
        light.data.energy = power
        if width != height:
            light.data.shape = "RECTANGLE"
            light.data.size_y = height
        light.data.size = width
        light.data.color = color

    labels = sorted(directory.glob("label-*.png"))
    if print_masks:
        # Render one existing sprite to locate the exact crop used by the
        # normal export, including the semitransparent film and outer margins.
        print_texture.image = bpy.data.images.load(str(directory / "label-0.png"))
        strip_texture.image = bpy.data.images.load(str(directory / "strip-0.png"))
        bottom_rim.data.materials[0] = lid.data.materials[0] = black_cap
        scene.render.filepath = str(directory / "crop-reference.png")
        bpy.ops.render.render(write_still=True)
        scene.view_settings.view_transform = "Raw"
        scene.cycles.samples = 8
        scene.cycles.use_denoising = False
        scene.cycles.max_bounces = 0
        emission = nodes.new("ShaderNodeEmission")
        links.new(print_texture.outputs["Color"], emission.inputs["Color"])
        links.new(emission.outputs[0], nodes["Material Output"].inputs["Surface"])
        black = material("Mask occlusion", (0, 0, 0), 0, 1)
        black_nodes = black.node_tree.nodes
        flat = black_nodes.new("ShaderNodeEmission")
        flat.inputs["Color"].default_value = (0, 0, 0, 1)
        black.node_tree.links.new(flat.outputs[0], black_nodes["Material Output"].inputs["Surface"])
        for obj in scene.objects:
            if obj.type == "MESH":
                for idx, existing in enumerate(obj.data.materials):
                    if existing != sleeve:
                        obj.data.materials[idx] = black
        for label in labels:
            key = label.stem.removeprefix("label-")
            print_texture.image = bpy.data.images.load(str(directory / f"mask-{key}.png"))
            print_texture.image.colorspace_settings.name = "Non-Color"
            scene.render.filepath = str(directory / f"{key}.png")
            bpy.ops.render.render(write_still=True)
        return

    for label in labels:
        key = label.stem.removeprefix("label-")
        if detailed:
            name = films[int(key)][0]
            if name in brass_rim_films:
                rim_material = brass_cap
            else:
                rim_material = cap if name in silver_rim_films else black_cap
            bottom_rim.data.materials[0] = rim_material
            lid.data.materials[0] = rim_material
            strip_texture.image = bpy.data.images.load(str(directory / f"strip-{key}.png"))
        print_texture.image = bpy.data.images.load(str(label))
        scene.render.filepath = str(directory / f"{key}.png")
        bpy.ops.render.render(write_still=True)


def main(variant, output=None, film_id=None):
    from PIL import Image, ImageChops, ImageOps

    with tempfile.TemporaryDirectory(prefix="gr1-reels-") as tmp:
        directory = Path(tmp)
        print_masks = variant == "print-masks"
        detailed = variant in ("named-cartridges", "roll-canisters", "print-masks")
        if detailed:
            films = json.loads((HERE / "camera-films.json").read_text())
            labels = {str(i): (*CARTRIDGES[color], name)
                      for i, (name, color, _grade) in enumerate(films)}
            grayscale = {str(i) for i, (_, palette, _) in enumerate(films) if palette == "gray"}
        else:
            labels = CARTRIDGES if variant == "cartridges" else LABELS
            grayscale = set()
        if film_id is not None:
            selected = str(film_id-1)
            assert detailed and selected in labels
            labels = {key: labels[key] for key in dict.fromkeys(("0", selected))}
        draw_label = label_texture if variant == "reels" else cartridge_texture
        for key, label in labels.items():
            if detailed:
                mask = directory / f"mask-{key}.png" if print_masks else None
                draw_label(directory / f"label-{key}.png", *label, mask_path=mask, neutral=key in grayscale)
            else:
                draw_label(directory / f"label-{key}.png", *label)
            if detailed:
                slot_strip_texture(directory / f"strip-{key}.png", label[-1])
        subprocess.run([str(BLENDER), "--background", "--factory-startup", "--threads", "6",
                        "--python", __file__, "--", variant, tmp], check=True)
        output = output if output is not None else HERE / variant
        output.mkdir(exist_ok=True)
        reference_path = directory / ("crop-reference.png" if print_masks else f"{next(iter(labels))}.png")
        with Image.open(reference_path) as reference:
            left, top, right, bottom = reference.getchannel("A").getbbox()
        frame = (left - 10, top - 10, right + 10, bottom + 10)
        for key in (labels if film_id is None else (str(film_id-1),)):
            with Image.open(directory / f"{key}.png") as image:
                if print_masks:
                    image.crop(frame).getchannel("R").save(output / f"{key}.png")
                    continue
                quality = 94 if detailed else 88
                sprite = image.crop(frame)
                if key in grayscale:
                    # Remove the warm softbox cast on neutral surfaces while
                    # retaining the shared orange side mark and film leader.
                    neutral = ImageOps.grayscale(sprite)
                    r, g, b, alpha = sprite.split()
                    spread = ImageChops.subtract(ImageChops.lighter(ImageChops.lighter(r, g), b),
                                                 ImageChops.darker(ImageChops.darker(r, g), b))
                    preserve = spread.point(lambda value: min(255, max(0, (value-16)*17)))
                    gray = Image.merge("RGBA", (neutral, neutral, neutral, alpha))
                    sprite = Image.composite(sprite, gray, preserve)
                sprite.save(output / f"{key}.webp", quality=quality, method=6)


if __name__ == "__main__":
    if "--" in sys.argv:
        render(Path(sys.argv[-1]), sys.argv[-2])
    else:
        from argparse import ArgumentParser

        parser = ArgumentParser(description=__doc__)
        variants = parser.add_mutually_exclusive_group()
        variants.add_argument("--roll-canisters", dest="variant", action="store_const", const="roll-canisters")
        variants.add_argument("--named-cartridges", dest="variant", action="store_const", const="named-cartridges")
        variants.add_argument("--cartridges", dest="variant", action="store_const", const="cartridges")
        variants.add_argument("--print-masks", type=Path)
        parser.add_argument("--output", type=Path)
        parser.add_argument("--film-id", type=int)
        args = parser.parse_args()
        main("print-masks" if args.print_masks else args.variant or "reels",
             args.print_masks or args.output, args.film_id)

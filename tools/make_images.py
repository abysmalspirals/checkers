"""
make_images.py - draws the checkers piece pictures and saves them as PNG.

Run from the project folder:   python tools/make_images.py
It writes into assets/:
    pion_blanc.png, dame_blanc.png, pion_marron.png, dame_marron.png, couronne.png

Only the Python standard library is used (no extra install).
Change the colours below and run it again to get new pictures.
"""
import math
import os
import struct
import zlib

SIZE = 128          # pictures are 128 x 128 pixels
SS = 4              # supersampling (4x4 samples per pixel) for smooth edges

WHITE = {"top": (246, 240, 228), "dark": (196, 184, 166), "side": (170, 156, 138), "groove": (205, 193, 175)}
BROWN = {"top": (150, 92, 52), "dark": (98, 56, 28), "side": (78, 44, 22), "groove": (112, 66, 34)}
GOLD = (240, 190, 50)
GOLD_DARK = (170, 118, 20)

# piece geometry (in pixels): a short cylinder seen slightly from above
CX = 64.0
TOP_CY = 56.0       # centre of the top face
BOT_CY = 70.0       # centre of the bottom edge
RX, RY = 54.0, 46.0


def mix(a, b, t):
    return tuple(a[i] + (b[i] - a[i]) * t for i in range(3))


def in_ellipse(x, y, cx, cy, rx, ry):
    return ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2


def point_in_polygon(x, y, poly):
    inside = False
    j = len(poly) - 1
    for i in range(len(poly)):
        xi, yi = poly[i]
        xj, yj = poly[j]
        if (yi > y) != (yj > y) and x < (xj - xi) * (y - yi) / (yj - yi) + xi:
            inside = not inside
        j = i
    return inside


def crown_shape(cx, cy, w):
    """Polygon + 3 balls of a crown centred on (cx, cy), w = width."""
    h = w * 0.62
    left, right = cx - w / 2, cx + w / 2
    top, bottom = cy - h / 2, cy + h / 2
    base_top = bottom - h * 0.28
    poly = [
        (left, bottom), (right, bottom), (right, base_top),
        (right, top + h * 0.10), (cx + w * 0.22, base_top - h * 0.18),
        (cx, top), (cx - w * 0.22, base_top - h * 0.18),
        (left, top + h * 0.10), (left, base_top),
    ]
    r = w * 0.07
    balls = [(left, top + h * 0.10 - r * 0.6, r), (cx, top - r * 0.6, r), (right, top + h * 0.10 - r * 0.6, r)]
    return poly, balls, (top, bottom)


def crown_color(x, y, poly, balls, top, bottom):
    """Returns the crown colour at (x, y), or None if outside the crown."""
    for bx, by, br in balls:
        d = math.hypot(x - bx, y - by)
        if d <= br:
            return mix(GOLD, (255, 245, 200), max(0.0, 1 - d / br) * 0.6)
    if point_in_polygon(x, y, poly):
        t = (y - top) / (bottom - top)
        c = mix((255, 222, 110), GOLD_DARK, t * 0.8)
        # a darker band at the base, with 3 "jewels"
        band_top = bottom - (bottom - top) * 0.28
        if y >= band_top:
            c = mix(c, GOLD_DARK, 0.35)
            for jx in (-0.25, 0.0, 0.25):
                jcx = (poly[0][0] + poly[1][0]) / 2 + jx * (poly[1][0] - poly[0][0])
                if math.hypot(x - jcx, y - (band_top + bottom) / 2) < (bottom - band_top) * 0.28:
                    c = (200, 40, 110)          # pink jewel, matches the menu
        return c
    return None


def piece_sample(x, y, colors, with_crown):
    """Colour (r, g, b, a) of one sample of a piece."""
    # drop shadow
    shadow = in_ellipse(x, y, CX + 4, BOT_CY + 6, RX, RY)
    top_d = in_ellipse(x, y, CX, TOP_CY, RX, RY)
    in_side = False
    if top_d > 1:
        # side of the cylinder: between the top and bottom ellipses
        if abs(x - CX) <= RX:
            ey = RY * math.sqrt(max(0.0, 1 - ((x - CX) / RX) ** 2))
            if TOP_CY - ey <= y <= BOT_CY + ey:
                in_side = True
    if top_d <= 1:
        r = math.sqrt(top_d)
        # light from the top-left
        light = 0.5 - 0.5 * ((x - CX) / RX * 0.6 + (y - TOP_CY) / RY * 0.8)
        c = mix(colors["dark"], colors["top"], min(1.0, 0.35 + light * 0.9))
        # raised rim + concentric grooves like a classic checker
        for g in (0.93, 0.74, 0.52):
            if abs(r - g) < 0.025:
                c = mix(c, colors["groove"], 0.9)
        if 0.93 < r <= 1.0:
            c = mix(c, colors["dark"], 0.35)
        # shiny highlight
        hx, hy = CX - RX * 0.38, TOP_CY - RY * 0.42
        hd = math.hypot((x - hx) / (RX * 0.35), (y - hy) / (RY * 0.22))
        if hd < 1:
            c = mix(c, (255, 255, 255), (1 - hd) * 0.55)
        if with_crown:
            poly, balls, (ct, cb) = crown_shape(CX, TOP_CY + 3, RX * 0.95)
            cc = crown_color(x, y, poly, balls, ct, cb)
            if cc is not None:
                c = cc
        return (c[0], c[1], c[2], 255)
    if in_side:
        t = (x - (CX - RX)) / (2 * RX)
        c = mix(colors["side"], colors["dark"], 0.5 - 0.5 * math.cos(t * math.pi * 2) * 0.6)
        # a groove line around the side
        mid = (TOP_CY + BOT_CY) / 2 + RY * math.sqrt(max(0.0, 1 - ((x - CX) / RX) ** 2))
        if abs(y - mid) < 1.0:
            c = mix(c, (0, 0, 0), 0.25)
        return (c[0], c[1], c[2], 255)
    if shadow <= 1:
        return (0, 0, 0, 90 * (1 - shadow))
    return (0, 0, 0, 0)


def crown_sample(x, y):
    poly, balls, (ct, cb) = crown_shape(64, 70, 104)
    c = crown_color(x, y, poly, balls, ct, cb)
    if c is None:
        return (0, 0, 0, 0)
    return (c[0], c[1], c[2], 255)


def render(sample):
    rows = []
    for py in range(SIZE):
        row = bytearray([0])            # PNG filter type 0 for this row
        for px in range(SIZE):
            acc = [0.0, 0.0, 0.0, 0.0]
            for sy in range(SS):
                for sx in range(SS):
                    r, g, b, a = sample(px + (sx + 0.5) / SS, py + (sy + 0.5) / SS)
                    acc[0] += r * a
                    acc[1] += g * a
                    acc[2] += b * a
                    acc[3] += a
            n = SS * SS
            a = acc[3] / n
            if acc[3] > 0:
                rgb = [int(min(255, acc[i] / acc[3])) for i in range(3)]
            else:
                rgb = [0, 0, 0]
            row += bytes(rgb + [int(a)])
        rows.append(bytes(row))
    return b"".join(rows)


def save_png(path, raw):
    def chunk(tag, data):
        c = struct.pack(">I", len(data)) + tag + data
        return c + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)
    header = struct.pack(">IIBBBBB", SIZE, SIZE, 8, 6, 0, 0, 0)   # 8-bit RGBA
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n")
        f.write(chunk(b"IHDR", header))
        f.write(chunk(b"IDAT", zlib.compress(raw, 9)))
        f.write(chunk(b"IEND", b""))


def main():
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets")
    os.makedirs(out, exist_ok=True)
    jobs = [
        ("pion_blanc.png", lambda x, y: piece_sample(x, y, WHITE, False)),
        ("dame_blanc.png", lambda x, y: piece_sample(x, y, WHITE, True)),
        ("pion_marron.png", lambda x, y: piece_sample(x, y, BROWN, False)),
        ("dame_marron.png", lambda x, y: piece_sample(x, y, BROWN, True)),
        ("couronne.png", crown_sample),
    ]
    for name, fn in jobs:
        save_png(os.path.join(out, name), render(fn))
        print("wrote", name)


if __name__ == "__main__":
    main()

"""Render a north-up PNG map from an offline world X/Z vector export."""
import argparse
import json
import math
from pathlib import Path
from xml.sax.saxutils import escape


def render(data, plan):
    west, south, east, north = plan["view"]
    x0, z0, x1, z1 = data["bounds"]
    if not (x0 <= west < east <= x1 and z0 <= south < north <= z1):
        raise ValueError("View must be inside the terrain bounds")
    if not 1 <= len(plan["marks"]) <= 6:
        raise ValueError("Choose one to six anchors for this map")
    w = 1440
    scale = w / (east - west)
    h = round((north - south) * scale, 3)
    height = h + (78 if len(plan["marks"]) <= 3 else 138)
    left = top = 0

    def xy(x, z):
        return left + (x - west) * scale, top + (north - z) * scale

    ink, paper, muted = "#142f36", "#faf8ef", "#486067"
    svg = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{height}" viewBox="0 0 {w} {height}">']
    add = svg.append

    def box(x, y, width, height, color):
        add(f'<rect x="{x}" y="{y}" width="{width}" height="{height}" fill="{color}"/>')

    def label(x, y, s, size=18, color=ink, bold=False):
        weight = "bold" if bold else "normal"
        add(f'<text x="{x}" y="{y}" font-family="Helvetica,Arial,sans-serif" font-size="{size}" font-weight="{weight}" fill="{color}">{escape(s)}</text>')

    groups = {}
    for f in data["features"]:
        layer = f["layer"]
        if layer not in ("roads", "buildings", "contours", "water", "walls"):
            continue
        pts = f["points"]
        if len(pts) < 4 or len(pts) % 2 or not all(map(math.isfinite, pts)):
            raise ValueError("Invalid point array")
        xs, zs = pts[::2], pts[1::2]
        if max(xs) < west or min(xs) > east or max(zs) < south or min(zs) > north:
            continue
        if layer == "contours":
            if f["kind"] == 0 and plan.get("island"):
                if pts[:2] != pts[-2:]:
                    raise ValueError("Island shading requires closed sea-level contours")
                layer = "land"
            elif f["kind"] % 20 == 0:
                layer = "index"
        path = "M" + " ".join("%.1f,%.1f" % xy(x, z) for x, z in zip(xs, zs))
        groups.setdefault(layer, []).append(path + ("" if layer in ("contours", "index") else "Z"))
    if not groups or (plan.get("island") and "land" not in groups):
        raise ValueError("No usable terrain in view")
    sea, land = "#abd5d8", "#e8e5ce"
    add(f'<defs><clipPath id="view"><rect x="{left}" y="{top}" width="{w}" height="{h}"/></clipPath></defs>')
    add('<g clip-path="url(#view)">')
    box(left, top, w, h, sea if plan.get("island") else land)
    for key, fill, stroke, width in [
        ("land", land, "#55898a", 1.2), ("contours", "none", "#c5bc9b", .8),
        ("index", "none", "#ab9e77", 1.3), ("water", sea, sea, .6),
        ("roads", "#999487", "#999487", 1.6), ("roads", "#fffdf5", "none", 0),
        ("walls", "#968f7e", "none", 0), ("buildings", "#4d5550", "#303e39", .7)
    ]:
        if key in groups:
            add(f'<path fill="{fill}" stroke="{stroke}" stroke-width="{width}" d="{"".join(groups[key])}"/>')
    for axis, low, high in [(0, west, east), (1, south, north)]:
        step = plan["grid"]
        if step <= 0 or (high-low)/step > 20:
            raise ValueError("Use a positive grid interval with at most 20 lines per axis")
        for value in range(math.ceil(low / step) * step, math.ceil(high), step):
            x, y = xy(value, value)
            line = f"M{x},{top}v{h}" if axis == 0 else f"M{left},{y}h{w}"
            add(f'<path d="{line}" stroke="#243f40" stroke-opacity=".23" stroke-width=".8"/>')
    for x, z, name in plan.get("labels", []):
        px, py = xy(x, z)
        if not (west <= x <= east and south <= z <= north):
            raise ValueError(f"Label outside view: {name}")
        label(px, py, name, 16, muted, True)
    colors = {"blue": "#1753a5", "red": "#ac3b2f", "objective": "#8b5207"}
    for letter, marker in zip("ABCDEF", plan["marks"]):
        x, z, radius, side, name = marker
        if not (west <= x <= east and south <= z <= north and radius >= 0):
            raise ValueError(f"Check position of {name}")
        px, py = xy(x, z)
        color = colors[side]
        if radius:
            add(f'<circle cx="{px}" cy="{py}" r="{radius*scale}" fill="{color}" fill-opacity=".10" stroke="{color}" stroke-width="2.5" stroke-dasharray="7 5"/>')
        add(f'<circle cx="{px}" cy="{py}" r="15" fill="{color}" stroke="white" stroke-width="2"/>')
        label(px-6, py+6, letter, 17, "white", True)
    add('</g>')
    box(w-64, 16, 46, 64, ink)
    label(w-48, 40, "N", 19, paper, True)
    add(f'<path d="M{w-41},44l-10,25 10,-6 10,6Z" fill="{paper}"/>')

    # The opaque key also masks terrain in readers that ignore SVG clipping.
    box(0, h, w, height-h, paper)
    for i, (_, _, _, side, name) in enumerate(plan["marks"]):
        if not name.strip() or len(name) > 24:
            raise ValueError("Use a key name of 1-24 characters")
        x, y = 44 + 392 * (i % 3), h + 39 + 60 * (i // 3)
        add(f'<circle cx="{x}" cy="{y}" r="17" fill="{colors[side]}"/>')
        label(x-6, y+6, "ABCDEF"[i], 17, "white", True)
        label(x+30, y+8, name, 23, ink, True)
    distance = step
    while distance * scale > 220:
        distance /= 2
    bar = distance * scale
    box(w-30-bar, h+44, bar, 5, ink)
    label(w-30-bar, h+34, f"{distance:g} m", 18, ink, True)
    svg.append("</svg>")
    return "\n".join(svg)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    for arg in ("detail", "plan", "output"):
        cli.add_argument(arg, type=Path)
    args = cli.parse_args()
    if args.output.suffix.lower() != ".png":
        cli.error("Choose a .png output file")
    try:
        import pymupdf
    except ImportError:
        cli.error("PNG rendering requires PyMuPDF. Install with python -m pip install pymupdf")
    svg = render(*(json.loads(p.read_text(encoding="utf-8-sig")) for p in (args.detail, args.plan)))
    with pymupdf.open(stream=svg.encode("utf-8"), filetype="svg") as drawing:
        png = drawing[0].get_pixmap().tobytes("png")
    with args.output.open("xb") as out:
        out.write(png)

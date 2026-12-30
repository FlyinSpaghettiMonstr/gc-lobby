"""Render a north-up planning sheet from an offline world X/Z vector export."""
import argparse
import json
import math
from pathlib import Path
import textwrap
from xml.sax.saxutils import escape


def render(data, plan):
    west, south, east, north = plan["view"]
    x0, z0, x1, z1 = data["bounds"]
    if not (x0 <= west < east <= x1 and z0 <= south < north <= z1):
        raise ValueError("View must be inside the terrain bounds")
    if not .85 <= (east - west) / (north - south) <= 2:
        raise ValueError("Expand the short side of the view to fit the landscape sheet")
    scale = min(960 / (east - west), 740 / (north - south))
    w, h = (east - west) * scale, (north - south) * scale
    left, top = 520 - w / 2, 505 - h / 2

    def xy(x, z):
        return left + (x - west) * scale, top + (north - z) * scale

    ink, paper, muted = "#142f36", "#faf8ef", "#486067"
    svg = ['<svg xmlns="http://www.w3.org/2000/svg" width="1500" height="1000" viewBox="0 0 1500 1000">']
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
            if axis == 0:
                label(x+4, top+h-7, str(value), 13, muted)
            else:
                label(left+5, y-5, str(value), 13, muted)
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
    # Some PDF importers ignore SVG clip paths. Mask the margins as well.
    box(0, 0, left, 1000, paper)
    box(left+w, 0, 1500-left-w, 1000, paper)
    box(0, 0, 1500, top, paper)
    box(0, top+h, 1500, 1000-top-h, paper)
    box(0, 0, 1500, 108, ink)
    label(40, 35, "GC   /   MISSION CONCEPT     +     AUTHOR VIEW", 15, "#a2d9c5", True)
    label(38, 83, plan["title"], 40, paper, True)
    label(1035, 47, plan["setting"], 21, paper, True)
    label(1035, 80, plan["format"], 18, "#a2d9c5")
    box(left+w-54, top+12, 40, 60, ink)
    label(left+w-41, top+36, "N", 18, paper, True)
    add(f'<path d="M{left+w-34},{top+40}l-10,24 10,-6 10,6Z" fill="{paper}"/>')
    bar = plan["grid"] * scale
    box(40, 900, bar, 5, ink)
    label(40, 927, f'{plan["grid"]} m   /   X east, Z north', 16)
    label(433, 924, "White roads    /    Dark buildings    /    Brown contours", 17, muted)
    box(1021, 135, 1, 800, "#c7cbbb")
    y = 152
    if not 1 <= len(plan["marks"]) <= 6:
        raise ValueError("Choose one to six anchors for this sheet")
    for letter, (x, z, radius, side, name) in zip("ABCDEF", plan["marks"]):
        label(1048, y, letter + "    " + name, 20, colors[side], True)
        label(1080, y+23, f"X {x}   Z {z}   /   {radius} m radius" if radius else f"X {x}   Z {z}", 16, muted)
        y += 61
    stages = plan["minutes"]
    if not stages or any(type(n) is not int or n < 0 for n in stages.values()):
        raise ValueError("Enter whole nonnegative wall-clock minutes")
    clock = "  +  ".join(f"{n} {name}" for name, n in stages.items())
    for heading, body in [*plan["sections"], ("Real minutes / full clock", clock)]:
        y += 11
        label(1048, y, heading.upper(), 15, "#226954", True)
        for line in textwrap.wrap(body, 43):
            y += 24
            label(1048, y, line, 18)
        y += 21
    if y > 953:
        raise ValueError("Shorten the notes or move details to the build plan")
    box(0, 950, 1500, 50, ink)
    label(40, 982, plan["source"], 15, paper)
    label(1048, 982, "FULL CLOCK     /     %d MIN" % sum(stages.values()), 19, "#a2d9c5", True)
    svg.append("</svg>")
    return "\n".join(svg)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    for arg in ("detail", "plan", "output"):
        cli.add_argument(arg, type=Path)
    args = cli.parse_args()
    result = render(*(json.loads(p.read_text(encoding="utf-8-sig")) for p in (args.detail, args.plan)))
    with args.output.open("x", encoding="utf-8") as out:
        out.write(result)

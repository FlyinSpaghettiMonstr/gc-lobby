"""PRR small-screen meshes, built in millimetres in the exported radio frame."""
import math

import bpy
import bmesh
import numpy as np
from mathutils import Vector


# Two continuous projections in the unused gap below the volume dial. There is
# room for mip filtering around every edge. Neither tag relies on a thin second
# surface staying in front of the case after vertex compression.
FACE_X = (3584, 3920)
FACE_Y = 2888
DENSITY = 3


def bake_covers(colour, normal):
    row, col = np.mgrid[-248:248, -168:168]
    x = 45 - (col + .5) / DENSITY
    z = 62 - (row + .5) / DENSITY
    seam = np.where(z > 34.75, 60.60,
                    46.45 + np.sqrt(np.maximum(0, 19.9**2 - np.maximum(0, z - 20.8)**2)))
    pack = x > seam

    def sample(rect, u, v, border=12):
        left, top, width, height = rect
        px = left + border + np.clip(u, 0, 1) * (width - 2 * border)
        py = top + border + (1 - np.clip(v, 0, 1)) * (height - 2 * border)
        # Integrate each destination texel across several barcode/ink samples.
        rgb = np.zeros(px.shape + (4,), np.float32)
        nmo = np.zeros_like(rgb)
        for dy in (-.375, -.125, .125, .375):
            for dx in (-.375, -.125, .125, .375):
                ix = (px + dx * np.gradient(px, axis=1)).astype(int)
                iy = (py + dy * np.gradient(py, axis=0)).astype(int)
                rgb += colour[iy, ix]
                nmo += normal[iy, ix]
        return rgb / 16, nmo / 16

    base = sample((0, 0, 1728, 2496), (x + 2) / 91, (z + 3) / 131)
    handle = sample((1728, 1792, 640, 1216), (x - 57) / 35, (z + 3) / 118)
    for side, cx in enumerate(FACE_X):
        bcr, nmo = [np.where(pack[..., None], h, b) for h, b in zip(handle, base)]
        bcr[..., :3] *= (1 - .32 * np.exp(-((x - seam) / .36)**2))[..., None]
        t = np.clip((x - 6) / 16.6, 0, 1)
        for spacing in (0, -2.92):
            rib = z - (35.65 + 5.15 * (1 - t*t*(3 - 2*t)) + spacing)
            edge = np.where((x > 3.6) & (x < 59.2), np.exp(-(rib**2)), 0)
            nmo[..., 1] -= .34 * rib * edge
            bcr[..., :3] *= (1 + .09 * edge)[..., None]
        if side:
            badge = sample((1728, 0, 1344, 1744), (x - 6.86) / 50.90, (z - 40.93) / 63.13)
            inside = ((x > 6.86) & (x < 57.76) & (z < 104.06)
                      & (z > 40.93 + np.clip((20.63 - x) * .45, 0, 5.15)))
            bcr[inside], nmo[inside] = badge[0][inside], badge[1][inside]
        sign = 1 if side else -1
        label = sample((3072 if side else 3352, 0, 280, 1920),
                       .5 + sign * (x - 68.5) / 9.25, .5 + (z - 69.23) / 65.99)
        inside = (abs(x - 68.5) < 4.625) & (abs(z - 69.23) < 33)
        bcr[inside], nmo[inside] = label[0][inside], label[1][inside]
        colour[row + FACE_Y, col + cx] = bcr
        normal[row + FACE_Y, col + cx] = np.clip(nmo, 0, 1)


# Shared finish swatches on the original packed atlas. Each has a 12px gutter.
SWATCH = {
    "case": (768, 3940), "rubber": (256, 3340), "dial": (768, 3340),
    "black": (2816, 3640), "slot": (1792, 3340), "gun": (1792, 3940),
    "steel": (3328, 3340), "gold": (2304, 3340), "screw": (256, 3640),
    "ceramic": (1792, 3640), "blue": (1280, 3640),
}


def drum_u(u):
    # The chart has sixteen equal 136-texel cells. Inset just the two seam
    # edges for filtering. Scaling the entire wrap displaces the end cells.
    return 2176 * min(.996, max(.004, u))


def pixels(tag, points, n):
    # The curved wraps must cross their seam between faces, never through a digit.
    if tag in ("body", "pack") and abs(n.y) > .92:
        return [(FACE_X[int(n.y > 0)] + x * DENSITY, FACE_Y + (62 - z) * DENSITY)
                for x, y, z in points]
    if tag == "skirt" and abs(n.z) < .25 and min(p.z for p in points) > 124:
        us = [round(math.atan2(1-y, 15.3-x) / math.tau + .28125, 6) % 1
              for x, y, z in points]
        if max(us) - min(us) > .5:
            us = [u + 1 if u < .5 else u for u in us]
        return [(drum_u(u), 3178.72 - 165.44 * (z-124.19)/4.09)
                for u, (x, y, z) in zip(us, points)]
    if tag == "cap" and n.z > .5:
        return [(3748 - (x + 2.1) * 656 / 17.37, 2260 + (y - 1) * 656 / 17.37)
                for x, y, z in points]
    if tag == "boot" and abs(n.z) < .995:
        us = [(math.atan2(-y, -x) / math.tau + .75) % 1 for x, y, z in points]
        if max(us) - min(us) > .5:
            us = [u + 1 if u < .5 else u for u in us]
        return [(12 + max(0, z - 4.55) * 1080 / 55.95, 2508 + (.01 + .98*u) * 488)
                for u, (x, y, z) in zip(us, points)]
    key = {"body": "case", "pack": "case", "skirt": "dial",
           "cap": "dial", "boot": "rubber"}.get(tag, tag)
    cx, cy = SWATCH[key]
    major = max(range(3), key=lambda i: abs(n[i]))
    u, v = (major+1) % 3, (major+2) % 3
    scale = min(18, 254 / max(.01, *(max(p[i] for p in points) - min(p[i] for p in points)
                                     for i in (u, v))))
    origin = sum(points, Vector()) / len(points)
    return [(cx + (p[u]-origin[u])*scale, cy - (p[v]-origin[v])*scale) for p in points]


class Part:
    def __init__(self):
        self.verts, self.faces, self.tags = [], [], []

    def sweep(self, rings, tag, closed=False):
        count = len(rings[0])
        start = len(self.verts)
        for ring in rings:
            assert len(ring) == count
            self.verts.extend(Vector(p) for p in ring)
        for i in range(len(rings) if closed else len(rings)-1):
            a = start + i*count
            b = start + (i+1) % len(rings)*count
            for j in range(count):
                k = (j+1) % count
                self.faces.append((a+j, a+k, b+k, b+j))
        if not closed:
            self.faces.extend([tuple(reversed(range(start, start+count))),
                               tuple(range(len(self.verts)-count, len(self.verts)))])
        self.tags.extend([tag] * (len(self.faces) - len(self.tags)))

    def lathe(self, xy, profile, sides, tag, closed=False, axis="Z"):
        # 'X' sweeps toward the exposed switch-pack side (-X).
        def point(d, r, a):
            u, v = xy[0] + r*math.cos(a), xy[1] + r*math.sin(a)
            return (u, v, d) if axis == "Z" else (-d, -u, v)
        seam = -.03125 if tag == "skirt" else 0
        self.sweep([[point(d, r, (seam + j/sides)*math.tau) for j in range(sides)]
                    for d, r in profile], tag, closed)

    def box(self, center, size, tag):
        x, y, z = center
        a, b, c = (v/2 for v in size)
        self.sweep([[(x+i*a, y+j*b, z+k*c) for i, j in ((-1,-1),(1,-1),(1,1),(-1,1))]
                    for k in (-1,1)], tag)

    def build(self, name, material, bone=None):
        mesh = bpy.data.meshes.new(name)
        mesh.from_pydata([v*.001 for v in self.verts], [], self.faces)
        mesh.update()
        assert not mesh.validate(), name
        mesh.materials.append(material)
        layer = mesh.uv_layers.new(name="UVMap")
        for f, tag in zip(mesh.polygons, self.tags):
            points = [self.verts[i] for i in f.vertices]
            uv = pixels(tag, points, f.normal)
            for k, (u, v) in zip(f.loop_indices, uv):
                layer.data[k].uv = (u/4096, 1 - v/4096)
            f.use_smooth = True
        mesh.set_sharp_from_angle(angle=math.radians(44))
        obj = bpy.data.objects.new(name, mesh)
        bpy.context.scene.collection.objects.link(obj)
        if bone:
            obj.vertex_groups.new(name="i_" + bone.lower()).add(
                range(len(mesh.vertices)), 1, "REPLACE"
            )
        bpy.context.view_layer.objects.active = obj
        weighted = obj.modifiers.new("Planar boundaries", "WEIGHTED_NORMAL")
        weighted.keep_sharp = True
        weighted.weight = 75
        bpy.ops.object.modifier_apply(modifier=weighted.name)
        mesh = obj.data
        # Lock the broad flat lands while retaining smooth curved silhouettes.
        normals = [tuple(n.vector) for n in mesh.corner_normals]
        for f in mesh.polygons:
            if len(f.vertices) > 4 or abs(f.normal.y) > .99999:
                for k in f.loop_indices:
                    normals[k] = tuple(f.normal)
        mesh.normals_split_custom_set(normals)
        return obj


def cover(part, pack, far):
    # Outlines use the source's dimensioning datum at the antenna end. Both
    # pieces share the curved shoulder and a small overlap under the chamfer.
    shoulder = [(66.25, 20.8)] + [
        (46.45 + 19.8*math.cos(math.radians(a)), 20.8 + 19.8*math.sin(math.radians(a)))
        for a in ([23] if far else [11, 22, 33])] + [(60.5, 34.75)]
    if pack:
        path = [(66.25, .06), (88.3, .06, 3.5), (88.3, 33.46, 2),
                (79.26, 33.46, 1.3), (79.26, 52.49, 1.3), (88.78, 52.49, 2),
                (88.78, 64.6, 1.7), (83.1, 67.4, 1), (83.1, 88.6, 1.2),
                (89.04, 92.2, 2), (89.04, 110.87, 4), (60.5, 110.87), *reversed(shoulder)]
        half, bevel = 12.13, 1.69
    else:
        path = [(0, 0, 3.3), (66.25, 0), *shoulder, (60.5, 111.25),
                (64.25, 111.25), (64.25, 118.65, 2.2), (59, 123.65, 2.2),
                (18.6, 123.65, 2.8), (18.6, 111.75), (0, 111.75, 3.6)]
        half, bevel = 12.22, 2.25

    points = [Vector(p[:2]) for p in path]
    outline = []
    for j, pt in enumerate(points):
        r = path[j][2] if len(path[j]) == 3 else 0
        if not r or (far and r < 1.5):
            outline.append(pt)
            continue
        left = pt + (points[j-1] - pt).normalized()*r
        right = pt + (points[(j+1) % len(points)] - pt).normalized()*r
        for t in ([0, 1] if far else [0, .5, 1]):
            outline.append(left.lerp(pt, t).lerp(pt.lerp(right, t), t))

    def bevel_ring(y, amount):
        ring = []
        for j, pt in enumerate(outline):
            x, z = pt
            tangent = ((pt-outline[j-1]).normalized()
                       + (outline[(j+1) % len(outline)]-pt).normalized()).normalized()
            inset = amount
            if (pack and x < 68) or (not pack and x > 56 and z < 114):
                inset *= .09
            if not pack and 17 < x < 20 and z < 114:
                inset *= .12
            ring.append((45-x + tangent.y*inset, y, z + tangent.x*inset))
        return ring

    bevels = [(half-bevel, 0)]
    if not far:
        bevels.append((half-.293*bevel, .293*bevel))
    bevels.append((half, bevel))
    rings = [bevel_ring(-y, d) for y, d in reversed(bevels)] + [
        bevel_ring(y, d) for y, d in bevels]
    part.sweep(rings, "pack" if pack else "body")


def distant_receiver(lod, material):
    far = lod == 3
    sides = 10 if far else 20
    parts = {k: Part() for k in ("Radio", "SwitchPack", "Channel", "Volume",
                                  "PTT", "CaptiveScrew", "BlockSelector")}
    body, pack = parts["Radio"], parts["SwitchPack"]
    cover(body, False, far)
    cover(pack, True, far)
    # Leave the independent socket visible when the antenna is removed.
    body.lathe((34.45, 1), [(111.4, 8.2), (116.28, 8.2), (116.28, 6.7),
                              (111.4, 6.7)], sides, "case", True)
    body.lathe((34.45, 1), [(111.45, 3.2), (116.4, 3.2)], sides, "steel")
    for x in (-2.1, 15.3):
        body.box((x, -12.33, 118.72), (1.19, .52, 4.94), "case")
    # Recess, shoulder and tip remain readable as separate materials.
    pack.lathe((-28.73, 0), [(110.52, 8.12), (114.26, 7.7)], sides, "black")
    pack.lathe((-28.73, 0), [(114.2, 5.91), (114.94, 5.91)], sides, "steel")
    pack.lathe((-28.73, 0), [(114.8, 4.86), (115.01, 4.86)], sides, "slot")
    pack.box((-40, 0, 78.16), (4.7, 17.71, 17.71), "black")
    parts["PTT"].box((-42.4, 0, 78.16), (3.2, 12.7, 12.7), "rubber")
    screw = parts["CaptiveScrew"]
    screw.lathe((0, 18.08), [(43.2, 4.71), (43.79, 4.45)], sides, "screw", axis="X")
    screw.box((-43.81, 0, 18.08), (.1, 1.1, 8.9), "slot")
    # Retain the selector and the most visible contacts on the exposed edge.
    body.box((-15.54, 2.5, 69.56), (.53, 17.17, 57.3), "black")
    body.box((-15.93, 3, 52), (.38, 7.23, 7.23), "ceramic")
    parts["BlockSelector"].lathe((-3, 52), [(16, 1.84), (16.26, 1.84)], 8, "blue", axis="X")
    for z in (65.38, 76.67, 87.96):
        for y in ([-.75, 1.75, 4.25, 6.75] if not far else [3]):
            body.box((-15.93, y, z), (.35, 1.6 if not far else 9, 6.9), "gold")

    # Fixed UV chart for the index drum, independent of segment count.
    ch = parts["Channel"]
    ch.lathe((15.3, 1), [(123.62, 8.5), (124.19, 8.5), (128.28, 8.42),
                         (128.5, 8.04)], 16 if far else 32, "skirt")
    vol = parts["Volume"]
    vol.lathe((-2.1, 1), [(123.62, 7.42), (129.4, 7.51)], sides, "dial")
    for obj, x, r, base, top, flutes in ((vol, -2.1, 9.72, 129.29, 135.68, 12),
                                          (ch, 15.3, 6.11, 128.36, 136.94, 6)):
        if far:
            obj.lathe((x, 1), [(base, r), (top, r-.18)], 12, "dial")
            continue
        ribs = []
        for j in range(flutes):
            for a, h in ((-.5,.91),(-.41,.91),(-.33,1),(.33,1),(.41,.91)):
                t = (j+a) * math.tau / flutes
                ribs.append((r*h*math.cos(t), r*h*math.sin(t)))
        obj.sweep([[(x + u*k, 1 + v*k, z) for u, v in ribs]
                   for z, k in ((base, 1), (top-.24, .987), (top, .945))], "dial")
    vol.lathe((-2.1, 1), [(135.54, 8.83), (136.68, 7.25), (137, 3.94)],
              12 if far else 24, "cap")
    ch.box((15.3, 1, 136.96), (.92, 10.44, .12), "slot")
    return [obj.build(name, material, name) for name, obj in parts.items()]


def aerial(lod, material):
    # Independent world-item LOD selection can reduce the aerial earlier than
    # the case. Spend vertices along its taper rather than in the hidden plug.
    obj = Part()
    n = [48, 28, 16, 8][lod]
    if lod < 2:
        profile = [(4.91, 6.4), (4.98, 6.88), (5.23, 7.12), (5.72, 7.28),
                   (8.35, 7.31), (21.75, 7.07), (23.85, 6.98), (25.25, 6.84),
                   (26.35, 6.66), (35.53, 4.89)]
        for j in range(3):
            z, r = 35.75 + j*1.85, 4.85 - j*.33
            profile.extend([(z,r), (z+.18,r-.1), (z+.32,r-.6),
                            (z+.86,r-.68), (z+1.04,r-.25), (z+1.19,r-.208)])
        profile.extend([(41.7,3.8), (48.25,2.75), (50.3,2.61), (50.46,2.72),
                        (50.63,3.43), (51.07,3.78), (51.6,3.9), (57.71,3.85),
                        (58.61,3.65), (59.27,3.24), (59.68,2.59), (59.89,1.82), (60,.69)])
        if lod == 1:
            profile = [p for j, p in enumerate(profile)
                       if j not in (1, 3, 6, 7, 9, 11, 14, 17, 20, 23, 26, 31, 33, 38, 39)]
        obj.lathe((0,0), [(0,5.32), (5.1,5.32), (5.1,3.18), (0,3.18)], n, "gun", True)
        obj.lathe((0,0), [(4.8,3.22), (5.04,3.22)], n, "ceramic")
        obj.lathe((0,0), [(2.16,.26), (2.54,.45), (5.03,.45)], 12, "gold")
        obj.lathe((0,0), [(.35,6.07), (5.2,6.07), (5.2,5.27), (.35,5.27)],
                  n, "rubber", True)
    else:
        profile = [(0,5.5), (4.93,6.03), (5.64,7.31), (23.85,7.04), (35.54,4.89)]
        if lod == 2:
            for j in range(3):
                z, r = 35.75 + j*1.85, 4.85 - j*.33
                profile.extend([(z,r), (z+.55,r-.54), (z+1.19,r-.21)])
        profile.extend([(50.3,2.68), (51.45,3.9), (57.75,3.85), (59.45,3.1), (60,1.55)])
    obj.lathe((0,0), profile, n, "boot")
    return obj.build("Antenna_M343_LOD" + str(lod), material)


def prep_dial(mesh, channel):
    # The inspection source has a proud grub screw on the selector. Remove
    # its two isolated islands before fitting the flush socket on the facet.
    if channel:
        for loop in mesh.uv_layers.active.data:
            u, v = loop.uv
            if 3008 <= (1-v)*4096 <= 3184 and u*4096 <= 2176:
                loop.uv.x = drum_u((u * 4096 / 2176 - .004) / .992) / 4096
    bm = bmesh.new()
    bm.from_mesh(mesh)
    todo = set(bm.verts)
    discarded = []
    while todo:
        island = [todo.pop()]
        for v in island:
            for edge in v.link_edges:
                other = edge.other_vert(v)
                if other in todo:
                    todo.remove(other)
                    island.append(other)
        if channel and all(v.co.y > .0045 and .13 < v.co.z < .133 for v in island):
            discarded.extend(island)
        if not channel and all(.129 < v.co.z < .136 for v in island):
            # Centre a land on the broad end of the volume arc (144 degrees).
            for v in island:
                x, y = v.co.x + .0021, v.co.y - .001
                a = math.radians(-6)
                v.co.x = -.0021 + x * math.cos(a) - y * math.sin(a)
                v.co.y = .001 + x * math.sin(a) + y * math.cos(a)
    if channel:
        assert discarded
        bmesh.ops.delete(bm, geom=discarded, context="VERTS")
    # Front is -Y. Channel 10 and full volume turn -202.5 and -144 degrees
    # respectively. Index the recess by the drum, not the nearest flute.
    x, z, angle = (15.3, 131.17, 112.5) if channel else (-2.1, 132.42, 54)
    recess(bm, Vector((x, 1, z)) * .001, math.radians(angle))
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()


def recess(bm, hub, angle):
    """Cut the fluted wall itself. The socket head sits below the plastic."""
    from mathutils.bvhtree import BVHTree

    bm.normal_update()
    bm.faces.index_update()
    bm.faces.ensure_lookup_table()
    axis = Vector((math.cos(angle), math.sin(angle), 0))
    center, normal, index, _ = BVHTree.FromBMesh(bm).ray_cast(hub + .02 * axis, -axis)
    wall = bm.faces[index]
    assert len(wall.verts) == 4 and normal.dot(axis) > .98
    tangent = Vector((0, 0, 1)).cross(normal).normalized()
    up = normal.cross(tangent)
    uv = bm.loops.layers.uv.active
    steps = 24

    def face(verts, finish):
        f = bm.faces.new(verts)
        f.normal_update()
        chart = pixels(finish, [v.co * 1000 for v in f.verts], f.normal)
        for loop, (u, v) in zip(f.loops, chart):
            loop[uv].uv = (u / 4096, 1 - v / 4096)

    def ring(radius, depth, hexagon=False):
        points = []
        for j in range(steps):
            a = math.tau * j / steps
            r = radius
            if hexagon:
                r *= math.cos(math.pi/6) / math.cos(a % (math.pi/3) - math.pi/6)
            radial = math.cos(a) * tangent + math.sin(a) * up
            points.append(bm.verts.new(center + .001 * (r * radial - depth * normal)))
        return points

    outer = []
    for v in wall.verts:
        arm = v.co - center
        a = math.atan2(arm.dot(up), arm.dot(tangent))
        outer.append((round(a * steps / math.tau) % steps, v))
    assert len({j for j, v in outer}) == 4
    outer.sort()
    bm.faces.remove(wall)
    rim = ring(.86, 0)
    for i, (j, second) in enumerate(outer):
        k, first = outer[i-1]
        # Run clockwise along the inside of each new sector.
        face([first, second] + [rim[(j-n) % steps] for n in range((j-k) % steps + 1)], "dial")

    for radius, depth, finish, hexagon in [
            (.77, .09, "dial", False), (.75, .29, "slot", False),
            (.71, .29, "slot", False), (.69, .17, "gun", False),
            (.60, .12, "gun", False), (.36, .12, "gun", True),
            (.32, .17, "slot", True), (.32, .45, "slot", True)]:
        inner = ring(radius, depth, hexagon)
        for j in range(steps):
            face([rim[j-1], rim[j], inner[j], inner[j-1]], finish)
        rim = inner
    # Use a centre fan so the collinear samples along each hex flat never
    # create zero-area triangles in the FBX.
    bottom = bm.verts.new(center - .00045 * normal)
    for j in range(steps):
        face([rim[j-1], rim[j], bottom], "slot")

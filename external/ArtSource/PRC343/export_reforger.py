import math
import pathlib
import sys

import bmesh
import bpy
import numpy as np
from mathutils import Vector, Matrix

sys.path.insert(0, str(pathlib.Path(__file__).parent))
from lod_geometry import aerial, bake_covers, distant_receiver, prep_dial

out = pathlib.Path(bpy.data.filepath).parent / "Reforger"
(out / "Data").mkdir(parents=True, exist_ok=True)
s = bpy.context.scene
s.frame_set(1)

i = bpy.data.images["M343_BCR.png"]
pix = np.empty(4096 * 4096 * 4, dtype=np.float32)
i.pixels.foreach_get(pix)
img = pix.reshape((4096, 4096, 4))[::-1]
atlas = {
    "housing": (0, 0, 1728, 2496),
    "pack": (1728, 1792, 640, 1216),
    "mould": (2560, 3790, 512, 300),
    "lip": (512, 3790, 512, 300),
}
for key, base, green in [
    ("housing", [97, 96, 76], [72, 81, 65]),
    ("pack", [100, 98, 77], [75, 83, 67]),
    ("mould", [97, 96, 76], [82, 90, 75]),
    ("lip", [105, 103, 82], [72, 81, 65]),
]:
    x, y, w, h = atlas[key]
    region = img[y : y + h, x : x + w, :3]
    region *= np.array(green) / np.array(base)
    # Rough moulded polymer and rubber. Keep foil, cap printing and metal on their own finishes.
    img[y : y + h, x : x + w, 3] = np.clip(
        img[y : y + h, x : x + w, 3] * 0.55 + 0.51, 0.68, 0.93
    )
# Build matched BCR and NMO maps in Blender. Keep the printed skirt and top
# markings, while giving both control bodies a fine, dry injection-moulded grain.
nmo = bpy.data.images["M343_NMO.png"]
normal_pixels = np.empty_like(pix)
nmo.pixels.foreach_get(normal_pixels)
normal = normal_pixels.reshape(img.shape)[::-1]
rng = np.random.default_rng(343)


def polymer(x, y, w, h, roughness, grain, charcoal=False):
    colour = img[y:y+h, x:x+w]
    packed = normal[y:y+h, x:x+w]
    noise = rng.standard_normal((h, w), dtype=np.float32)
    fine = (noise * 2 + np.roll(noise, 1, 0) + np.roll(noise, 1, 1)) / 2.45
    dy, dx = np.gradient(fine)
    # Enfusion packs +X and -Y, metalness and cavity into linear RGBA.
    packed[..., 0] = np.clip(packed[..., 0] - grain * dx, 0, 1)
    packed[..., 1] = np.clip(packed[..., 1] - grain * dy, 0, 1)
    packed[..., 2] = 0
    packed[..., 3] *= np.clip(0.985 + fine * 0.012, 0.92, 1)
    rgb = colour[..., :3]
    if charcoal:
        tone = np.mean(rgb, axis=2, keepdims=True)
        # Tame the pure white ink and lift crushed sidewalls under indirect light.
        rgb[:] = 0.065 + rgb * 0.74 + tone * 0.08
    rgb *= 1 + fine[..., None] * 0.032
    colour[..., 3] = np.clip(roughness + (colour[..., 3] - 0.6) * 0.14
                             + fine * 0.022, 0.76, 0.97)


for rect_uv in atlas.values():
    polymer(*rect_uv, 0.84, 0.032)
polymer(0, 2496, 1728, 512, 0.87, 0.046)
polymer(0, 3008, 2176, 176, 0.89, 0.031, True)
polymer(3408, 1920, 680, 680, 0.91, 0.044, True)
polymer(0, 3190, 512, 300, 0.86, 0.037)
polymer(512, 3190, 512, 300, 0.91, 0.045, True)
polymer(2560, 3490, 512, 300, 0.87, 0.037, True)
# Moulded AA recesses use a continuous projection on both covers.
Y, X = np.mgrid[1810:2496, :1170]
mm = (X - 12) / 1704 * 91 - 2
zz = (2484 - Y) / 2472 * 131 - 3


def rect(x, y, w, h):
    return np.maximum(abs(mm - x) - w, abs(zz - y) - h)


for z, side in [(9.45, -1), (23.25, 1)]:
    edge = np.minimum(
        rect(31.05, z, 22.15, 5.83), rect(31.05 + side * 22.6, z, 1.1, 2.03)
    )
    shade = (
        1
        - 0.09 * np.clip((-edge + 0.12) * 4, 0, 1)
        - 0.19 * np.exp(-((edge / 0.22) ** 2))
    )
    img[1810:2496, :1170, :3] *= shade[:, :, None]
bake_covers(img, normal)
nmo.pixels.foreach_set(normal_pixels)
nmo.update()
nmo.file_format = "TIFF"
nmo.save(filepath=str(out / "Data/M343_NMO.tif"))

i.pixels.foreach_set(pix)
i.update()
i.file_format = "TIFF"
i.save(filepath=str(out / "Data/M343_BCR.tif"))


meshes = [o for o in s.objects if o.type == "MESH"]
mat = meshes[0].data.materials[0]
mat.name = "M343"
rot = Matrix.Rotation(math.pi, 4, "Z")
parts = {o.name: rot @ o.matrix_world for o in meshes}
raw = bpy.data.armatures.new("M343")
rig = bpy.data.objects.new("Rig", raw)
s.collection.objects.link(rig)
bpy.context.view_layer.objects.active = rig
bpy.ops.object.mode_set(mode="EDIT")
bones = {}
for n in [
    "Radio",
    "Channel",
    "Volume",
    "SwitchPack",
    "PTT",
    "CaptiveScrew",
    "BlockSelector",
    "Antenna",
]:
    b = raw.edit_bones.new("i_" + n.lower())
    bones[n] = b
    b.head = parts[n].translation
    b.tail = b.head + Vector((0, 0, 0.005))
    b.align_roll(Vector((0, -1, 0)))
    if n != "Radio":
        b.parent = bones["SwitchPack" if n in ("PTT", "CaptiveScrew") else "Radio"]
bpy.ops.object.mode_set(mode="OBJECT")
dg = bpy.context.evaluated_depsgraph_get()
exports = [rig]


# The flexible dark lip behind the pack joint follows the curved receiver shoulder.
# Two thin strips leave the contacts and captive screw accessible when opened.
def seal(side):
    bm = bmesh.new()
    line = (
        [(66.25, 1), (66.25, 20.8)]
        + [
            (
                46.45 + 19.8 * math.cos(math.radians(t)),
                20.8 + 19.8 * math.sin(math.radians(t)),
            )
            for t in range(4, 45, 4)
        ]
        + [(60.5, 34.75), (60.5, 110)]
    )
    last = None
    for x, z in line:
        ring = [
            bm.verts.new(((45 - x - d) * 0.001, side * y * 0.001, z * 0.001))
            for d, y in [(-0.68, 9.35), (0.95, 9.35), (0.95, 10.35), (-0.68, 10.35)]
        ]
        if last:
            for j in range(4):
                bm.faces.new((last[j - 1], last[j], ring[j], ring[j - 1]))
        else:
            bm.faces.new(ring)
        last = ring
    bm.faces.new(last[::-1])
    bmesh.ops.recalc_face_normals(bm, faces=list(bm.faces))
    me = bpy.data.meshes.new("Gasket")
    bm.to_mesh(me)
    bm.free()
    me.materials.append(mat)
    layer = me.uv_layers.new(name=meshes[0].data.uv_layers.active.name)
    for f in me.polygons:
        for j, k in enumerate(f.loop_indices):
            layer.data[k].uv = (
                (1680 + (j in [1, 2]) * 12) / 4096,
                1 - (3320 + (j // 2) * 12) / 4096,
            )
    obj = bpy.data.objects.new("Gasket", me)
    s.collection.objects.link(obj)
    obj.vertex_groups.new(name="i_switchpack").add(
        range(len(me.vertices)), 1, "REPLACE"
    )
    return obj


def close_receiver(lod):
    obs = []
    for o in meshes:
        if o.name == "Antenna":
            continue
        m = bpy.data.meshes.new_from_object(o.evaluated_get(dg))
        m.transform(parts[o.name])
        m.materials.clear()
        m.materials.append(mat)
        if o.name in ("Channel", "Volume"):
            prep_dial(m, o.name == "Channel")
        a = bpy.data.objects.new("part", m)
        s.collection.objects.link(a)
        a.vertex_groups.new(
            name="i_" + (o.name if o.name in bones else "Radio").lower()
        ).add(range(len(m.vertices)), 1, "REPLACE")
        bpy.context.view_layer.objects.active = a
        dec = a.modifiers.new("reduce", "DECIMATE")
        dec.ratio = [0.48, 0.18][lod]
        # At normal carry distance retain the skirt, flutes and button edges.
        if o.name in ("Channel", "Volume", "PTT"):
            dec.ratio = [1.0, 0.85][lod]
        if o.name in ("Radio", "SwitchPack"):
            dec.ratio = [0.72, 0.36][lod]
        src = a.copy()
        src.data = m.copy()
        s.collection.objects.link(src)
        src.modifiers.clear()
        bpy.ops.object.modifier_apply(modifier=dec.name)
        if o.name in ("Channel", "Volume"):
            # Recompute from the actual bevels. Nearest-face transfer can sample
            # the adjoining rib and pull a dark triangle across the flat cap.
            a.data.normals_split_custom_set([(0, 0, 0)] * len(a.data.loops))
            a.data.set_sharp_from_angle(angle=math.radians(48))
            for f in a.data.polygons:
                f.use_smooth = True
            weighted = a.modifiers.new("Dial face normals", "WEIGHTED_NORMAL")
            weighted.keep_sharp = True
            weighted.weight = 65
            bpy.ops.object.modifier_apply(modifier=weighted.name)
        else:
            dt = a.modifiers.new("Source normals", "DATA_TRANSFER")
            dt.object = src
            dt.use_loop_data = True
            dt.data_types_loops = {"CUSTOM_NORMAL"}
            dt.loop_mapping = "POLYINTERP_NEAREST"
            bpy.ops.object.modifier_apply(modifier=dt.name)
        if o.name in ("Radio", "SwitchPack"):
            bm = bmesh.new()
            bm.from_mesh(a.data)
            bm.normal_update()

            def plane(f):
                n = f.normal
                for j in range(3):
                    if abs(n[j]) > 0.99998:
                        return (j, n[j] > 0)

            hard = [
                e
                for e in bm.edges
                if len(e.link_faces) == 2
                and (
                    plane(e.link_faces[0]) != plane(e.link_faces[1])
                    or e.calc_face_angle() > 0.48
                )
            ]
            bmesh.ops.split_edges(bm, edges=hard)
            bm.to_mesh(a.data)
            bm.free()
            a.data.update()
            mesh = a.data
            normals = [tuple(n.vector) for n in mesh.corner_normals]
            for face in mesh.polygons:
                normal = face.normal
                if max(abs(normal.x), abs(normal.y), abs(normal.z)) > 0.99999:
                    for j in face.loop_indices:
                        normals[j] = tuple(normal)
            mesh.normals_split_custom_set(normals)
        bpy.data.objects.remove(src, do_unlink=True)
        obs.append(a)
    obs.extend([seal(-1), seal(1)])
    return obs


def check_corners(mesh):
    # Decimation can fold the UV of a tiny contact or transfer a perpendicular
    # normal from an adjacent wall. Repair only the affected triangle corners.
    normals = [n.vector.copy() for n in mesh.corner_normals]
    uv = mesh.uv_layers.active.data
    for face in mesh.polygons:
        a, b, c = face.loop_indices
        for k in (a, b, c):
            if normals[k].dot(face.normal) < .08:
                normals[k] = face.normal.copy()
        if abs((uv[b].uv - uv[a].uv).cross(uv[c].uv - uv[a].uv)) < 1e-13:
            center = (uv[a].uv + uv[b].uv + uv[c].uv) / 3
            uv[a].uv = center
            uv[b].uv = center + Vector((.001, 0))
            uv[c].uv = center + Vector((0, .001))
    mesh.normals_split_custom_set(normals)


for l in range(4):
    obs = close_receiver(l) if l < 2 else distant_receiver(l, mat)
    bpy.ops.object.select_all(action="DESELECT")
    bpy.context.view_layer.objects.active = obs[0]
    for a in obs:
        a.select_set(True)
    bpy.ops.object.join()
    a = bpy.context.view_layer.objects.active
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.mesh.quads_convert_to_tris(quad_method="BEAUTY", ngon_method="BEAUTY")
    bpy.ops.object.mode_set(mode="OBJECT")
    check_corners(a.data)
    a.name = "Radio_M343_LOD" + str(l)
    a.parent = rig
    a.modifiers.new("Rig", "ARMATURE").object = rig
    exports.append(a)
    print(a.name, len(a.data.loop_triangles))
bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.061))
c = bpy.context.object
c.name = "UBX_Radio_M343"
c.dimensions = (0.087, 0.025, 0.122)
bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
c["usage"] = "ItemFireView"
c.data.materials.append(bpy.data.materials.new("gadget_metal_D7AE19B4708E0F3D"))
bpy.ops.object.select_all(action="DESELECT")
for a in exports + [c]:
    a.select_set(True)
bpy.ops.export_scene.fbx(
    filepath=str(out / "Radio_M343.fbx"),
    use_selection=True,
    use_triangles=False,
    use_custom_props=True,
    add_leaf_bones=False,
    bake_anim=False,
    axis_forward="-Z",
    axis_up="Y",
    path_mode="RELATIVE",
)

bpy.ops.object.select_all(action="DESELECT")
for l in range(4):
    a = aerial(l, mat)
    print(a.name, len(a.data.loop_triangles))
bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.03))
c = bpy.context.object
c.name = "UBX_Antenna_M343"
c.dimensions = (0.011, 0.011, 0.06)
bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
c["usage"] = "ItemFireView"
c.data.materials.append(bpy.data.materials["gadget_metal_D7AE19B4708E0F3D"])
for l in range(4):
    bpy.data.objects["Antenna_M343_LOD" + str(l)].select_set(True)
bpy.ops.export_scene.fbx(
    filepath=str(out / "Antenna_M343.fbx"),
    use_selection=True,
    use_triangles=False,
    use_custom_props=True,
    add_leaf_bones=False,
    bake_anim=False,
    axis_forward="-Z",
    axis_up="Y",
    path_mode="RELATIVE",
)

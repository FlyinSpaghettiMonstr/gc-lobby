"""Build a portable Blender inspection copy from the two exported game meshes."""
import bpy
import math
import pathlib
import sys
from mathutils import Matrix, Vector

if not bpy.app.background:
    raise RuntimeError("Run in background mode to preserve the live Blender session")

source = pathlib.Path(bpy.data.filepath)
folder = source.parent / "Reforger"
dest = pathlib.Path(sys.argv[sys.argv.index("--") + 1]).resolve()
if dest.suffix.lower() != ".blend" or dest == source or dest.exists():
    raise ValueError("Supply a new .blend inspection path")
s = bpy.context.scene
s.frame_set(1)
s.name = "PRC-343  |  Inspection"
s.animation_data_clear()
s.timeline_markers.clear()
mat = bpy.data.objects["Radio"].data.materials[0]
mat.use_fake_user = True
for node in mat.node_tree.nodes:
    if node.type == "TEX_IMAGE" and node.image:
        old = node.image
        tex = bpy.data.images.load(str(folder / "Data" / (old.name.split(".")[0]+".tif")), check_existing=False)
        tex.alpha_mode = old.alpha_mode
        tex.colorspace_settings.name = old.colorspace_settings.name
        tex.pack()
        node.image = tex

# Keep the source light rig, world and packed-channel shader.
def collection(name, scene=s):
    group = bpy.data.collections.new(name)
    scene.collection.children.link(group)
    return group

def place(o, group):
    for col in list(o.users_collection):
        col.objects.unlink(o)
    group.objects.link(o)

oldgroups = list(bpy.data.collections)
studio = collection("Studio  |  Six area lights")
main = collection("LOD 0  |  Operator model")
for obj in list(s.objects):
    if obj.type == 'LIGHT':
        place(obj, studio)
    else:
        bpy.data.objects.remove(obj, do_unlink=True)
for col in oldgroups:
    bpy.data.collections.remove(col, do_unlink=True)
for a in list(bpy.data.actions):
    bpy.data.actions.remove(a)
for t in list(bpy.data.texts):
    bpy.data.texts.remove(t)
for f in ["Radio_M343", "Antenna_M343"]:
    bpy.ops.import_scene.fbx(filepath=str(folder / (f + ".fbx")), use_custom_normals=True,
                             ignore_leaf_bones=False)
rig = bpy.data.objects["Radio_M343_LOD0"].parent
rig.name = "343   Mechanism"
place(rig, main)
rig.data.display_type = "STICK"
rig.show_in_front = False
rig.hide_set(True)
studies = []
socket = Vector((.03445, .001, .11165))
for lod in range(4):
    radio, ant = [bpy.data.objects[name + "_M343_LOD" + str(lod)] for name in ("Radio","Antenna")]
    ant.location = socket
    for obj in (radio, ant):
        place(obj, main)
        obj.data.materials.clear()
        obj.data.materials.append(mat)
    studies.append((radio, ant))
for obj in list(s.objects):
    if obj.type == "MESH" and "_LOD" not in obj.name:
        bpy.data.objects.remove(obj, do_unlink=True)
bpy.context.view_layer.update()

def camera(name, group):
    cam = bpy.data.cameras.new(name)
    obj = bpy.data.objects.new(name, cam)
    group.objects.link(obj)
    cam.type = "ORTHO"
    cam.clip_start = .001
    cam.clip_end = 10
    cam.passepartout_alpha = 1.0
    return obj

def look(obj, target, direction, width):
    obj.location = Vector(target) + Vector(direction).normalized()*.45
    obj.rotation_euler = (Vector(target)-obj.location).to_track_quat('-Z','Y').to_euler()
    obj.data.ortho_scale = width

# Real meshes shown at equal scale. Link the same shader and geometry as the
# main scene so edits survive switching scenes.
compare = bpy.data.scenes.new("PRC-343  |  Four LODs")
compare.world = s.world
compare.collection.children.link(studio)
compare.unit_settings.system = s.unit_settings.system
compare.unit_settings.length_unit = s.unit_settings.length_unit
compare.camera = camera("LOD comparison", compare.collection)
look(compare.camera, (0,0,.085), (-.36,-1,.36),.508)
axis = compare.camera.rotation_euler.to_matrix() @ Vector((1,0,0))
for lod, pair in enumerate(studies):
    col = collection("LOD %d  |  %s triangles" % (lod, format(sum(len(o.data.loop_triangles) for o in pair),",")), compare)
    for obj in pair:
        clone = bpy.data.objects.new(obj.name + "  |  Comparison", obj.data)
        clone.matrix_world = obj.matrix_world.copy()
        clone.location += axis * ((lod-1.5)*.122)
        col.objects.link(clone)
        if lod:
            bpy.data.objects.remove(obj, do_unlink=True)
for sc in (s, compare):
    sc.render.engine = "CYCLES"
    sc.cycles.samples = 40
    sc.cycles.preview_samples = 10
    sc.cycles.use_denoising = True
    sc.cycles.use_preview_denoising = True
    sc.render.resolution_x, sc.render.resolution_y = (1600,1200) if sc == s else (2048,940)
    sc.render.resolution_percentage = 100
    sc.render.image_settings.file_format = "PNG"
    sc.render.use_compositing = False
    sc.render.film_transparent = False
    sc.render.filepath = "//Review/"
    sc.render.fps = 60
    sc.view_settings.view_transform = s.view_settings.view_transform
    sc.view_settings.look = s.view_settings.look
    sc.view_settings.exposure = s.view_settings.exposure

# Each camera marker is also a useful inspection stop. A free orbit remains
# available by leaving camera view in the normal Blender way.
def shot(frame, name, aim, direction, width):
    obj = camera(name, studio)
    look(obj, Vector(aim)*.001, direction, width*.001)
    mark = s.timeline_markers.new(name, frame=frame)
    mark.camera = obj
    return obj

hero = shot(1, "01   Assembled", (0,0,84), (-.35,-1,.54), 251)
shot(34, "02   Knobs", (6,0,125), (0,-1,.65), 66)
shot(100, "03   PTT and screw", (-11,0,73), (-1,-.47,.17), 208)
open_cam = shot(167, "04   Handle clear", (1,6,84), (-1,-.56,.25), 250)
shot(204, "05   Block selector", (-12,5,60), (-1,-.23,.05), 94)
shot(250, "06   Refit", (-8,4,74), (-1,-.49,.14), 210)
shot(315, "07   Identification", (0,0,84), (.32,1,.24), 250)
shot(364, "08   Top controls", (0,0,86), (-.15,-1,.72), 249)
s.camera = hero
s.frame_start, s.frame_end = 1, 408
s.use_preview_range = False

# Express the in-game parent-space mechanism in Blender's Z-up coordinates.
def ease(t):
    t = min(1, max(0, t))
    return t*t*(3-2*t)


def flip(t):
    release = ease(t/.29)
    rock = ease((t-.10)/.19)
    turn = ease((t-.16)/.76)
    wrap = ease((t-.25)/.56)
    seat = ease((t-.62)/.38)
    pivot = Vector((-.030, 0, .0555))
    center = pivot + Vector((-.013*release, 0, -.004*rock)) + Vector((0, .030, .005))*wrap
    held = Vector((-.011, .0254, .054))
    return (Matrix.Translation(center.lerp(held, seat)) @ Matrix.Rotation(-math.pi*turn, 4, 'Z')
            @ Matrix.Rotation(math.radians(5*(rock-wrap)), 4, 'Y') @ Matrix.Translation(-pivot))


def key(name, frame, rotation=0, axis='Z', travel=0, transform=None):
    bone = rig.pose.bones["i_" + name]
    rest = rig.matrix_world @ bone.bone.matrix_local
    if transform is None:
        pivot = rest.translation
        shift = Vector((travel*.001, 0, 0))
        transform = (Matrix.Translation(pivot + shift) @ Matrix.Rotation(math.radians(rotation), 4, axis)
                     @ Matrix.Translation(-pivot))
    previous = bone.rotation_quaternion.copy()
    bone.matrix_basis = rest.inverted() @ transform @ rest
    if previous.dot(bone.rotation_quaternion) < 0:
        bone.rotation_quaternion.negate()
    bone.keyframe_insert("location", frame=frame, group=name)
    bone.keyframe_insert("rotation_quaternion", frame=frame, group=name)


for i in range(5):
    key("volume", 35+i*6, -36*i)
for i in range(10):
    key("channel", 39+i*4, -22.5*i)
for frame, pressure in [(104,0),(109,1),(116,1),(120,0)]:
    key("ptt", frame, travel=.94*pressure)
for i in range(12):
    key("captivescrew", 127+i, -75*i/11, 'X', -1.2*min(1,i/9))
    key("captivescrew", 288+i, -75*(11-i)/11, 'X', -1.2*max(0,1-i/9))
for i in range(23):
    key("switchpack", 138+i, transform=flip(i/22))
    key("switchpack", 266+i, transform=flip(1-i/22))
for frame, position in [(210,0),(214,1),(227,1),(231,2)]:
    key("blockselector", frame, -22.5*position, 'X')
rig.animation_data.action.name = "343   Controls and switch pack"
for frame, caption in [(78,"CH 10   FULL"),(127,"Release"),(160,"Open"),(266,"Return"),(299,"Locked")]:
    s.timeline_markers.new(caption, frame=frame)
s.frame_set(175)
s.camera = open_cam
bpy.context.view_layer.update()
for screen in bpy.data.screens:
    for area in screen.areas:
        if area.type != 'VIEW_3D':
            continue
        space = area.spaces.active
        space.clip_start = .0005
        space.clip_end = 20
        space.overlay.show_overlays = False
        space.show_gizmo = False
        space.region_3d.view_location = (0.0, .006, .084)
        space.region_3d.view_rotation = open_cam.rotation_euler.to_quaternion()
        space.region_3d.view_distance = .28
        space.region_3d.view_perspective = "CAMERA"
        space.region_3d.view_camera_zoom = 22
        space.region_3d.view_camera_offset = (0,0)
        space.shading.type = 'MATERIAL'
        space.shading.use_scene_lights = True
        space.shading.use_scene_world = False
        space.shading.studiolight_intensity = 1.85
        space.shading.studiolight_background_alpha = 0
bpy.ops.object.select_all(action='DESELECT')
bpy.context.view_layer.objects.active = studies[0][0]
mat.use_fake_user = False
bpy.data.orphans_purge(do_recursive=True)
assert len([o for o in s.objects if o.type == 'MESH']) == 2
assert len([o for o in compare.objects if o.type == 'MESH']) == 8
assert all(node.image.packed_file for node in mat.node_tree.nodes if node.type == "TEX_IMAGE")
print("Open pack", rig.pose.bones['i_switchpack'].matrix.translation)
print("Cameras", s.camera.name, compare.camera.name)
print("LODs", [(o.name, len(o.data.loop_triangles)) for o in compare.objects if o.type=='MESH'])
bpy.ops.wm.save_as_mainfile(filepath=str(dest), compress=True)

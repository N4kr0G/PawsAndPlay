"""Low-poly art set for Paws & Play: volunteer outfit pieces, park props and stray animals.

Run headless (Blender 4.x / 5.x):
  blender -b --factory-startup -P Tools/blender/make_assets.py -- <output dir>
Writes one FBX per asset plus PawsAssets.blend into <output dir> (default: Art/ next to Tools/).

Conventions: metres, +X is the model's front, +Z up, origin on the ground (or at the attach point for
outfit pieces). Flat-shaded single-colour materials so the look matches the in-game prototype palette.
"""
import json
import math
import os
import sys

import bpy

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
OUT = os.path.abspath(argv[0]) if argv else os.path.join(os.path.dirname(__file__), "..", "..", "Art")
os.makedirs(OUT, exist_ok=True)

# ---------------------------------------------------------------------------------------------- helpers

COLORS = {
    "Orange": (1.0, 0.42, 0.08),
    "Cream": (0.95, 0.88, 0.72),
    "Dark": (0.04, 0.04, 0.045),
    "BagGreen": (0.10, 0.32, 0.14),
    "Bark": (0.20, 0.11, 0.05),
    "Leaf": (0.12, 0.40, 0.08),
    "LeafLight": (0.25, 0.55, 0.10),
    "WoodPlank": (0.45, 0.25, 0.10),
    "Metal": (0.10, 0.11, 0.12),
    "Bulb": (1.0, 0.85, 0.45),
    "Cardboard": (0.55, 0.38, 0.20),
    "Roof": (0.55, 0.12, 0.08),
    "BowlBlue": (0.10, 0.30, 0.75),
    "Water": (0.45, 0.75, 0.95),
    "BinGreen": (0.08, 0.30, 0.18),
    "Ginger": (0.90, 0.45, 0.12),
    "Grey": (0.45, 0.45, 0.48),
    "DogBrown": (0.45, 0.26, 0.12),
    "Pink": (0.95, 0.55, 0.60),
}
_mats = {}


def mat(name):
    if name not in _mats:
        m = bpy.data.materials.new(f"M_Paws_{name}")
        m.use_nodes = True
        bsdf = next(n for n in m.node_tree.nodes if n.type == "BSDF_PRINCIPLED")
        bsdf.inputs["Base Color"].default_value = (*COLORS[name], 1.0)
        bsdf.inputs["Roughness"].default_value = 0.8
        m.diffuse_color = (*COLORS[name], 1.0)
        _mats[name] = m
    return _mats[name]


def finish(obj, color):
    obj.data.materials.clear()
    obj.data.materials.append(mat(color))
    for p in obj.data.polygons:
        p.use_smooth = False
    return obj


def box(size, loc, color, rot=(0, 0, 0)):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc, rotation=rot)
    o = bpy.context.active_object
    o.scale = size
    return finish(o, color)


def cyl(r, depth, loc, color, rot=(0, 0, 0), verts=12, r2=None):
    if r2 is None:
        bpy.ops.mesh.primitive_cylinder_add(vertices=verts, radius=r, depth=depth, location=loc, rotation=rot)
    else:
        bpy.ops.mesh.primitive_cone_add(vertices=verts, radius1=r, radius2=r2, depth=depth, location=loc, rotation=rot)
    return finish(bpy.context.active_object, color)


def ball(r, loc, color, scale=(1, 1, 1), subdiv=2):
    bpy.ops.mesh.primitive_ico_sphere_add(subdivisions=subdiv, radius=r, location=loc)
    o = bpy.context.active_object
    o.scale = scale
    return finish(o, color)


def cone(r, depth, loc, color, rot=(0, 0, 0), verts=6):
    bpy.ops.mesh.primitive_cone_add(vertices=verts, radius1=r, radius2=0, depth=depth, location=loc, rotation=rot)
    return finish(bpy.context.active_object, color)


def paw(center, axis, size, color):
    """Paw print on a surface: one pad + four toes. axis 'x' = on a face looking along X."""
    cx, cy, cz = center
    toes = [(-0.55, 0.75), (-0.2, 1.05), (0.2, 1.05), (0.55, 0.75)]
    parts = [ball(size * 0.55, (cx, cy, cz), color, (0.35, 1.0, 0.85), 1)]
    for u, v in toes:
        parts.append(ball(size * 0.22, (cx, cy + u * size, cz + v * size), color, (0.35, 1, 1), 1))
    return parts


def build(name, parts):
    """Join parts into one object named SM_<name>, apply transforms, keep origin at world 0."""
    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    o = bpy.context.active_object
    o.name = o.data.name = f"SM_{name}"
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    bpy.context.scene.cursor.location = (0, 0, 0)
    bpy.ops.object.origin_set(type="ORIGIN_CURSOR")
    return o


def export(o):
    bpy.ops.object.select_all(action="DESELECT")
    o.select_set(True)
    bpy.context.view_layer.objects.active = o
    path = os.path.join(OUT, f"{o.name}.fbx")
    bpy.ops.export_scene.fbx(
        filepath=path, use_selection=True, object_types={"MESH"}, apply_unit_scale=True,
        apply_scale_options="FBX_SCALE_UNITS", axis_forward="X", axis_up="Z", bake_space_transform=True,
        mesh_smooth_type="FACE", add_leaf_bones=False, path_mode="AUTO",
    )
    print(f"PAWS exported {path} dims={tuple(round(d, 3) for d in o.dimensions)}")


# ---------------------------------------------------------------------------------------------- assets

def volunteer_cap():
    # Origin = where it sits on the head; brim points along +X. The lower half hides inside the head.
    p = [ball(0.115, (0, 0, 0.0), "Orange", (1.0, 0.95, 0.62), 2)]
    brim = cyl(0.11, 0.012, (0.10, 0, 0.005), "Orange", verts=16)
    brim.scale = (1.0, 0.95, 1.0)
    p.append(brim)
    p.append(ball(0.018, (0, 0, 0.072), "Orange", subdiv=1))  # button on top
    p += paw((0.104, 0, 0.035), "x", 0.03, "Cream")
    return build("VolunteerCap", p)


def kibble_backpack():
    # Origin = the side resting on the back; the bag extends towards -X.
    p = [box((0.16, 0.30, 0.36), (-0.08, 0, 0), "BagGreen")]
    p.append(box((0.06, 0.31, 0.12), (-0.10, 0, 0.14), "BagGreen"))  # flap
    p.append(box((0.04, 0.22, 0.14), (-0.17, 0, -0.08), "BagGreen"))  # front pocket
    p += paw((-0.192, 0, -0.08), "x", 0.045, "Cream")
    p.append(cyl(0.03, 0.06, (-0.08, 0, 0.21), "Orange", verts=8))   # kibble scoop handle
    return build("KibbleBackpack", p)


def tree():
    p = [cyl(0.15, 2.2, (0, 0, 1.1), "Bark", verts=8, r2=0.10)]
    p.append(ball(1.0, (0, 0, 2.6), "Leaf", (1, 1, 0.9), 1))
    p.append(ball(0.75, (0.45, 0.35, 3.2), "LeafLight", subdiv=1))
    p.append(ball(0.65, (-0.4, -0.3, 3.3), "Leaf", subdiv=1))
    return build("ParkTree", p)


def bench():
    p = []
    for i in range(3):
        p.append(box((0.12, 1.6, 0.04), (0.12 * i - 0.12, 0, 0.45), "WoodPlank"))
    for i in range(2):
        p.append(box((0.03, 1.6, 0.11), (-0.22, 0, 0.62 + 0.14 * i), "WoodPlank", rot=(0, math.radians(-12), 0)))
    for y in (-0.7, 0.7):
        p.append(box((0.42, 0.05, 0.05), (0, y, 0.40), "Metal"))
        p.append(box((0.05, 0.05, 0.43), (0.16, y, 0.215), "Metal"))
        p.append(box((0.05, 0.05, 0.80), (-0.18, y, 0.40), "Metal"))
    return build("ParkBench", p)


def street_lamp():
    p = [cyl(0.06, 3.2, (0, 0, 1.6), "Metal", verts=8)]
    p.append(cyl(0.14, 0.15, (0, 0, 0.075), "Metal", verts=8))
    p.append(box((0.6, 0.05, 0.05), (0.27, 0, 3.15), "Metal"))
    p.append(cyl(0.16, 0.18, (0.55, 0, 3.06), "Metal", verts=8, r2=0.05))
    p.append(ball(0.09, (0.55, 0, 2.97), "Bulb", subdiv=1))
    return build("StreetLamp", p)


def cat_house():
    p = [box((0.6, 0.55, 0.42), (0, 0, 0.21), "Cardboard")]
    roof = cone(0.52, 0.30, (0, 0, 0.57), "Roof", rot=(0, 0, math.radians(45)), verts=4)
    roof.scale = (1.0, 0.95, 1.0)
    p.append(roof)
    p.append(cyl(0.12, 0.02, (0.301, 0, 0.18), "Dark", rot=(0, math.radians(90), 0), verts=12))  # door
    p += paw((0.302, 0.18, 0.30), "x", 0.035, "Cream")
    return build("CatHouse", p)


def water_bowl():
    p = [cyl(0.15, 0.07, (0, 0, 0.035), "BowlBlue", verts=16, r2=0.12)]
    p.append(cyl(0.12, 0.01, (0, 0, 0.066), "Water", verts=16))
    return build("WaterBowl", p)


def trash_bin():
    p = [cyl(0.24, 0.8, (0, 0, 0.40), "BinGreen", verts=10, r2=0.27)]
    p.append(cyl(0.29, 0.05, (0, 0, 0.82), "BinGreen", verts=10))
    p.append(box((0.05, 0.16, 0.04), (0, 0, 0.865), "Metal"))
    return build("TrashBin", p)


def cat(fur, name):
    # Sitting cat facing +X, about 45 cm tall.
    p = [ball(0.13, (0, 0, 0.13), fur, (1.1, 0.9, 1.15), 2)]            # haunches
    p.append(ball(0.09, (0.05, 0, 0.25), fur, (0.9, 0.85, 1.1), 2))       # chest
    p.append(ball(0.085, (0.08, 0, 0.36), fur, subdiv=2))                  # head
    for y in (-0.045, 0.045):
        p.append(cone(0.035, 0.07, (0.07, y, 0.44), fur, verts=4))         # ears
        p.append(ball(0.012, (0.155, y * 0.6, 0.375), "Dark", subdiv=1))   # eyes
        p.append(cyl(0.022, 0.16, (0.10, y * 1.2, 0.08), fur, verts=6))     # front legs
    p.append(ball(0.012, (0.165, 0, 0.35), "Pink", subdiv=1))              # nose
    p.append(cyl(0.022, 0.30, (-0.16, 0.06, 0.08), fur, rot=(math.radians(80), 0, math.radians(20)), verts=6))  # tail
    return build(name, p)


def dog():
    # Standing dog facing +X, about 60 cm tall.
    p = [ball(0.18, (0, 0, 0.36), "DogBrown", (1.5, 0.75, 0.75), 2)]     # body
    p.append(ball(0.11, (0.30, 0, 0.50), "DogBrown", subdiv=2))           # head
    p.append(ball(0.06, (0.40, 0, 0.47), "Cream", (1.2, 0.9, 0.8), 1))     # snout
    p.append(ball(0.022, (0.47, 0, 0.49), "Dark", subdiv=1))               # nose
    for y in (-0.075, 0.075):
        p.append(ball(0.045, (0.27, y * 1.15, 0.50), "Dark", (0.5, 0.4, 1.3), 1))  # floppy ears
        p.append(ball(0.014, (0.39, y * 0.55, 0.54), "Dark", subdiv=1))           # eyes
        for x in (0.16, -0.16):
            p.append(cyl(0.035, 0.26, (x, y, 0.13), "DogBrown", verts=6))         # legs
    p.append(ball(0.09, (0.12, 0, 0.30), "Cream", (1.2, 0.7, 0.6), 1))    # chest patch
    p.append(cyl(0.025, 0.22, (-0.30, 0, 0.47), "DogBrown", rot=(0, math.radians(-45), 0), verts=6))  # tail
    return build("StrayDog", p)


bpy.ops.wm.read_factory_settings(use_empty=True)
# Colours for Tools/import_art.py, which builds the Unreal materials from them (slot names = M_Paws_<key>).
with open(os.path.join(OUT, "palette.json"), "w", encoding="utf-8") as f:
    json.dump(COLORS, f, indent=1)
assets = [
    volunteer_cap(), kibble_backpack(), tree(), bench(), street_lamp(), cat_house(), water_bowl(), trash_bin(),
    cat("Ginger", "StrayCat_Ginger"), cat("Grey", "StrayCat_Grey"), dog(),
]
# Exports use the world origin as pivot, so export before spreading them out for the .blend.
for o in assets:
    export(o)
for i, o in enumerate(assets):
    o.location.x = i * 2.5
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(OUT, "PawsAssets.blend"))
print("PAWS done", len(assets))

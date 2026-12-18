"""Import every Art/*.fbx (made by Tools/blender/make_assets.py) into /Game/PawsAndPlay/Meshes.

Run (editor closed):
  UnrealEditor-Cmd.exe <path>/PawsAndPlay.uproject -run=pythonscript -script="<path>/Tools/import_art.py" -unattended -nullrhi
Re-running replaces the meshes in place, so references in the map stay valid.

The FBX files are in metres, so meshes are imported at x100 (Unreal centimetres). Materials are not taken
from the FBX: each slot is named M_Paws_<Colour> and gets a material instance of the level-prototyping
M_Solid built from Art/palette.json, which keeps the art in the same flat style as the rest of the level.
"""
import glob
import json
import os

import unreal

ART = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "Art")
DEST = "/Game/PawsAndPlay/Meshes"
MAT_DEST = "/Game/PawsAndPlay/Materials/Art"
SOLID = "/Game/LevelPrototyping/Materials/M_Solid"
NO_COLLISION = {"SM_VolunteerCap", "SM_KibbleBackpack"}  # worn by the player
GLOW = {"Bulb"}  # emissive-looking colours get a little less roughness

palette = json.load(open(os.path.join(ART, "palette.json"), encoding="utf-8"))
lib = unreal.MaterialEditingLibrary
tools = unreal.AssetToolsHelpers.get_asset_tools()


def palette_material(colour):
    name = f"MI_Art_{colour}"
    path = f"{MAT_DEST}/{name}"
    if unreal.EditorAssetLibrary.does_asset_exist(path):
        mi = unreal.load_asset(path)
    else:
        mi = tools.create_asset(name, MAT_DEST, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    lib.set_material_instance_parent(mi, unreal.load_asset(SOLID))
    r, g, b = palette[colour]
    lib.set_material_instance_vector_parameter_value(mi, "Base Color", unreal.LinearColor(r=r, g=g, b=b, a=1.0))
    lib.set_material_instance_scalar_parameter_value(mi, "Roughness", 0.4 if colour in GLOW else 0.85)
    lib.update_material_instance(mi)
    unreal.EditorAssetLibrary.save_loaded_asset(mi)
    return mi


tasks = []
for fbx in sorted(glob.glob(os.path.join(ART, "SM_*.fbx"))):
    name = os.path.splitext(os.path.basename(fbx))[0]
    opts = unreal.FbxImportUI()
    opts.import_mesh = True
    opts.import_as_skeletal = False
    opts.import_materials = False
    opts.import_textures = False
    opts.import_animations = False
    opts.static_mesh_import_data.combine_meshes = True
    opts.static_mesh_import_data.import_uniform_scale = 100.0
    opts.static_mesh_import_data.auto_generate_collision = name not in NO_COLLISION
    opts.static_mesh_import_data.generate_lightmap_u_vs = True

    t = unreal.AssetImportTask()
    t.filename = fbx
    t.destination_path = DEST
    t.destination_name = name
    t.replace_existing = True
    t.automated = True
    t.save = False
    t.options = opts
    tasks.append(t)

tools.import_asset_tasks(tasks)

for t in tasks:
    mesh = unreal.load_asset(f"{DEST}/{t.destination_name}")
    for i, slot in enumerate(mesh.static_materials):
        colour = str(slot.material_slot_name).replace("M_Paws_", "").split(".")[0]
        if colour in palette:
            mesh.set_material(i, palette_material(colour))
    if t.destination_name in NO_COLLISION:
        unreal.EditorStaticMeshLibrary.remove_collisions(mesh)
    unreal.EditorAssetLibrary.save_loaded_asset(mesh)
    b = mesh.get_bounding_box()
    unreal.log_warning(f"PAWS_IMPORT {t.destination_name} size=({b.max.x - b.min.x:.0f},{b.max.y - b.min.y:.0f},{b.max.z - b.min.z:.0f})cm")

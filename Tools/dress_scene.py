"""Dress ThirdPersonMap as a warm "neighbourhood feeding spot" instead of the grey template.

Run (editor closed):
  UnrealEditor-Cmd.exe <path>/PawsAndPlay.uproject -run=pythonscript -script="<path>/Tools/dress_scene.py" -unattended -nullrhi

Safe to re-run: material instances are updated in place, and every actor this script spawns carries the
tag "PawsDressing" and is deleted before being spawned again. Existing template actors are only recoloured.
"""
import math
import unreal

MAP = "/Game/ThirdPerson/Maps/ThirdPersonMap"
MAT_DIR = "/Game/PawsAndPlay/Materials"
TAG = "PawsDressing"

GRID_PARENT = "/Game/LevelPrototyping/Materials/M_PrototypeGrid"
SOLID_PARENT = "/Game/LevelPrototyping/Materials/M_Solid"

ORANGE_TEXT = unreal.Color(r=255, g=140, b=40, a=255)


def lc(r, g, b):
    return unreal.LinearColor(r=r, g=g, b=b, a=1.0)


def rot(yaw=0.0, pitch=0.0):
    return unreal.Rotator(roll=0.0, pitch=pitch, yaw=yaw)


# name -> (parent, {vector params}, {scalar params})
PALETTE = {
    # Floor: grass green with a soft grid so distances stay readable.
    "MI_Paws_Grass": (GRID_PARENT, {
        "SurfaceColor": lc(0.05, 0.11, 0.03), "TopSurfaceColor": lc(0.05, 0.11, 0.03),
        "GridColor": lc(0.035, 0.08, 0.02), "TopGridColor": lc(0.035, 0.08, 0.02),
        "SubGridColor": lc(0.045, 0.10, 0.028), "TopSubGridGridColor": lc(0.045, 0.10, 0.028),
    }, {"Grid Size": 200.0}),
    # Outer walls: terracotta.
    "MI_Paws_Wall": (GRID_PARENT, {
        "SurfaceColor": lc(0.22, 0.08, 0.04), "TopSurfaceColor": lc(0.26, 0.11, 0.06),
        "GridColor": lc(0.15, 0.05, 0.025), "TopGridColor": lc(0.18, 0.07, 0.035),
        "SubGridColor": lc(0.19, 0.07, 0.035), "TopSubGridGridColor": lc(0.22, 0.095, 0.05),
    }, {}),
    # Platforms, ramps, curves: warm sandstone.
    "MI_Paws_Stone": (GRID_PARENT, {
        "SurfaceColor": lc(0.13, 0.10, 0.07), "TopSurfaceColor": lc(0.17, 0.13, 0.09),
        "GridColor": lc(0.09, 0.07, 0.045), "TopGridColor": lc(0.12, 0.09, 0.06),
        "SubGridColor": lc(0.11, 0.085, 0.06), "TopSubGridGridColor": lc(0.15, 0.11, 0.075),
    }, {}),
    # Former blue cubes: cardboard boxes (shelters street animals use).
    "MI_Paws_Cardboard": (SOLID_PARENT, {"Base Color": lc(0.28, 0.17, 0.08)}, {"Roughness": 0.9}),
    # Feeder: wood stand, steel hopper and bowl, orange lid.
    "MI_Paws_Wood": (SOLID_PARENT, {"Base Color": lc(0.30, 0.15, 0.06)}, {"Roughness": 0.8}),
    "MI_Paws_Steel": (SOLID_PARENT, {"Base Color": lc(0.30, 0.31, 0.33)}, {"Metallic": 0.3, "Roughness": 0.55}),
    "MI_Paws_Orange": (SOLID_PARENT, {"Base Color": lc(1.0, 0.45, 0.10)}, {"Roughness": 0.6}),
}

RECOLOR = {
    "MI_PrototypeGrid_Gray": None,      # decided per actor: floor vs walls
    "MI_PrototypeGrid_TopDark": "MI_Paws_Stone",
    "MI_Solid_Blue": "MI_Paws_Cardboard",
}

log = []


def make_material_instances():
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    lib = unreal.MaterialEditingLibrary
    mats = {}
    for name, (parent_path, vectors, scalars) in PALETTE.items():
        path = f"{MAT_DIR}/{name}"
        if unreal.EditorAssetLibrary.does_asset_exist(path):
            mi = unreal.load_asset(path)
        else:
            mi = tools.create_asset(name, MAT_DIR, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
        lib.set_material_instance_parent(mi, unreal.load_asset(parent_path))
        for k, v in vectors.items():
            lib.set_material_instance_vector_parameter_value(mi, k, v)
        for k, v in scalars.items():
            lib.set_material_instance_scalar_parameter_value(mi, k, v)
        lib.update_material_instance(mi)
        unreal.EditorAssetLibrary.save_loaded_asset(mi)
        mats[name] = mi
    return mats


def load_all_actors():
    unreal.EditorLoadingAndSavingUtils.load_map(MAP)
    descs = unreal.WorldPartitionBlueprintLibrary.get_actor_descs()
    unreal.WorldPartitionBlueprintLibrary.load_actors([d.guid for d in descs])
    return unreal.get_editor_subsystem(unreal.EditorActorSubsystem)


def recolor(actors, mats):
    for a in actors:
        if not isinstance(a, unreal.StaticMeshActor) or a.actor_has_tag(TAG):
            continue
        comp = a.static_mesh_component
        for i, m in enumerate(comp.get_materials()):
            if m is None or m.get_name() not in RECOLOR:
                continue
            base = m.get_name()
            target = RECOLOR[base]
            if base == "MI_PrototypeGrid_Gray":
                # The big flat slab is the floor; the tall thin slabs are the outer walls.
                target = "MI_Paws_Grass" if a.get_actor_scale3d().z < 1.0 else "MI_Paws_Wall"
            a.modify()
            comp.set_material(i, mats[target])
            log.append(f"recolor {a.get_actor_label()} {base} -> {target}")


def spawn_mesh(actors_sub, label, mesh_path, loc, yaw=0.0, scale=(1, 1, 1), mat=None, collide=True):
    a = actors_sub.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(*loc), rot(yaw))
    a.set_actor_label(label)
    a.tags = [TAG]
    a.static_mesh_component.set_static_mesh(unreal.load_asset(mesh_path))
    a.set_actor_scale3d(unreal.Vector(*scale))
    if mat is not None:
        a.static_mesh_component.set_material(0, mat)
    if not collide:
        a.static_mesh_component.set_collision_enabled(unreal.CollisionEnabled.NO_COLLISION)
    return a


def spawn_text(actors_sub, label, text, loc, yaw, size):
    a = actors_sub.spawn_actor_from_class(unreal.TextRenderActor, unreal.Vector(*loc), rot(yaw))
    a.set_actor_label(label)
    a.tags = [TAG]
    t = a.text_render
    t.set_text(text)
    t.set_world_size(size)
    t.set_horizontal_alignment(unreal.HorizTextAligment.EHTA_CENTER)
    t.set_text_render_color(ORANGE_TEXT)
    return a


def dress(actors_sub, actors, mats):
    # Remove what a previous run spawned.
    for a in actors:
        if a.actor_has_tag(TAG):
            actors_sub.destroy_actor(a)

    start = next(a for a in actors if isinstance(a, unreal.PlayerStart))
    s_loc, s_yaw = start.get_actor_location(), start.get_actor_rotation().yaw
    log.append(f"player start {s_loc} yaw={s_yaw}")
    fx, fy = math.cos(math.radians(s_yaw)), math.sin(math.radians(s_yaw))
    rx, ry = -fy, fx

    def ahead(f, r, z):
        return (s_loc.x + fx * f + rx * r, s_loc.y + fy * f + ry * r, z)

    face_player = s_yaw + 180.0  # sign looks back at the spawn point

    # Feeding spot, straight ahead of the player and a bit to the right: the in-game twin of the real feeder.
    cyl = "/Engine/BasicShapes/Cylinder"
    cube = "/Engine/BasicShapes/Cube"
    spawn_mesh(actors_sub, "Feeder_Stand", cube, ahead(900, 250, 50), s_yaw, (0.7, 0.7, 1.0), mats["MI_Paws_Wood"])
    spawn_mesh(actors_sub, "Feeder_Hopper", cyl, ahead(900, 250, 160), 0, (0.55, 0.55, 1.2), mats["MI_Paws_Steel"])
    spawn_mesh(actors_sub, "Feeder_Lid", cyl, ahead(900, 250, 222), 0, (0.62, 0.62, 0.06), mats["MI_Paws_Orange"])
    spawn_mesh(actors_sub, "Feeder_Bowl", cyl, ahead(820, 250, 4), 0, (0.5, 0.5, 0.08), mats["MI_Paws_Steel"])
    spawn_mesh(actors_sub, "Feeder_BowlFood", cyl, ahead(820, 250, 8), 0, (0.4, 0.4, 0.04), mats["MI_Paws_Wood"], collide=False)
    spawn_text(actors_sub, "Feeder_Sign", "MAMA NOKTASI", ahead(890, 250, 300), face_player, 60)
    light = actors_sub.spawn_actor_from_class(unreal.PointLight, unreal.Vector(*ahead(650, 250, 220)), rot())
    light.set_actor_label("Feeder_Light")
    light.tags = [TAG]
    light.point_light_component.set_intensity(120)
    light.point_light_component.set_attenuation_radius(450)
    light.point_light_component.set_light_color(lc(1.0, 0.7, 0.4))

    # Greenery and rocks along the outer walls (arena interior is roughly x 100..2900, y 100..3300).
    bush = "/Game/StarterContent/Props/SM_Bush"
    rock = "/Game/StarterContent/Props/SM_Rock"
    for i, x in enumerate(range(300, 2900, 500)):
        spawn_mesh(actors_sub, f"Bush_S{i}", bush, (x, 230, 0), x % 360, (1.4, 1.4, 1.4))
        spawn_mesh(actors_sub, f"Bush_N{i}", bush, (x + 200, 3270, 0), (x * 7) % 360, (1.4, 1.4, 1.4))
    for i, (x, y) in enumerate([(2780, 400), (2780, 3000), (250, 3050), (2700, 1700)]):
        spawn_mesh(actors_sub, f"Rock{i}", rock, (x, y, 0), i * 77, (0.5, 0.5, 0.5))

    park_set(actors_sub, ahead, face_player)


ART = "/Game/PawsAndPlay/Meshes"


def park_set(actors_sub, ahead, face_player):
    """Blender-made park props (Tools/blender/make_assets.py) and the strays waiting at the feeder."""
    if not unreal.EditorAssetLibrary.does_asset_exist(f"{ART}/SM_ParkTree"):
        log.append("park set skipped: run Tools/import_art.py first")
        return

    def prop(label, mesh, loc, yaw=0.0, scale=1.0):
        return spawn_mesh(actors_sub, label, f"{ART}/{mesh}", loc, yaw, (scale, scale, scale))

    for i, (x, y) in enumerate([(400, 520), (2640, 460), (420, 2980), (2450, 3120), (520, 1750)]):
        prop(f"Tree{i}", "SM_ParkTree", (x, y, 0), i * 53.0, 1.0 + 0.12 * (i % 3))
    prop("Bench0", "SM_ParkBench", (1000, 380, 0), 90.0)
    prop("Bench1", "SM_ParkBench", (380, 1350, 0), 0.0)
    prop("TrashBin0", "SM_TrashBin", (1180, 360, 0))
    for i, (x, y, yaw) in enumerate([(700, 700, 45.0), (700, 2650, -45.0), (1560, 1150, 0.0)]):
        prop(f"Lamp{i}", "SM_StreetLamp", (x, y, 0), yaw)
    prop("CatHouse0", "SM_CatHouse", (2760, 1120, 0), 180.0)
    prop("CatHouse1", "SM_CatHouse", (2760, 1480, 0), 180.0)

    # Strays gathered around the feeder bowl, looking back towards the player's spawn.
    bowl = ahead(820, 250, 0)
    prop("WaterBowl0", "SM_WaterBowl", (bowl[0] - 40, bowl[1] + 130, 0))
    animal_cls = unreal.load_class(None, "/Script/PawsAndPlay.StrayAnimal")
    strays = [("SM_StrayCat_Ginger", 60, -110, -25), ("SM_StrayCat_Grey", -10, 150, 20),
              ("SM_StrayDog", -150, -20, 0), ("SM_StrayCat_Grey", 900, -150, 10)]
    for i, (mesh, dx, dy, dyaw) in enumerate(strays):
        a = actors_sub.spawn_actor_from_class(animal_cls, unreal.Vector(bowl[0] + dx, bowl[1] + dy, 0),
                                              rot(face_player + dyaw))
        a.set_actor_label(f"Stray{i}_{mesh[3:]}")
        a.tags = [TAG]
        a.get_editor_property("mesh").set_static_mesh(unreal.load_asset(f"{ART}/{mesh}"))
    log.append("park set placed")


def retitle_template_text(actors):
    for a in actors:
        if isinstance(a, unreal.TextRenderActor) and not a.actor_has_tag(TAG):
            a.modify()
            a.text_render.set_text("PAWS & PLAY")
            a.text_render.set_text_render_color(ORANGE_TEXT)
            log.append("template text -> PAWS & PLAY")


def golden_hour(actors):
    for a in actors:
        if isinstance(a, unreal.DirectionalLight):
            a.modify()
            a.set_actor_rotation(rot(yaw=-35.0, pitch=-38.0), False)
            c = a.light_component
            c.set_intensity(3.0)
            c.set_light_color(lc(1.0, 0.82, 0.62))
            log.append(f"sun -> {a.get_actor_rotation()}")


mats = make_material_instances()
actors_sub = load_all_actors()
actors = actors_sub.get_all_level_actors()
recolor(actors, mats)
retitle_template_text(actors)
golden_hour(actors)
dress(actors_sub, actors, mats)
# Save only the map and its external actors (materials were saved above); saving every dirty
# package would also re-save untouched engine-fixed-up assets such as the Mannequin animations.
ok = unreal.EditorLevelLibrary.save_current_level()
log.append(f"saved={ok}")
unreal.log_warning("PAWS_DRESS\n" + "\n".join(log))

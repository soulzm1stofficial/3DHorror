"""Generate original stylized FBX assets for the Jovian Drift: The Last Stream engine prototypes."""

from pathlib import Path

import bpy


ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "Unreal" / "LostSignal" / "Content" / "Generated"


def material(name, color, metallic=0.0, roughness=0.65, emission=0.0):
    mat = bpy.data.materials.new(name)
    mat.diffuse_color = (*color, 1.0)
    mat.use_nodes = True
    shader = mat.node_tree.nodes.get("Principled BSDF")
    shader.inputs["Base Color"].default_value = (*color, 1.0)
    shader.inputs["Metallic"].default_value = metallic
    shader.inputs["Roughness"].default_value = roughness
    if emission:
        shader.inputs["Emission Color"].default_value = (*color, 1.0)
        shader.inputs["Emission Strength"].default_value = emission
    return mat


def add_material(obj, mat):
    obj.data.materials.append(mat)
    return obj


def cube(name, location, scale, mat, bevel=0.0):
    bpy.ops.mesh.primitive_cube_add(size=1.0, location=location)
    obj = bpy.context.object
    obj.name = name
    obj.dimensions = scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    add_material(obj, mat)
    if bevel:
        modifier = obj.modifiers.new("SoftEdges", "BEVEL")
        modifier.width = bevel
        modifier.segments = 2
        obj.modifiers.new("WeightedNormals", "WEIGHTED_NORMAL")
    return obj


def sphere(name, location, scale, mat):
    bpy.ops.mesh.primitive_uv_sphere_add(segments=16, ring_count=10, location=location)
    obj = bpy.context.object
    obj.name = name
    obj.scale = scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    add_material(obj, mat)
    for polygon in obj.data.polygons:
        polygon.use_smooth = True
    return obj


def cylinder(name, location, radius, depth, mat, vertices=12):
    bpy.ops.mesh.primitive_cylinder_add(vertices=vertices, radius=radius, depth=depth, location=location)
    obj = bpy.context.object
    obj.name = name
    add_material(obj, mat)
    return obj


def cone(name, location, radius, depth, mat, vertices=9):
    bpy.ops.mesh.primitive_cone_add(vertices=vertices, radius1=radius, radius2=0.0, depth=depth, location=location)
    obj = bpy.context.object
    obj.name = name
    add_material(obj, mat)
    return obj


def torus(name, location, major_radius, minor_radius, mat):
    bpy.ops.mesh.primitive_torus_add(
        major_radius=major_radius,
        minor_radius=minor_radius,
        major_segments=32,
        minor_segments=8,
        location=location,
    )
    obj = bpy.context.object
    obj.name = name
    add_material(obj, mat)
    return obj


def export_asset(name, objects):
    bpy.ops.object.select_all(action="DESELECT")
    for obj in objects:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = objects[0]
    if len(objects) > 1:
        bpy.ops.object.join()
    combined = bpy.context.object
    combined.name = name
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    bpy.ops.export_scene.fbx(
        filepath=str(OUTPUT / f"{name}.fbx"),
        use_selection=True,
        object_types={"MESH"},
        apply_unit_scale=True,
        global_scale=100.0,
        apply_scale_options="FBX_SCALE_ALL",
        axis_forward="-Z",
        axis_up="Y",
        path_mode="AUTO",
    )
    bpy.data.objects.remove(combined, do_unlink=True)


def build_tree():
    bark = material("Bark_Dark", (0.16, 0.095, 0.06))
    pine = material("Pine_DeepGreen", (0.055, 0.19, 0.105), roughness=0.9)
    objects = [cylinder("Tree_Trunk", (0, 0, 1.8), 0.28, 3.6, bark, 8)]
    objects.extend([
        cone("Tree_Crown_Lower", (0, 0, 3.4), 1.65, 3.2, pine),
        cone("Tree_Crown_Middle", (0, 0, 4.65), 1.3, 2.8, pine),
        cone("Tree_Crown_Top", (0, 0, 5.7), 0.9, 2.3, pine),
    ])
    export_asset("SM_ForestTree", objects)


def build_tag_steak():
    red = material("Steak_Coral", (0.94, 0.25, 0.13), roughness=0.38, emission=0.12)
    gold = material("Grill_Gold", (1.0, 0.68, 0.24), metallic=0.35)
    objects = [cylinder("Tag_Pedestal", (0, 0, 0.12), 0.78, 0.24, gold)]
    objects.extend([
        sphere("Steak_Token", (0, 0, 0.94), (0.65, 0.42, 0.3), red),
        cube("Steak_GrillMark_A", (-0.18, 0, 0.94), (0.07, 0.78, 0.48), gold, 0.025),
        cube("Steak_GrillMark_B", (0.18, 0, 0.94), (0.07, 0.78, 0.48), gold, 0.025),
    ])
    export_asset("SM_Tag_CruzSteak", objects)


def build_tag_snack():
    orange = material("Snack_Orange", (1.0, 0.55, 0.12), roughness=0.42, emission=0.1)
    cream = material("Snack_Cream", (1.0, 0.9, 0.64))
    objects = [cylinder("Tag_Pedestal", (0, 0, 0.12), 0.78, 0.24, cream)]
    objects.extend([
        cube("Snack_Box", (0, 0, 0.88), (0.82, 0.62, 0.9), orange, 0.09),
        cube("Snack_Band", (0, -0.02, 0.9), (0.87, 0.66, 0.14), cream, 0.025),
        sphere("Snack_Bite_A", (-0.18, -0.34, 0.9), (0.08, 0.04, 0.08), orange),
        sphere("Snack_Bite_B", (0.18, -0.34, 0.9), (0.08, 0.04, 0.08), orange),
    ])
    export_asset("SM_Tag_CaseOh", objects)


def build_tag_replay():
    red = material("Replay_Red", (0.98, 0.12, 0.22), roughness=0.34, emission=0.5)
    pale = material("Replay_Glow", (1.0, 0.72, 0.72), emission=0.7)
    objects = [cylinder("Tag_Pedestal", (0, 0, 0.12), 0.78, 0.24, red)]
    objects.append(sphere("Replay_Core", (0, 0, 0.92), (0.43, 0.43, 0.43), red))
    for index in range(3):
        objects.append(cube(
            f"Speed_Streak_{index}",
            (-0.72 - index * 0.08, 0, 0.6 + index * 0.23),
            (0.48, 0.07, 0.055),
            pale,
            0.02,
        ))
    export_asset("SM_Tag_IShowSpeed", objects)


def build_tag_obby():
    blue = material("Obby_Blue", (0.2, 0.42, 0.96), roughness=0.35, emission=0.18)
    ice = material("Obby_Ice", (0.7, 0.86, 1.0), metallic=0.15)
    objects = [cylinder("Tag_Pedestal", (0, 0, 0.12), 0.78, 0.24, blue)]
    objects.extend([
        cube("Obby_Core", (0, 0, 0.94), (0.55, 0.55, 0.55), blue, 0.04),
        cube("Obby_Face", (0, -0.285, 0.94), (0.22, 0.05, 0.16), ice, 0.015),
        cube("Obby_Step_A", (-0.53, 0.28, 0.32), (0.42, 0.4, 0.18), ice, 0.025),
        cube("Obby_Step_B", (0.02, 0.28, 0.49), (0.42, 0.4, 0.18), blue, 0.025),
        cube("Obby_Step_C", (0.55, 0.28, 0.66), (0.42, 0.4, 0.18), ice, 0.025),
    ])
    export_asset("SM_Tag_KreekCraft", objects)


def build_exit_beacon():
    green = material("Beacon_Green", (0.12, 0.9, 0.42), metallic=0.2, roughness=0.24, emission=1.2)
    dark = material("Beacon_Base", (0.08, 0.18, 0.12), metallic=0.4)
    objects = [
        cylinder("Beacon_Base", (0, 0, 0.16), 1.4, 0.32, dark, 16),
        cylinder("Beacon_Column", (0, 0, 1.1), 0.2, 1.7, green, 12),
        sphere("Beacon_Core", (0, 0, 2.1), (0.55, 0.55, 0.55), green),
        cube("Beacon_Fin_A", (0.75, 0, 1.15), (0.1, 0.14, 1.25), green, 0.025),
        cube("Beacon_Fin_B", (-0.75, 0, 1.15), (0.1, 0.14, 1.25), green, 0.025),
    ]
    export_asset("SM_ExitBeacon", objects)


def build_entity_pale_listener():
    ash = material("Listener_Ash", (0.62, 0.58, 0.53), roughness=0.88)
    eye = material("Listener_Eye", (0.8, 0.13, 0.18), roughness=0.22, emission=1.5)
    objects = [
        sphere("Listener_Torso", (0, 0, 1.15), (0.52, 0.36, 1.0), ash),
        sphere("Listener_Head", (0, 0, 2.25), (0.39, 0.34, 0.42), ash),
        sphere("Listener_Eye_L", (-0.16, -0.3, 2.28), (0.11, 0.06, 0.07), eye),
        sphere("Listener_Eye_R", (0.16, -0.3, 2.28), (0.11, 0.06, 0.07), eye),
        cone("Listener_Feeler_L", (-0.22, 0, 2.95), 0.11, 0.95, ash),
        cone("Listener_Feeler_R", (0.22, 0, 2.95), 0.11, 0.95, ash),
    ]
    export_asset("SM_Entity_PaleListener", objects)


def build_entity_wire_saint():
    wire = material("WireSaint_Metal", (0.17, 0.24, 0.2), metallic=0.68, roughness=0.4)
    signal = material("WireSaint_Signal", (0.63, 0.88, 0.61), emission=0.7)
    objects = [
        sphere("WireSaint_Core", (0, 0, 1.25), (0.68, 0.45, 0.92), wire),
        sphere("WireSaint_Head", (0, 0, 2.35), (0.35, 0.32, 0.39), wire),
        sphere("WireSaint_Eye", (0, -0.31, 2.38), (0.13, 0.06, 0.08), signal),
        torus("WireSaint_Cable_Lower", (0, 0, 0.78), 0.8, 0.045, signal),
        torus("WireSaint_Cable_Middle", (0, 0, 1.38), 0.92, 0.04, wire),
        torus("WireSaint_Cable_Upper", (0, 0, 1.95), 0.72, 0.04, signal),
    ]
    for side in (-1, 1):
        objects.append(cylinder("WireSaint_CableArm", (side * 0.82, 0, 1.28), 0.075, 1.15, wire, 8))
    export_asset("SM_Entity_WireSaint", objects)


def build_entity_crawlspace():
    hide = material("Crawlspace_Hide", (0.15, 0.19, 0.22), roughness=0.92)
    eye = material("Crawlspace_Eyes", (0.88, 0.16, 0.12), roughness=0.2, emission=1.2)
    objects = [
        sphere("Crawlspace_Body", (0, 0, 0.62), (1.0, 0.62, 0.42), hide),
        sphere("Crawlspace_Head", (0, -0.52, 0.72), (0.48, 0.42, 0.38), hide),
        sphere("Crawlspace_Eye_L", (-0.2, -0.89, 0.76), (0.09, 0.045, 0.07), eye),
        sphere("Crawlspace_Eye_R", (0.2, -0.89, 0.76), (0.09, 0.045, 0.07), eye),
    ]
    for side in (-1, 1):
        for fore in (-1, 1):
            objects.append(cylinder(
                "Crawlspace_Leg",
                (side * 0.82, fore * 0.34, 0.34),
                0.09,
                1.05,
                hide,
                7,
            ))
    export_asset("SM_Entity_Crawlspace", objects)


def build_rocket():
    hull = material("Rocket_Hull", (0.54, 0.5, 0.49), metallic=0.62, roughness=0.3)
    warning = material("Rocket_Warning", (0.7, 0.12, 0.16), metallic=0.25, emission=0.2)
    engine = material("Rocket_Engine", (0.11, 0.14, 0.17), metallic=0.72)
    objects = [
        cylinder("Rocket_Body", (0, 0, 2.55), 0.68, 4.8, hull, 16),
        cone("Rocket_Nose", (0, 0, 5.35), 0.68, 1.0, hull, 16),
        cylinder("Rocket_Engine", (0, 0, 0.18), 0.46, 0.52, engine, 14),
        cube("Rocket_Fin_L", (-0.76, 0, 1.2), (0.22, 0.16, 1.45), warning, 0.04),
        cube("Rocket_Fin_R", (0.76, 0, 1.2), (0.22, 0.16, 1.45), warning, 0.04),
    ]
    export_asset("SM_Jovian_EscapeRocket", objects)


def build_relay_console():
    metal = material("Relay_Metal", (0.14, 0.18, 0.21), metallic=0.72)
    signal = material("Relay_Signal", (0.38, 0.83, 0.6), emission=1.1)
    objects = [
        cube("Relay_Base", (0, 0, 0.48), (1.45, 0.9, 0.95), metal, 0.08),
        cube("Relay_Screen", (0, -0.49, 0.72), (0.86, 0.06, 0.5), signal, 0.025),
        torus("Relay_Ring", (0, 0, 1.55), 0.75, 0.055, signal),
        cylinder("Relay_Pedestal", (0, 0, 0.08), 0.84, 0.16, metal, 16),
    ]
    export_asset("SM_Jovian_RelayConsole", objects)


def main():
    OUTPUT.mkdir(parents=True, exist_ok=True)
    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete(use_global=False)
    build_tree()
    build_tag_steak()
    build_tag_snack()
    build_tag_replay()
    build_tag_obby()
    build_exit_beacon()
    build_entity_pale_listener()
    build_entity_wire_saint()
    build_entity_crawlspace()
    build_rocket()
    build_relay_console()
    print(f"Jovian Drift FBX assets exported to: {OUTPUT}")


if __name__ == "__main__":
    main()

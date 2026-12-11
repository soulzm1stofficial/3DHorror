extends Node3D

const PLAYER_SCRIPT = preload("res://scripts/player.gd")
const TAG_SCRIPT = preload("res://scripts/signal_tag.gd")
const BEACON_SCRIPT = preload("res://scripts/beacon.gd")
const MIMIC_SCRIPT = preload("res://scripts/mimic.gd")

var player: CharacterBody3D
var recovered := 0
var exit_unlocked := false
var finished := false
var status_label: Label
var progress_label: Label
var flash_overlay: ColorRect


func _ready() -> void:
    _configure_input()
    _build_world()
    _build_hud()
    _spawn_player()
    _spawn_tags()
    _spawn_beacon()
    _spawn_mimic()
    Input.mouse_mode = Input.MOUSE_MODE_CAPTURED


func _configure_input() -> void:
    _bind_key(&"move_forward", KEY_W)
    _bind_key(&"move_back", KEY_S)
    _bind_key(&"move_left", KEY_A)
    _bind_key(&"move_right", KEY_D)
    _bind_key(&"sprint", KEY_SHIFT)
    _bind_key(&"jump", KEY_SPACE)
    _bind_key(&"interact", KEY_E)
    _bind_key(&"flashlight", KEY_F)


func _bind_key(action: StringName, keycode: int) -> void:
    if not InputMap.has_action(action):
        InputMap.add_action(action)
    var event := InputEventKey.new()
    event.physical_keycode = keycode
    InputMap.action_add_event(action, event)


func _build_world() -> void:
    var environment := Environment.new()
    environment.background_mode = Environment.BG_COLOR
    environment.background_color = Color(0.012, 0.014, 0.021)
    environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
    environment.ambient_light_color = Color(0.32, 0.3, 0.36)
    environment.ambient_light_energy = 0.34
    environment.fog_enabled = true
    environment.fog_light_color = Color(0.06, 0.025, 0.04)
    environment.fog_density = 0.012
    var world_environment := WorldEnvironment.new()
    world_environment.environment = environment
    add_child(world_environment)

    var moonlight := DirectionalLight3D.new()
    moonlight.rotation_degrees = Vector3(-28.0, -24.0, 0.0)
    moonlight.light_color = Color(0.66, 0.56, 0.61)
    moonlight.light_energy = 0.28
    add_child(moonlight)

    var floor_body := StaticBody3D.new()
    floor_body.name = "ForestFloor"
    add_child(floor_body)
    var floor_mesh := MeshInstance3D.new()
    var plane := PlaneMesh.new()
    plane.size = Vector2(120.0, 120.0)
    floor_mesh.mesh = plane
    var floor_material := StandardMaterial3D.new()
    floor_material.albedo_color = Color(0.07, 0.11, 0.08)
    floor_mesh.material_override = floor_material
    floor_body.add_child(floor_mesh)
    var floor_collision := CollisionShape3D.new()
    var floor_shape := BoxShape3D.new()
    floor_shape.size = Vector3(120.0, 0.4, 120.0)
    floor_collision.shape = floor_shape
    floor_collision.position.y = -0.2
    floor_body.add_child(floor_collision)

    _add_station_wall(Vector3(0, 3, 58), Vector3(116, 6, 1))
    _add_station_wall(Vector3(-58, 3, 0), Vector3(1, 6, 116))
    _add_station_wall(Vector3(58, 3, 0), Vector3(1, 6, 116))
    _add_station_wall(Vector3(-40, 3, -58), Vector3(36, 6, 1))
    _add_station_wall(Vector3(40, 3, -58), Vector3(36, 6, 1))

    var window_blocker := StaticBody3D.new()
    window_blocker.position = Vector3(0, 3, -58)
    var window_collision := CollisionShape3D.new()
    var window_shape := BoxShape3D.new()
    window_shape.size = Vector3(44, 5.5, 0.8)
    window_collision.shape = window_shape
    window_blocker.add_child(window_collision)
    add_child(window_blocker)

    var glass := MeshInstance3D.new()
    var glass_mesh := BoxMesh.new()
    glass_mesh.size = Vector3(43, 4.8, 0.12)
    glass.mesh = glass_mesh
    glass.position = Vector3(0, 3.1, -57.45)
    var glass_material := StandardMaterial3D.new()
    glass_material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
    glass_material.albedo_color = Color(0.22, 0.15, 0.19, 0.19)
    glass_material.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
    glass.material_override = glass_material
    add_child(glass)

    for wall_x in [-20.0, 20.0]:
        for wall_z in [-39.0, -3.0, 38.0]:
            _add_station_wall(Vector3(wall_x, 3, wall_z), Vector3(0.8, 6.2, 30))
    for wall_z in [-16.0, 16.0]:
        for wall_x in [-40.0, 0.0, 40.0]:
            _add_station_wall(Vector3(wall_x, 3, wall_z), Vector3(30, 6.2, 0.8))

    for light_x in [-43.0, -2.0, 43.0]:
        for light_z in [-43.0, -5.0, 34.0]:
            var lamp := OmniLight3D.new()
            lamp.position = Vector3(light_x, 5.3, light_z)
            lamp.light_color = Color(0.72, 0.83, 0.76)
            lamp.light_energy = 0.55
            lamp.omni_range = 19.0
            add_child(lamp)

    var planet := MeshInstance3D.new()
    var planet_mesh := SphereMesh.new()
    planet_mesh.radius = 24.0
    planet_mesh.height = 48.0
    planet.mesh = planet_mesh
    planet.position = Vector3(0, 24, -132)
    var planet_material := StandardMaterial3D.new()
    planet_material.albedo_color = Color(0.53, 0.25, 0.19)
    planet_material.emission_enabled = true
    planet_material.emission = Color(0.2, 0.07, 0.045)
    planet_material.emission_energy_multiplier = 0.45
    planet.material_override = planet_material
    add_child(planet)


func _add_station_wall(position: Vector3, size: Vector3) -> void:
    var wall := StaticBody3D.new()
    wall.position = position
    var wall_mesh := MeshInstance3D.new()
    var box := BoxMesh.new()
    box.size = size
    wall_mesh.mesh = box
    var wall_material := StandardMaterial3D.new()
    wall_material.albedo_color = Color(0.22, 0.2, 0.22)
    wall_material.metallic = 0.18
    wall_material.roughness = 0.82
    wall_mesh.material_override = wall_material
    wall.add_child(wall_mesh)
    var collision := CollisionShape3D.new()
    var shape := BoxShape3D.new()
    shape.size = size
    collision.shape = shape
    wall.add_child(collision)
    add_child(wall)


func _build_hud() -> void:
    var layer := CanvasLayer.new()
    add_child(layer)
    progress_label = Label.new()
    progress_label.position = Vector2(22, 18)
    progress_label.add_theme_font_size_override("font_size", 20)
    layer.add_child(progress_label)

    status_label = Label.new()
    status_label.position = Vector2(22, 52)
    status_label.add_theme_font_size_override("font_size", 15)
    status_label.text = "Recover five memory beacons. The Obby Mimic is hiding among them."
    layer.add_child(status_label)

    var controls := Label.new()
    controls.position = Vector2(22, 82)
    controls.add_theme_font_size_override("font_size", 13)
    controls.text = "WASD move  |  Shift sprint  |  Space jump  |  F flashlight  |  E interact  |  Esc mouse"
    layer.add_child(controls)

    flash_overlay = ColorRect.new()
    flash_overlay.color = Color(0.2, 1.0, 0.6, 0.0)
    flash_overlay.mouse_filter = Control.MOUSE_FILTER_IGNORE
    flash_overlay.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
    layer.add_child(flash_overlay)


func _spawn_player() -> void:
    player = CharacterBody3D.new()
    player.name = "Player"
    player.set_script(PLAYER_SCRIPT)
    player.set("game", self)
    add_child(player)
    player.position = Vector3(0.0, 0.0, 50.0)


func _spawn_tags() -> void:
    var tags := [
        {"name": "IShowSpeed", "color": Color(1.0, 0.24, 0.31), "position": Vector3(-29, 0, -34)},
        {"name": "CaseOh", "color": Color(1.0, 0.73, 0.28), "position": Vector3(29, 0, -34)},
        {"name": "KreekCraft", "color": Color(0.35, 0.55, 1.0), "position": Vector3(0, 0, 5)},
        {"name": "Cruz", "color": Color(1.0, 0.36, 0.23), "position": Vector3(-29, 0, 39)},
        {"name": "Steak", "color": Color(0.86, 0.25, 0.34), "position": Vector3(29, 0, 40)}
    ]
    for tag_data in tags:
        var tag := StaticBody3D.new()
        tag.set_script(TAG_SCRIPT)
        tag.set("game", self)
        tag.set("tag_name", tag_data["name"])
        tag.set("tag_color", tag_data["color"])
        tag.position = tag_data["position"]
        add_child(tag)


func _spawn_beacon() -> void:
    var beacon := StaticBody3D.new()
    beacon.name = "ExitBeacon"
    beacon.set_script(BEACON_SCRIPT)
    beacon.set("game", self)
    beacon.position = Vector3(0.0, 0.0, 46.0)
    add_child(beacon)


func _spawn_mimic() -> void:
    var mimic := CharacterBody3D.new()
    mimic.name = "KreekCraftObbyMimic"
    mimic.set_script(MIMIC_SCRIPT)
    mimic.set("game", self)
    mimic.set("player", player)
    mimic.position = Vector3(0.0, 0.0, 12.0)
    add_child(mimic)


func collect_tag(tag_name: String) -> void:
    recovered += 1
    status_label.text = "%s signal tag recovered." % tag_name
    if recovered >= 5:
        exit_unlocked = true
        status_label.text = "All five memories recovered. Reach the launch dock."
        signal_flash(Color(0.35, 1.0, 0.56, 0.22))
    _update_progress()


func try_exit() -> void:
    if exit_unlocked:
        finished = true
        status_label.text = "SIGNAL RESTORED — you made it out. Press R to play again."
        Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
    else:
        status_label.text = "The rocket is locked. Recover all five memory beacons."


func notify_player(message: String) -> void:
    status_label.text = message


func signal_flash(color: Color) -> void:
    flash_overlay.color = Color(color.r, color.g, color.b, 0.0)
    var tween := create_tween()
    tween.tween_property(flash_overlay, "color", color, 0.07)
    tween.tween_property(flash_overlay, "color", Color(color.r, color.g, color.b, 0.0), 0.32)


func _update_progress() -> void:
    progress_label.text = "MEMORY BEACONS  %d / 5" % recovered

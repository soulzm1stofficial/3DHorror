extends CharacterBody3D

@export var chase_speed := 2.8
@export var gravity := 16.0

var game: Node
var player: CharacterBody3D
var revealed := false
var hit_timer := 0.0
var lure: Node3D
var creature: Node3D
var elapsed := 0.0


func _ready() -> void:
    var collision := CollisionShape3D.new()
    var capsule := CapsuleShape3D.new()
    capsule.radius = 0.52
    capsule.height = 2.2
    collision.shape = capsule
    collision.position.y = 1.1
    add_child(collision)

    lure = Node3D.new()
    add_child(lure)
    var base := MeshInstance3D.new()
    var cylinder := CylinderMesh.new()
    cylinder.top_radius = 0.55
    cylinder.bottom_radius = 0.72
    cylinder.height = 0.22
    base.mesh = cylinder
    base.position.y = 0.12
    var base_material := StandardMaterial3D.new()
    base_material.albedo_color = Color(0.12, 0.22, 0.15)
    base.material_override = base_material
    lure.add_child(base)
    var fake_signal := MeshInstance3D.new()
    var crystal := PrismMesh.new()
    crystal.size = Vector3(0.55, 0.72, 0.55)
    fake_signal.mesh = crystal
    fake_signal.position.y = 1.1
    var fake_material := StandardMaterial3D.new()
    fake_material.albedo_color = Color(0.4, 1.0, 0.67)
    fake_material.emission_enabled = true
    fake_material.emission = Color(0.15, 1.0, 0.45)
    fake_material.emission_energy_multiplier = 1.7
    fake_signal.material_override = fake_material
    lure.add_child(fake_signal)

    creature = Node3D.new()
    creature.visible = false
    add_child(creature)
    var body := MeshInstance3D.new()
    var body_mesh := BoxMesh.new()
    body_mesh.size = Vector3(1.15, 1.45, 0.9)
    body.mesh = body_mesh
    body.position.y = 1.18
    var body_material := StandardMaterial3D.new()
    body_material.albedo_color = Color(0.19, 0.3, 0.78)
    body_material.emission_enabled = true
    body_material.emission = Color(0.12, 0.24, 0.8)
    body_material.emission_energy_multiplier = 0.55
    body.material_override = body_material
    creature.add_child(body)

    for side in [-1.0, 1.0]:
        var eye := MeshInstance3D.new()
        var eye_mesh := SphereMesh.new()
        eye_mesh.radius = 0.12
        eye.mesh = eye_mesh
        eye.position = Vector3(side * 0.25, 1.38, 0.48)
        var eye_material := StandardMaterial3D.new()
        eye_material.albedo_color = Color(0.85, 0.94, 1.0)
        eye_material.emission_enabled = true
        eye_material.emission = Color(0.3, 0.55, 1.0)
        eye_material.emission_energy_multiplier = 1.8
        eye.material_override = eye_material
        creature.add_child(eye)

    add_to_group("interactable")


func _process(delta: float) -> void:
    elapsed += delta
    if not revealed:
        lure.position.y = sin(elapsed * 2.0) * 0.08
        lure.rotate_y(delta * 0.45)
    else:
        creature.position.y = sin(elapsed * 7.0) * 0.045


func _physics_process(delta: float) -> void:
    hit_timer = maxf(0.0, hit_timer - delta)
    if player == null:
        return
    var offset := player.global_position - global_position
    offset.y = 0.0
    var distance := offset.length()
    if not revealed and distance < 8.5:
        _reveal()
    if not revealed:
        return

    var direction := offset.normalized()
    var player_camera := player.get("camera") as Camera3D
    if player_camera == null:
        return
    var forward := -player_camera.global_basis.z
    forward.y = 0.0
    var shining := bool(player.get("flashlight_on")) and distance < 11.0 and forward.normalized().dot(direction) > 0.55
    if shining:
        velocity.x = -direction.x * chase_speed * 0.45
        velocity.z = -direction.z * chase_speed * 0.45
    else:
        velocity.x = direction.x * chase_speed
        velocity.z = direction.z * chase_speed
    if not is_on_floor():
        velocity.y -= gravity * delta
    else:
        velocity.y = 0.0
    move_and_slide()

    if distance < 1.55 and not shining and hit_timer <= 0.0:
        hit_timer = 1.1
        player.call("take_damage", "KreekCraft's Obby Mimic")


func interact(_interacting_player: Node) -> void:
    _reveal()


func _reveal() -> void:
    if revealed:
        return
    revealed = true
    lure.visible = false
    creature.visible = true
    game.call("signal_flash", Color(0.3, 0.55, 1.0, 0.3))
    game.call("notify_player", "MIMIC REVEALED - KreekCraft's fictional Obby Mimic is chasing you!")

extends StaticBody3D

var game: Node
var orb: MeshInstance3D
var beacon_light: OmniLight3D
var elapsed := 0.0


func _ready() -> void:
    var base := MeshInstance3D.new()
    var cylinder := CylinderMesh.new()
    cylinder.top_radius = 1.1
    cylinder.bottom_radius = 1.35
    cylinder.height = 0.35
    base.mesh = cylinder
    base.position.y = 0.18
    var base_material := StandardMaterial3D.new()
    base_material.albedo_color = Color(0.08, 0.16, 0.1)
    base.material_override = base_material
    add_child(base)

    orb = MeshInstance3D.new()
    var sphere := SphereMesh.new()
    sphere.radius = 0.55
    orb.mesh = sphere
    orb.position.y = 1.8
    var glow := StandardMaterial3D.new()
    glow.albedo_color = Color(0.25, 1.0, 0.52)
    glow.emission_enabled = true
    glow.emission = Color(0.15, 1.0, 0.44)
    glow.emission_energy_multiplier = 2.0
    orb.material_override = glow
    add_child(orb)

    beacon_light = OmniLight3D.new()
    beacon_light.position.y = 2.1
    beacon_light.light_color = Color(0.22, 1.0, 0.5)
    beacon_light.omni_range = 16.0
    beacon_light.light_energy = 0.0
    add_child(beacon_light)

    var collision := CollisionShape3D.new()
    var shape := SphereShape3D.new()
    shape.radius = 1.6
    collision.shape = shape
    collision.position.y = 1.0
    add_child(collision)


func _process(delta: float) -> void:
    elapsed += delta
    orb.rotate_y(delta * 0.7)
    if game.get("exit_unlocked"):
        beacon_light.light_energy = 2.4 + sin(elapsed * 3.0) * 0.3


func interact(_player: Node) -> void:
    game.call("try_exit")

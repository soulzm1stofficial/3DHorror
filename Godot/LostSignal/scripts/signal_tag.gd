extends StaticBody3D

var game: Node
var tag_name := "Unknown"
var tag_color := Color(0.4, 1.0, 0.62)
var orb: MeshInstance3D
var elapsed := 0.0


func _ready() -> void:
    var pedestal := MeshInstance3D.new()
    var cylinder := CylinderMesh.new()
    cylinder.top_radius = 0.55
    cylinder.bottom_radius = 0.7
    cylinder.height = 0.24
    pedestal.mesh = cylinder
    pedestal.position.y = 0.12
    var base_material := StandardMaterial3D.new()
    base_material.albedo_color = tag_color.darkened(0.55)
    pedestal.material_override = base_material
    add_child(pedestal)

    orb = MeshInstance3D.new()
    var sphere := SphereMesh.new()
    sphere.radius = 0.38
    sphere.height = 0.76
    orb.mesh = sphere
    orb.position.y = 1.15
    var orb_material := StandardMaterial3D.new()
    orb_material.albedo_color = tag_color
    orb_material.emission_enabled = true
    orb_material.emission = tag_color
    orb_material.emission_energy_multiplier = 1.6
    orb.material_override = orb_material
    add_child(orb)

    var collision := CollisionShape3D.new()
    var shape := SphereShape3D.new()
    shape.radius = 0.9
    collision.shape = shape
    collision.position.y = 0.9
    add_child(collision)


func _process(delta: float) -> void:
    elapsed += delta
    orb.position.y = 1.15 + sin(elapsed * 2.4) * 0.12
    orb.rotate_y(delta * 0.85)


func interact(_player: Node) -> void:
    game.call("collect_tag", tag_name)
    queue_free()

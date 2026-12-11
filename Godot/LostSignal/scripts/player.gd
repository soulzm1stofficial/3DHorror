extends CharacterBody3D

@export var walk_speed := 5.2
@export var sprint_speed := 8.0
@export var jump_velocity := 5.2
@export var gravity := 16.0
@export var mouse_sensitivity := 0.002

var game: Node
var camera: Camera3D
var flashlight: SpotLight3D
var flashlight_on := false
var stamina := 100.0
var health := 3
var hit_cooldown := 0.0


func _ready() -> void:
    var capsule := CollisionShape3D.new()
    var capsule_shape := CapsuleShape3D.new()
    capsule_shape.radius = 0.34
    capsule_shape.height = 1.8
    capsule.shape = capsule_shape
    capsule.position.y = 0.9
    add_child(capsule)

    camera = Camera3D.new()
    camera.position.y = 1.58
    camera.current = true
    add_child(camera)

    flashlight = SpotLight3D.new()
    flashlight.position = Vector3(0.18, -0.12, 0.0)
    flashlight.spot_range = 22.0
    flashlight.spot_angle = 34.0
    flashlight.light_energy = 5.0
    flashlight.visible = false
    camera.add_child(flashlight)


func _unhandled_input(event: InputEvent) -> void:
    if event is InputEventMouseMotion and Input.mouse_mode == Input.MOUSE_MODE_CAPTURED:
        rotate_y(-event.relative.x * mouse_sensitivity)
        camera.rotation.x = clampf(camera.rotation.x - event.relative.y * mouse_sensitivity, -1.35, 1.35)
    elif event is InputEventKey and event.pressed and not event.echo:
        if event.keycode == KEY_ESCAPE:
            Input.mouse_mode = Input.MOUSE_MODE_VISIBLE if Input.mouse_mode == Input.MOUSE_MODE_CAPTURED else Input.MOUSE_MODE_CAPTURED
        elif event.keycode == KEY_F:
            flashlight_on = not flashlight_on
            flashlight.visible = flashlight_on
        elif event.keycode == KEY_E:
            _interact()
        elif event.keycode == KEY_R and (health <= 0 or bool(game.get("finished"))):
            get_tree().reload_current_scene()


func _physics_process(delta: float) -> void:
    if health <= 0 or bool(game.get("finished")):
        return
    hit_cooldown = maxf(0.0, hit_cooldown - delta)
    if not is_on_floor():
        velocity.y -= gravity * delta
    elif Input.is_action_just_pressed("jump"):
        velocity.y = jump_velocity

    var input_axis := Vector2(
        Input.get_action_strength("move_right") - Input.get_action_strength("move_left"),
        Input.get_action_strength("move_back") - Input.get_action_strength("move_forward")
    )
    var direction := (transform.basis * Vector3(input_axis.x, 0.0, input_axis.y)).normalized()
    var sprinting := Input.is_action_pressed("sprint") and stamina > 0.0 and direction.length_squared() > 0.0
    var speed := sprint_speed if sprinting else walk_speed
    if sprinting:
        stamina = maxf(0.0, stamina - 28.0 * delta)
    else:
        stamina = minf(100.0, stamina + 18.0 * delta)

    velocity.x = direction.x * speed
    velocity.z = direction.z * speed
    move_and_slide()


func _interact() -> void:
    var start := camera.global_position
    var end := start - camera.global_basis.z * 4.5
    var query := PhysicsRayQueryParameters3D.create(start, end)
    query.exclude = [self]
    var hit := get_world_3d().direct_space_state.intersect_ray(query)
    if hit.is_empty():
        return
    var target: Object = hit["collider"]
    if target.has_method("interact"):
        target.call("interact", self)


func take_damage(monster_name: String) -> void:
    if hit_cooldown > 0.0 or health <= 0:
        return
    hit_cooldown = 1.1
    health -= 1
    game.call("signal_flash", Color(1.0, 0.08, 0.18, 0.26))
    if health <= 0:
        game.call("notify_player", "Signal lost. Press R to try again.")
        Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
    else:
        game.call("notify_player", "%s hit you. Use the flashlight and run!" % monster_name)

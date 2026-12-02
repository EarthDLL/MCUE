extends CharacterBody3D

@onready var camera: Camera3D = $Camera3D

const SPEED = 15.0

func _input(event: InputEvent) -> void:
	if event is InputEventMouseMotion:
		camera.rotation.x -= event.relative.y / 130.0
		camera.rotation.y -= event.relative.x / 130.0 

func _physics_process(_delta: float) -> void:
	var input_dir := Input.get_vector("Left", "Right","Forward", "Backword")
	var direction := (transform.basis * Vector3(input_dir.x, 0, input_dir.y)).normalized()
	if input_dir.length_squared() > 0.001:
		# 以相机的水平朝向（yaw）为基准旋转输入
		var yaw := camera.global_rotation.y
		direction = Vector3(input_dir.x, 0.0, input_dir.y).rotated(Vector3.UP, yaw).normalized()
		velocity.x = direction.x * SPEED
		velocity.z = direction.z * SPEED
	else:
		velocity.x = 0.0
		velocity.z = 0.0
		
	input_dir = Input.get_vector("Down", "Up", "ui_up", "ui_down")
	direction = (transform.basis * Vector3(input_dir.x, 0, input_dir.y)).normalized()
	if direction:
		velocity.y = direction.x * SPEED
	else:
		velocity.y = 0
	
	
	move_and_slide()

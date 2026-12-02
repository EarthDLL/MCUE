extends Client

# Called when the node enters the scene tree for the first time.
func init() -> void:
	#DisplayServer.mouse_set_mode(DisplayServer.MOUSE_MODE_CAPTURED)
	pass
	
func _input(event: InputEvent) -> void:
	if event is InputEventKey:
		if event.keycode == KEY_ESCAPE:
			DisplayServer.mouse_set_mode(DisplayServer.MOUSE_MODE_VISIBLE)

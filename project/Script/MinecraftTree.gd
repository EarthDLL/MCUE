extends SceneTree
class_name MinecraftTree

func _initialize() -> void:
	var debug : PackedScene = load("res://Scenes/debugger.tscn")
	if(is_instance_valid(root)):
		root.add_child(debug.instantiate())

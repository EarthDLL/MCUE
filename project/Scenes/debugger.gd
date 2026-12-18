extends Control


func _physics_process(delta: float) -> void:
	$Label.text = "FPS:" + str(Performance.get_monitor(Performance.TIME_FPS))
	

func _on_button_pressed() -> void:
	if(FileAccess.file_exists("user://log.log")):
		OS.shell_open(ProjectSettings.globalize_path("user://log.log"))

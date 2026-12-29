extends Button
@export var action: StringName = &"attack"

func _on_button_down() -> void:
	Input.action_press(action)


func _on_button_up() -> void:
	Input.action_release(action)

func _exit_tree() -> void:
	# clean up on destruct
	Input.action_release(action)

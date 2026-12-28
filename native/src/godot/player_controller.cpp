#include "player_controller.hpp"
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/variant/vector2.hpp>

namespace fractured_worlds
{
    void PlayerController::_bind_methods() {}

    void PlayerController::_physics_process(double)
    {
        // read horizontal direction
        const godot::Vector2 direction =
            godot::Input::get_singleton()->get_vector(
                godot::StringName{"ui_left"},
                godot::StringName{"ui_right"},
                godot::StringName{"ui_up"},
                godot::StringName{"ui_down"});

        constexpr float speed = 3.0F;
        set_velocity(godot::Vector3{
            // x
            direction.x * speed,
            // y
            0.0F,
            // z
            direction.y * speed});
        move_and_slide();
    }
}
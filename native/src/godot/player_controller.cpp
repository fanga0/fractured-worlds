#include "player_controller.hpp"
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace fractured_worlds
{
    void PlayerController::_bind_methods() {}

    void PlayerController::_physics_process(double)
    {
        // read horizontal direction
        const float direction = godot::Input::get_singleton()->get_axis(
            godot::StringName{"ui_left"}, godot::StringName{"ui_right"});
        constexpr float speed = 3.0F;
        set_velocity(godot::Vector3{
            direction * speed, 0.0F, 0.0F});
        move_and_slide();
    }
}
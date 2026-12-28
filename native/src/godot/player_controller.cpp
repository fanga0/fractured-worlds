#include "player_controller.hpp"
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <cmath>

namespace fractured_worlds
{
    void PlayerController::_bind_methods() {}

    void PlayerController::_ready()
    {
        camera_ = get_node<godot::Camera3D>("../Camera3D");
        animation_player_ = get_node<godot::AnimationPlayer>("Knight/AnimationPlayer");

        if (animation_player_ != nullptr)
        {
            animation_player_->play(godot::StringName{"Idle"});
        }
        if (camera_ != nullptr)
        {
            // setup camera to initial position
            camera_offset_ = camera_->get_global_position() - get_global_position();
        }
    }

    void PlayerController::_physics_process(double delta)
    {
        // read horizontal direction
        const godot::Vector2 direction =
            godot::Input::get_singleton()->get_vector(
                godot::StringName{"ui_left"},
                godot::StringName{"ui_right"},
                godot::StringName{"ui_up"},
                godot::StringName{"ui_down"});

        const bool is_moving = !direction.is_zero_approx();

        // turn towards its movement direction
        if (is_moving)
        {
            const float angle = std::atan2(direction.x, direction.y);
            set_rotation(godot::Vector3{0.0F, angle, 0.0F});
        }

        constexpr float speed = 3.0F;
        // add gravity
        godot::Vector3 velocity = get_velocity();

        velocity.x = direction.x * speed;
        velocity.z = direction.y * speed;
        if (!is_on_floor())
        {
            velocity += get_gravity() * static_cast<godot::real_t>(delta);
        }

        set_velocity(velocity);
        move_and_slide();
        update_animation(is_moving);
        update_camera_position();
    }

    void PlayerController::update_animation(bool is_moving)
    {
        // check if character moving, then use running scene, else idle
        const godot::StringName desired_animation = is_moving ? godot::StringName{"Running_A"} : godot::StringName{"Idle"};
        if (animation_player_ != nullptr && animation_player_->get_current_animation() != desired_animation)
        {
            animation_player_->play(desired_animation);
        }
    }

    void PlayerController::update_camera_position()
    {
        if (camera_ != nullptr)
        {
            camera_->set_global_position(get_global_position() + camera_offset_);
        }
    }

}

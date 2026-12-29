#include "player_controller.hpp"
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <cmath>

namespace
{
    constexpr float movement_speed = 3.0F;
    // 1H_Melee_Attack_Chop clip lasts about 1.067 seconds.
    constexpr double attack_duration_seconds = 1.07;
}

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
        const godot::Vector2 direction = read_movement_input();

        // Resolve attack timing before movement so a new attack stops movement on this tick.
        update_action_state(delta);

        const bool is_attacking = action_state_ == ActionState::Attacking;
        const bool is_moving = !is_attacking && !direction.is_zero_approx();

        update_facing(direction, is_moving);
        update_velocity_and_move(delta, direction, is_moving);
        update_animation(action_state_, is_moving);
        update_camera_position();
    }

    godot::Vector2 PlayerController::read_movement_input() const
    {
        // Read the movement vector from the same actions used by keyboard and touch.
        return godot::Input::get_singleton()->get_vector(
            godot::StringName{"ui_left"},
            godot::StringName{"ui_right"},
            godot::StringName{"ui_up"},
            godot::StringName{"ui_down"});
    }

    void PlayerController::update_action_state(double delta)
    {
        // Advance active attack first so it can finish before a new press is checked.
        if (action_state_ == ActionState::Attacking)
        {
            attack_elapsed_seconds_ += delta;
            if (attack_elapsed_seconds_ >= attack_duration_seconds)
            {
                // reset to 0 once animation done
                action_state_ = ActionState::Locomotion;
                attack_elapsed_seconds_ = 0.0;
            }
        }

        // attack action
        if (action_state_ == ActionState::Locomotion &&
            godot::Input::get_singleton()->is_action_just_pressed(godot::StringName{"attack"}))
        {
            action_state_ = ActionState::Attacking;
            attack_elapsed_seconds_ = 0.0;
        }
    }

    void PlayerController::update_facing(const godot::Vector2 &direction, bool is_moving)
    {
        // turn towards its movement direction
        if (is_moving)
        {
            const float angle = std::atan2(direction.x, direction.y);
            set_rotation(godot::Vector3{0.0F, angle, 0.0F});
        }
    }

    void PlayerController::update_velocity_and_move(double delta, const godot::Vector2 &direction, bool is_moving)
    {
        // Horizontal velocity follows locomotion state while gravity remains active.
        godot::Vector3 velocity = get_velocity();
        velocity.x = is_moving ? direction.x * movement_speed : 0.0F;
        velocity.z = is_moving ? direction.y * movement_speed : 0.0F;

        // add gravity
        if (!is_on_floor())
        {
            velocity += get_gravity() * static_cast<godot::real_t>(delta);
        }

        set_velocity(velocity);
        move_and_slide();
    }

    void PlayerController::update_animation(ActionState state, bool is_moving)
    {
        godot::StringName desired_animation = godot::StringName{"Idle"};

        // Attack playback has priority over locomotion clips.
        if (state == ActionState::Attacking)
        {
            desired_animation = godot::StringName{"1H_Melee_Attack_Chop"};
        }
        else if (is_moving)
        {
            desired_animation = godot::StringName{"Running_A"};
        }

        if (animation_player_ != nullptr && animation_player_->get_current_animation() != desired_animation)
        {
            animation_player_->play(desired_animation);
        }
    }

    void PlayerController::update_camera_position()
    {
        if (camera_ != nullptr)
        {
            // Fixed camera, move character
            camera_->set_global_position(get_global_position() + camera_offset_);
        }
    }
}

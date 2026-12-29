#pragma once
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace fractured_worlds
{
    class PlayerController : public godot::CharacterBody3D
    {
        GDCLASS(PlayerController, godot::CharacterBody3D)

    private:
        enum class ActionState
        {
            Locomotion,
            Attacking
        };

        godot::Camera3D *camera_ = nullptr;
        godot::Vector3 camera_offset_{};
        godot::AnimationPlayer *animation_player_ = nullptr;
        ActionState action_state_ = ActionState::Locomotion;
        double attack_elapsed_seconds_ = 0.0;

        godot::Vector2 read_movement_input() const;
        void update_action_state(double delta);
        void update_facing(const godot::Vector2 &direction, bool is_moving);
        void update_velocity_and_move(double delta, const godot::Vector2 &direction, bool is_moving);
        void update_animation(ActionState state, bool is_moving);
        void update_camera_position();

    protected:
        static void _bind_methods();

    public:
        void _ready() override;
        void _physics_process(double) override;
    };
}

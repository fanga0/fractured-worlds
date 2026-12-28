#pragma once
#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/classes/animation_player.hpp>

namespace fractured_worlds
{
    class PlayerController : public godot::CharacterBody3D
    {
        GDCLASS(PlayerController, godot::CharacterBody3D)

    private:
        godot::Camera3D *camera_ = nullptr;
        godot::Vector3 camera_offset_{};
        godot::AnimationPlayer *animation_player_ = nullptr;
        void update_animation(bool is_moving);
        void update_camera_position();

    protected:
        static void _bind_methods();

    public:
        void _ready() override;
        void _physics_process(double) override;
    };
}

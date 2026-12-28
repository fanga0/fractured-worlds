#pragma once
#include <godot_cpp/classes/character_body3d.hpp>

namespace fractured_worlds
{
    class PlayerController : public godot::CharacterBody3D
    {
        GDCLASS(PlayerController, godot::CharacterBody3D)

    protected:
        static void _bind_methods();

    public:
        void _physics_process(double) override;
    };
}
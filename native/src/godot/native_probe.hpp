#pragma once
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/variant/string.hpp>

namespace fractured_worlds
{
    class NativeProbe : public godot::Label
    {
        GDCLASS(NativeProbe, godot::Label)

    protected:
        static void _bind_methods();

    public:
        void _ready() override;
        godot::String probe_message() const;
    };
}
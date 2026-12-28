#include "native_probe.hpp"
#include <godot_cpp/core/class_db.hpp>

namespace fractured_worlds
{
    godot::String NativeProbe::probe_message() const
    {
        return godot::String{"Hello Godot World updated!"};
    }

    void NativeProbe::_ready()
    {
        set_text(probe_message());
    }

    void NativeProbe::_bind_methods()
    {
        godot::ClassDB::bind_method(godot::D_METHOD(
                                        "probe_message"),
                                    &NativeProbe::probe_message);
    }
}
#include "native_probe.hpp"
#include "player_controller.hpp"
#include <gdextension_interface.h>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

namespace
{
    void initialize_fractured_worlds(godot::ModuleInitializationLevel level)
    {
        if (level == godot::MODULE_INITIALIZATION_LEVEL_SCENE)
        {
            godot::ClassDB::register_class<fractured_worlds::NativeProbe>();
            godot::ClassDB::register_class<fractured_worlds::PlayerController>();
        }
    }
}

extern "C" GDExtensionBool GDE_EXPORT fractured_worlds_library_init(
    GDExtensionInterfaceGetProcAddress get_proc_address,
    GDExtensionClassLibraryPtr library,
    GDExtensionInitialization *initialization)
{
    godot::GDExtensionBinding::InitObject init(get_proc_address, library, initialization);
    init.register_initializer(initialize_fractured_worlds);
    init.set_minimum_library_initialization_level(godot::MODULE_INITIALIZATION_LEVEL_SCENE);
    return init.init();
}
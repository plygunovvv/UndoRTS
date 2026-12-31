# Locomotive logic plugins: the legacy RTS DLL bridge (through the x86
# undorts-dllhost32.exe), native UndoRTS plugins (train_plugin.h)
# (docs/train-dll.md) and Luau ones behind the same table.
add_library(undorts_trainplugin STATIC
    src/legacy_host.cpp
    src/brakes_parameters.cpp
    src/klub_parameters.cpp
    src/legacy_consist.cpp
    src/legacy_driver.cpp
    src/dll_world.cpp
    src/native_plugin.cpp
    src/script_plugin.cpp)
undorts_configure_target(undorts_trainplugin)
target_link_libraries(undorts_trainplugin PUBLIC undorts_simulation undorts_formats undorts_core)
# Luau train plugins (docs/mods-api.md §7): a VM of their own each.
target_link_libraries(undorts_trainplugin PRIVATE ${CMAKE_DL_LIBS} undorts_text undorts_script)
# MiniDumpWriteDump: a hung DLL host's dump (LegacyHost::describe_hang).
if(WIN32)
    target_link_libraries(undorts_trainplugin PRIVATE dbghelp)
endif()

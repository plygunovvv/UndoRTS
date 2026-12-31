# Script mods (docs/mods-api.md): their manifests, where they are found, the
# Luau host of each side (stage 1, "the base"). No ImGui, no window: the
# server, the game and the tests share it.
add_library(undorts_mods STATIC
    src/manifest.cpp
    src/catalog.cpp
    src/host.cpp
    src/library.cpp
    src/values.cpp
    src/handles.cpp
    src/world_modules.cpp
    src/net_storage.cpp
    src/view_modules.cpp
    src/shaders.cpp
    src/object_modules.cpp
    src/debugger.cpp
    src/bundle.cpp
    src/native_modules.cpp)
undorts_configure_target(undorts_mods)
# The native modules' C header is the SDK's (sdk/native/undorts_luau.h).
target_include_directories(undorts_mods PRIVATE "${PROJECT_SOURCE_DIR}/sdk/native")
target_link_libraries(undorts_mods
    PUBLIC undorts_core undorts_reflect Luau.VM
    PRIVATE undorts_scene undorts_script undorts_text Luau.Compiler)
# What the server and the game read of the engine's track for the mods
# (stage 2): simulation's TrackNetwork, signals and station routes in the
# mods' WorldData. Apart, so the host itself never links the engine.
add_library(undorts_mods_engine STATIC src/engine_world.cpp src/train_spawn.cpp)
undorts_configure_target(undorts_mods_engine)
target_link_libraries(undorts_mods_engine PUBLIC undorts_mods undorts_simulation undorts_formats)
# Its panel (src/panel.cpp, ImGui) is undorts_mods_ui, made in the top
# CMakeLists once undorts_ui is there.

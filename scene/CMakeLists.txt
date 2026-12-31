# Editor scenes (docs/scene.md; the editor's 2.1): objects, components, the
# registry, the scene's file (JSON5 and built).
add_library(undorts_scene STATIC
    src/scene.cpp
    src/scene_file.cpp
    src/prefab.cpp)
undorts_configure_target(undorts_scene)
target_link_libraries(undorts_scene PUBLIC undorts_reflect)

add_library(undorts_assets STATIC
    src/assets.cpp
    src/container.cpp
    src/content_resolver.cpp
    src/gltf_import.cpp
    src/height_field.cpp
    src/thumbnail.cpp
    src/model.cpp
    src/model_loader.cpp
    src/msts_shape_import.cpp
    src/route_content.cpp
    src/terrain_tile.cpp
    src/world_scene.cpp
    src/texture.cpp)
undorts_configure_target(undorts_assets)
target_link_libraries(undorts_assets PUBLIC undorts_core undorts_formats undorts_scene)
target_link_libraries(undorts_assets PRIVATE undorts_cgltf)

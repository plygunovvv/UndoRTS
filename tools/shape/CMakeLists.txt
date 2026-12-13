# undorts-shape: MSTS / RTS shapes for artists (PBR stage 4): a shape's
# nearest level as glTF 2.0 with its textures as PNG (docs/pbr-materials.md).
add_executable(undorts_shape src/main.cpp)
set_target_properties(undorts_shape PROPERTIES OUTPUT_NAME undorts-shape)
undorts_configure_target(undorts_shape)
target_link_libraries(undorts_shape PRIVATE undorts_formats undorts_core)

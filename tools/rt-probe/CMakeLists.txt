# undorts-rt-probe (docs/ray-tracing.md): one triangle in a BLAS, a TLAS of
# it and two rays from a compute shader, on D3D12 (default) or Vulkan
# ("undorts-rt-probe vulkan"). Needs UndoRTS's wgpu-native with ray queries.
add_executable(undorts_rt_probe src/main.cpp)
set_target_properties(undorts_rt_probe PROPERTIES OUTPUT_NAME undorts-rt-probe)
undorts_configure_target(undorts_rt_probe)
target_link_libraries(undorts_rt_probe PRIVATE undorts_renderer)
undorts_copy_wgpu_runtime(undorts_rt_probe)

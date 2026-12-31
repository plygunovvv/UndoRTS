add_executable(undorts_zds_convert src/main.cpp src/steam.cpp src/layout.cpp src/route_writer.cpp src/location.cpp src/convert.cpp
    src/msts_text.cpp src/textures.cpp src/shape_writer.cpp src/scenery.cpp src/lamps.cpp src/signal_set.cpp
    src/electrification.cpp)
set_target_properties(undorts_zds_convert PROPERTIES OUTPUT_NAME undorts-zds-convert)
undorts_configure_target(undorts_zds_convert)
target_link_libraries(undorts_zds_convert PRIVATE undorts_formats undorts_core undorts_track glm::glm ZLIB::ZLIB)
if(WIN32)
    target_link_libraries(undorts_zds_convert PRIVATE advapi32 shell32)
endif()
# The window (no arguments): the start menu's look, so the viewer's window
# and ImGui; the WebGPU runtime beside the program.
if(TARGET undorts_viewer_core)
    target_sources(undorts_zds_convert PRIVATE src/gui.cpp)
    target_compile_definitions(undorts_zds_convert PRIVATE UNDORTS_ZDS_WINDOW)
    target_link_libraries(undorts_zds_convert PRIVATE undorts_viewer_core)
    undorts_copy_wgpu_runtime(undorts_zds_convert)
endif()

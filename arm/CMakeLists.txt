# undorts-arm: the dispatchers' workstation (АРМ ДСП/ДНЦ) on OpenGL, never
# WebGPU (docs/native-signalling-implementation.md, "Modules"). Today its
# --demo draws the plan's screens with the consoles' real windows from the
# scenes in arm/demo, copied next to the program as arm-demo.
add_executable(undorts_arm src/main.cpp src/demo.cpp src/server_link.cpp src/sound.cpp src/route_source.cpp)
undorts_configure_target(undorts_arm)
undorts_add_icon(undorts_arm)
set_target_properties(undorts_arm PROPERTIES OUTPUT_NAME undorts-arm)
# undorts_audio: the bells (miniaudio and Opus, nothing of the renderer).
target_link_libraries(undorts_arm PRIVATE undorts_dispatch undorts_signalling_sim undorts_net undorts_imgui_gl undorts_formats undorts_audio glfw)
# A real route as the trainer's line (src/route_source.cpp): the route's track database and the
# line built on it, as the server builds it. No renderer comes with these. undorts_assets: the
# world's tiles (the level crossings on the diagrams).
target_link_libraries(undorts_arm PRIVATE undorts_signalling_route undorts_simulation undorts_assets undorts_core undorts_text undorts_timetables_rts undorts_platform)
if(WIN32)
    target_link_libraries(undorts_arm PRIVATE opengl32)
endif()
add_custom_command(TARGET undorts_arm POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/demo" "$<TARGET_FILE_DIR:undorts_arm>/arm-demo"
    VERBATIM)

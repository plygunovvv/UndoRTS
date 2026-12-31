# undorts-tape: a speed recorder tape opened without the game (docs/tape.md,
# "undorts-tape"): the paper, the analysis, the table and the rules of
# undorts_tape_ui on OpenGL, never WebGPU, so it runs with only the VC++
# runtime beside it (as undorts-arm).
add_executable(undorts_tape_view src/main.cpp)
undorts_configure_target(undorts_tape_view)
undorts_add_icon(undorts_tape_view)
set_target_properties(undorts_tape_view PROPERTIES OUTPUT_NAME undorts-tape)
target_link_libraries(undorts_tape_view PRIVATE undorts_tape_ui undorts_tape undorts_imgui_gl undorts_formats undorts_core undorts_text glfw)
if(WIN32)
    target_link_libraries(undorts_tape_view PRIVATE opengl32 comdlg32)
endif()

# undorts_tape: a speed recorder tape read back (docs/tape.md): its brake
# journal, the track's profile from its positions, the automatic analysis
# and its rules, the table and its CSV. No ImGui.
add_library(undorts_tape STATIC
    src/journal.cpp
    src/profile.cpp
    src/analysis.cpp
    src/table.cpp
    src/files.cpp)
undorts_configure_target(undorts_tape)
target_link_libraries(undorts_tape PUBLIC undorts_simulation undorts_core PRIVATE undorts_text)

# undorts_tape_ui: the tape drawn as a speed recorder's paper, with its
# analysis, table and rules, into an ImGui window: the game's Ctrl+F9 window
# (viewer/src/tape_view.cpp) and undorts-tape.exe (tools/tape-view). ImGui
# only, no renderer: built where ImGui is (the root's viewer block).
if(UNDORTS_BUILD_VIEWER AND UNDORTS_ENABLE_GLFW AND UNDORTS_ENABLE_WGPU)
    add_library(undorts_tape_ui STATIC src/view.cpp)
    undorts_configure_target(undorts_tape_ui)
    target_link_libraries(undorts_tape_ui PUBLIC undorts_tape undorts_ui undorts_imgui PRIVATE undorts_text)
endif()

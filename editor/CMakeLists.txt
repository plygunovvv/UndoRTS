# undorts_editor: the map editor's shell (docs/editor.md, stage 1): the
# dock space round the game, its Edit and Play panels, the menu, the
# toolbar and the status bar, the Assets window and the MCP server. The
# viewer runs it with --editor (editor::Host).
add_library(undorts_editor STATIC
    src/host.cpp
    src/assets_window.cpp
    src/project_work.cpp
    src/undo.cpp
    src/world.cpp
    src/field_ui.cpp
    src/objects.cpp)
undorts_configure_target(undorts_editor)
target_link_libraries(undorts_editor PUBLIC undorts_ui undorts_mcp undorts_project undorts_route_convert undorts_assets undorts_scene undorts_core)
if(WIN32)
    target_link_libraries(undorts_editor PRIVATE shell32)
endif()

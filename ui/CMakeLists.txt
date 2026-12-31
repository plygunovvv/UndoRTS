# undorts_ui: the interface's fonts (its text in its languages, tr: undorts_text),
# shared by the viewer, the game, Track map and the server's window.
add_library(undorts_ui STATIC
    src/collapsed_windows.cpp
    src/fonts.cpp
    src/game_view.cpp
    src/layout.cpp
    src/look.cpp
    src/look_icons.cpp
    src/weather_controls.cpp)
undorts_configure_target(undorts_ui)
target_link_libraries(undorts_ui PUBLIC undorts_text undorts_core undorts_imgui)
target_compile_definitions(undorts_ui PUBLIC UNDORTS_HAS_IMGUI=1)

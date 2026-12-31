# undorts-menu-mockups: the menus' mockups drawn with the game's own ImGui
# look and fonts (the start menu's Graphics tab, the game's Esc menu in
# variants), for players to choose from before the real ones are written.
# A design tool: Russian only, not shipped.
if(TARGET undorts_viewer_core)
    add_executable(undorts_menu_mockups main.cpp)
    set_target_properties(undorts_menu_mockups PROPERTIES OUTPUT_NAME undorts-menu-mockups)
    undorts_configure_target(undorts_menu_mockups)
    target_link_libraries(undorts_menu_mockups PRIVATE undorts_viewer_core)
    undorts_copy_wgpu_runtime(undorts_menu_mockups)
endif()

# The start menu's updates (the latest release on GitHub, laid over the
# program's folder): a library of its own, so the tests reach it.
add_library(undorts_update STATIC src/update.cpp)
undorts_configure_target(undorts_update)
target_include_directories(undorts_update PUBLIC src)
target_link_libraries(undorts_update PUBLIC undorts_core)
if(WIN32)
    target_link_libraries(undorts_update PRIVATE winhttp bcrypt)
endif()

# undorts-updater: the update without the menu or the game (a dedicated
# server's computer): check, download, lay over its folder. A plain Windows
# window (no GPU needed); --check / --yes without one.
add_executable(undorts-updater WIN32 src/updater_main.cpp)
undorts_configure_target(undorts-updater)
undorts_add_icon(undorts-updater)
target_link_libraries(undorts-updater PRIVATE undorts_update undorts_core)
if(WIN32)
    target_link_libraries(undorts-updater PRIVATE shell32 comctl32)
endif()

if(TARGET undorts_viewer_core)
    # The start menu: route, consist, path, time, settings; it runs the game
    # (undorts_viewer) as a process of its own.
    add_executable(undorts_game src/main.cpp src/launcher.cpp)
    undorts_configure_target(undorts_game)
    undorts_add_icon(undorts_game)
    target_link_libraries(undorts_game PRIVATE undorts_viewer_core undorts_update)
    add_custom_command(TARGET undorts_game POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/rail.png" "$<TARGET_FILE_DIR:undorts_game>/rail.png" VERBATIM)
    undorts_copy_wgpu_runtime(undorts_game)
    undorts_copy_streamline(undorts_game)
    # The game next to the menu, so that a build folder starts as is.
    add_dependencies(undorts_game undorts_viewer)
else()
    add_executable(undorts_game src/main.cpp)
    undorts_configure_target(undorts_game)
    undorts_add_icon(undorts_game)
    target_link_libraries(undorts_game PRIVATE undorts_assets undorts_renderer undorts_platform undorts_simulation)
endif()

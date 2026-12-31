# undorts_server: the UndoRTS server (docs/server.md), Legacy on: the RTS
# protocol for rts1.exe and UndoRTS clients, the server's own copy of the
# route (junctions, signals running their scripts, trains), the dispatcher's
# console. undorts-server is the program.
add_library(undorts_server STATIC
    src/car_destinations.cpp
    src/console.cpp
    src/forms.cpp
    src/freight_maker.cpp
    src/game_server.cpp
    src/industry_stats.cpp
    src/packet_dump.cpp
    src/proxy_protocol.cpp
    src/session.cpp
    src/session_mods.cpp
    src/spawn_points.cpp
    src/server_log.cpp
    src/server_route.cpp
    src/tcp_server.cpp
    src/voice_recorder.cpp)
undorts_configure_target(undorts_server)
target_link_libraries(undorts_server PUBLIC undorts_platform undorts_net_world undorts_trainplugin undorts_industry undorts_simulation undorts_assets undorts_formats undorts_text undorts_core undorts_mods
                                     PRIVATE undorts_mods_engine)
# The cabs of the trains it runs go to their helpers zlib-packed (as the viewer's).
target_link_libraries(undorts_server PRIVATE ZLIB::ZLIB)
if(WIN32)
    target_link_libraries(undorts_server PUBLIC ws2_32)
endif()

add_executable(undorts_server_app src/main.cpp)
undorts_configure_target(undorts_server_app)
if(MSVC)
    # A .pdb beside the exe in every configuration: the crash report in the
    # server's journal names the functions from it (core/src/crash_report.cpp).
    target_link_options(undorts_server_app PRIVATE /DEBUG /OPT:REF /OPT:ICF)
endif()
undorts_add_icon(undorts_server_app)
set_target_properties(undorts_server_app PROPERTIES OUTPUT_NAME undorts-server)
target_link_libraries(undorts_server_app PRIVATE undorts_server)
# The trains the server runs itself run their locomotive DLLs in the 32-bit
# host beside it (docs/car-architecture.md, step 5 part 6).
undorts_copy_dllhost(undorts_server_app)
if(WIN32)
    target_link_libraries(undorts_server_app PRIVATE shell32)
endif()

# The window (added from the top CMakeLists once ImGui is there) needs the
# WebGPU runtime next to the program.
if(UNDORTS_BUILD_VIEWER AND UNDORTS_ENABLE_GLFW AND UNDORTS_ENABLE_WGPU)
    undorts_copy_wgpu_runtime(undorts_server_app)
endif()

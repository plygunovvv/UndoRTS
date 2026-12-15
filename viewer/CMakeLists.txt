# The viewer's code as a library: undorts_viewer (the viewer and the game
# window) and undorts_game (the start menu) are built from it.
add_library(undorts_viewer_core STATIC
    src/camera.cpp
    src/debug_view.cpp
    src/viewer_scene.cpp
    src/net_session.cpp
    src/chat_window.cpp
    src/sound_mixer.cpp
    src/retarder_sounds.cpp
    src/console_panel.cpp
    src/players_panel.cpp
    src/track_view.cpp
    src/crossing_view.cpp
    src/cargo_view.cpp
    src/object_bounds.cpp
    src/track_attach.cpp
    src/road_traffic.cpp
    src/road_crossing.cpp
    src/particle_effects.cpp
    src/thunder_view.cpp
    src/weather_cycle.cpp
    src/savpe_voice.cpp
    src/train_view.cpp
    src/shell_open.cpp
    src/train_extra_sounds.cpp
    src/pantograph_arcs.cpp
    src/console_bell.cpp
    src/radio_call.cpp
    src/speed_post_view.cpp
    src/signal_view.cpp
    src/track_control.cpp
    src/inspector.cpp
    src/editor_pick.cpp
    src/editor_thumbnails.cpp
    src/inspector_lamps.cpp
    src/mod_files.cpp
    src/tape_view.cpp
    src/profile_strip.cpp
    src/key_repeat.cpp
    src/gamepad.cpp
    src/file_dialog.cpp
    src/viewer_state.cpp
    src/legacy_cab.cpp
    src/cab_view.cpp
    src/cab_screens.cpp
    src/screen_glyphs.cpp
    src/engineer.cpp
    src/walk_rules.cpp
    src/rml_render.cpp
    src/train_displays.cpp
    src/key_layout.cpp
    src/frame_limiter.cpp
    src/head_motion.cpp
    src/activity_view.cpp
    src/graphics_settings.cpp
    src/graphics_presets_ui.cpp
    src/brake_settings_ui.cpp
    src/controls_help.cpp
    src/window_mode.cpp
    src/discord_status.cpp
    src/window_viewer.cpp
    src/log_console.cpp)
undorts_configure_target(undorts_viewer_core)
target_include_directories(undorts_viewer_core PUBLIC src)
target_link_libraries(undorts_viewer_core PUBLIC undorts_assets undorts_formats undorts_renderer undorts_platform undorts_simulation undorts_audio undorts_trainplugin undorts_net_world)
# The helper's cab streams (net_session.cpp) are zlib-packed.
target_link_libraries(undorts_viewer_core PRIVATE ZLIB::ZLIB)
# RmlUi: the trains' displays (docs/train-displays.md).
if(TARGET RmlUi::Core AND UNDORTS_ENABLE_WGPU)
    target_link_libraries(undorts_viewer_core PRIVATE RmlUi::Core)
    target_compile_definitions(undorts_viewer_core PUBLIC UNDORTS_HAS_RMLUI=1)
endif()
# A locomotive DLL's link opened when the player allows it (shell_open.cpp).
if(WIN32)
    target_link_libraries(undorts_viewer_core PRIVATE shell32)
endif()

if(UNDORTS_ENABLE_GLFW)
    target_link_libraries(undorts_viewer_core PUBLIC glfw)
    target_compile_definitions(undorts_viewer_core PUBLIC UNDORTS_HAS_GLFW=1)
endif()

if(TARGET undorts_imgui)
    target_link_libraries(undorts_viewer_core PUBLIC undorts_imgui undorts_ui undorts_trackmap undorts_editor)
    target_compile_definitions(undorts_viewer_core PUBLIC UNDORTS_HAS_IMGUI=1)
endif()

if(WIN32)
    target_link_libraries(undorts_viewer_core PUBLIC comdlg32)
endif()
# VR seated in the cab (docs/vr.md), with UndoRTS's wgpu-native.
target_sources(undorts_viewer_core PRIVATE src/vr_session.cpp)
if(UNDORTS_HAS_XR)
    target_link_libraries(undorts_viewer_core PUBLIC undorts_openxr_loader d3d11 dxgi)
endif()
# NVIDIA DLSS through Streamline (viewer/src/dlss_upscaler.cpp): with
# UndoRTS's wgpu-native (its D3D11 shared textures) and the Streamline SDK
# (UNDORTS_STREAMLINE_ROOT: its release unpacked; LICENSE-EXCEPTIONS.md).
target_sources(undorts_viewer_core PRIVATE src/dlss_upscaler.cpp)
set(UNDORTS_STREAMLINE_ROOT "" CACHE PATH "The NVIDIA Streamline SDK (DLSS), unpacked")
set(UNDORTS_HAS_DLSS OFF CACHE INTERNAL "")
if(UNDORTS_HAS_XR AND UNDORTS_STREAMLINE_ROOT AND EXISTS "${UNDORTS_STREAMLINE_ROOT}/include/sl.h")
    set(UNDORTS_HAS_DLSS ON CACHE INTERNAL "")
    target_compile_definitions(undorts_viewer_core PUBLIC UNDORTS_HAS_DLSS=1)
    target_include_directories(undorts_viewer_core PRIVATE "${UNDORTS_STREAMLINE_ROOT}/include")
    target_link_libraries(undorts_viewer_core PUBLIC d3d11 dxgi wintrust crypt32)
endif()
message(STATUS "UndoRTS DLSS (Streamline): ${UNDORTS_HAS_DLSS}")
# Streamline's DLLs beside an executable (loaded at run time, if there).
function(undorts_copy_streamline target)
    if(UNDORTS_HAS_DLSS)
        foreach(dll sl.interposer.dll sl.common.dll sl.dlss.dll nvngx_dlss.dll)
            add_custom_command(TARGET ${target} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different "${UNDORTS_STREAMLINE_ROOT}/bin/x64/${dll}" "$<TARGET_FILE_DIR:${target}>")
        endforeach()
    endif()
endfunction()

add_executable(undorts_viewer src/main.cpp)
undorts_configure_target(undorts_viewer)
undorts_add_icon(undorts_viewer)
target_link_libraries(undorts_viewer PRIVATE undorts_viewer_core)
if(WIN32)
    # shell32: the command line as UTF-16 (the crash report is core's).
    target_link_libraries(undorts_viewer PRIVATE shell32)
endif()
if(MSVC)
    # A .pdb beside the exe in every configuration: the crash report names
    # the functions of a crash from it (core/src/crash_report.cpp).
    target_link_options(undorts_viewer PRIVATE /DEBUG /OPT:REF /OPT:ICF)
endif()

undorts_copy_wgpu_runtime(undorts_viewer)
undorts_copy_streamline(undorts_viewer)
undorts_copy_dllhost(undorts_viewer)

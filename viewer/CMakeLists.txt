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
    src/coupler_sounds.cpp
    src/console_panel.cpp
    src/arm_console.cpp
    src/players_panel.cpp
    src/track_view.cpp
    src/crossing_view.cpp
    src/car_works.cpp
    src/hand_switches.cpp
    src/cargo_view.cpp
    src/object_bounds.cpp
    src/road_traffic.cpp
    src/scene_lists.cpp
    src/still_objects.cpp
    src/hang_watch.cpp
    src/benchmark.cpp
    src/benchmark_graph.cpp
    src/benchmark_site.cpp
    src/gpu_busy.cpp
    src/road_crossing.cpp
    src/particle_effects.cpp
    src/smoke_puffs.cpp
    src/thunder_view.cpp
    src/weather_cycle.cpp
    src/savpe_maker.cpp
    src/savpe_voice.cpp
    src/train_view.cpp
    src/saved_traffic.cpp
    src/shell_open.cpp
    src/train_extra_sounds.cpp
    src/pantograph_arcs.cpp
    src/console_bell.cpp
    src/radio_call.cpp
    src/speed_post_view.cpp
    src/signal_view.cpp
    src/missing_models.cpp
    src/track_control.cpp
    src/inspector.cpp
    src/editor_pick.cpp
    src/editor_brush_decal.cpp
    src/editor_overlay_decal.cpp
    src/editor_map_lines.cpp
    src/editor_thumbnails.cpp
    src/consist_look.cpp
    src/consist_pictures.cpp
    src/consist_studio.cpp
    src/inspector_lamps.cpp
    src/mod_files.cpp
    src/tape_view.cpp
    src/air_inspector.cpp
    src/profile_strip.cpp
    src/key_repeat.cpp
    src/gamepad.cpp
    src/desk_devices.cpp
    src/cab_hands.cpp
    src/desk_controls.cpp
    src/desks.cpp
    src/desk_window.cpp
    src/cab_api.cpp
    src/line_port.cpp
    src/file_dialog.cpp
    src/viewer_state.cpp
    src/legacy_cab.cpp
    src/cab_view.cpp
    src/cab_screens.cpp
    src/screen_glyphs.cpp
    src/screen_glow.cpp
    src/engineer.cpp
    src/walk_rules.cpp
    src/rml_render.cpp
    src/train_displays.cpp
    src/display_canvas.cpp
    src/display_script.cpp
    src/key_layout.cpp
    src/frame_limiter.cpp
    src/head_motion.cpp
    src/activity_view.cpp
    src/graphics_settings.cpp
    src/graphics_quality.cpp
    src/game_menu.cpp
    src/graphics_presets_ui.cpp
    src/atmosphere_ui.cpp
    src/brake_settings_ui.cpp
    src/controls_help.cpp
    src/window_mode.cpp
    src/discord_status.cpp
    src/window_viewer.cpp
    src/game_mods.cpp
    src/game_mods_world.cpp
    src/mod_ui.cpp
    src/game_keys.cpp
    src/mod_objects_view.cpp
    src/mod_shader_passes.cpp
    src/log_console.cpp)
undorts_configure_target(undorts_viewer_core)
# train_view.cpp has more functions and templates than a plain COFF object's 65,279
# sections hold (C1128).
if(MSVC)
    set_source_files_properties(src/train_view.cpp PROPERTIES COMPILE_OPTIONS /bigobj)
endif()
target_include_directories(undorts_viewer_core PUBLIC src)
target_link_libraries(undorts_viewer_core PUBLIC undorts_assets undorts_industry undorts_formats undorts_renderer undorts_platform undorts_simulation undorts_audio undorts_trainplugin undorts_net_world)
# Luau: the trains' displays' scripts (docs/train-displays.md, "The canvas").
target_link_libraries(undorts_viewer_core PRIVATE undorts_script)
# The works' switches thrown on foot (hand_switches.cpp).
target_link_libraries(undorts_viewer_core PRIVATE undorts_signalling_derive)
# The player's script mods (docs/mods-api.md, game_mods.cpp).
target_link_libraries(undorts_viewer_core PRIVATE undorts_mods undorts_mods_engine)
# The helper's cab streams (net_session.cpp) are zlib-packed.
target_link_libraries(undorts_viewer_core PRIVATE ZLIB::ZLIB)
# The brake journal's columns for the tape's analysis (tape::JournalExtra).
target_link_libraries(undorts_viewer_core PRIVATE undorts_tape)
# RmlUi: the trains' displays (docs/train-displays.md).
if(TARGET RmlUi::Core AND UNDORTS_ENABLE_WGPU)
    target_link_libraries(undorts_viewer_core PRIVATE RmlUi::Core)
    target_compile_definitions(undorts_viewer_core PUBLIC UNDORTS_HAS_RMLUI=1)
endif()
# A locomotive DLL's link opened when the player allows it (shell_open.cpp).
if(WIN32)
    target_link_libraries(undorts_viewer_core PRIVATE shell32)
endif()
# Other programs on the video card before and through a benchmark: Windows's
# "GPU Engine" counters (gpu_busy.cpp).
if(WIN32)
    target_link_libraries(undorts_viewer_core PRIVATE pdh)
endif()
# The player's own control desks: any HID game controller, coming and going
# (desk_devices.cpp).
if(WIN32)
    target_link_libraries(undorts_viewer_core PRIVATE hid cfgmgr32)
endif()

if(UNDORTS_ENABLE_GLFW)
    target_link_libraries(undorts_viewer_core PUBLIC glfw)
    target_compile_definitions(undorts_viewer_core PUBLIC UNDORTS_HAS_GLFW=1)
endif()

if(TARGET undorts_imgui)
    target_link_libraries(undorts_viewer_core PUBLIC undorts_imgui_wgpu undorts_ui undorts_trackmap undorts_editor)
    target_link_libraries(undorts_viewer_core PRIVATE undorts_mods_ui)
    # The interlocking's АРМ in the console mode (src/arm_console.cpp).
    target_link_libraries(undorts_viewer_core PRIVATE undorts_dispatch)
    # The tape window's paper, the same as undorts-tape.exe's (tape/).
    target_link_libraries(undorts_viewer_core PRIVATE undorts_tape_ui)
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

# alloc_trace.cpp: operator new of the program (UNDORTS_ALLOC_TRACE, docs/profiling.md).
add_executable(undorts_viewer src/main.cpp src/alloc_trace.cpp)
undorts_configure_target(undorts_viewer)
undorts_add_icon(undorts_viewer)
target_link_libraries(undorts_viewer PRIVATE undorts_viewer_core)
if(WIN32)
    # shell32: the command line as UTF-16 (the crash report is core's).
    target_link_libraries(undorts_viewer PRIVATE shell32 dbghelp)
endif()
if(MSVC)
    # A .pdb beside the exe in every configuration: the crash report names
    # the functions of a crash from it (core/src/crash_report.cpp).
    target_link_options(undorts_viewer PRIVATE /DEBUG /OPT:REF /OPT:ICF)
endif()

undorts_copy_wgpu_runtime(undorts_viewer)
undorts_copy_streamline(undorts_viewer)
undorts_copy_dllhost(undorts_viewer)

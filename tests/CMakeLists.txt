add_executable(undorts_core_smoke core_smoke.cpp)
undorts_configure_target(undorts_core_smoke)
undorts_copy_wgpu_runtime(undorts_core_smoke)
target_link_libraries(undorts_core_smoke PRIVATE undorts_core undorts_assets undorts_renderer)
add_test(NAME undorts.core_smoke COMMAND undorts_core_smoke)

add_executable(undorts_rts_material_test rts_material_test.cpp)
undorts_configure_target(undorts_rts_material_test)
undorts_copy_wgpu_runtime(undorts_rts_material_test)
target_link_libraries(undorts_rts_material_test PRIVATE undorts_renderer)
add_test(NAME undorts.rts_material COMMAND undorts_rts_material_test)

add_executable(undorts_light_rings_test light_rings_test.cpp)
undorts_configure_target(undorts_light_rings_test)
undorts_copy_wgpu_runtime(undorts_light_rings_test)
target_link_libraries(undorts_light_rings_test PRIVATE undorts_renderer)
add_test(NAME undorts.light_rings COMMAND undorts_light_rings_test)

# Raindrops and snow on a cab's glass, not on labels laid over its walls
# (renderer::lies_on_surface, formats::shows_through).
add_executable(undorts_glass_labels_test glass_labels_test.cpp)
undorts_configure_target(undorts_glass_labels_test)
undorts_copy_wgpu_runtime(undorts_glass_labels_test)
target_link_libraries(undorts_glass_labels_test PRIVATE undorts_renderer)
add_test(NAME undorts.glass_labels COMMAND undorts_glass_labels_test)

add_executable(undorts_pbr_material_test pbr_material_test.cpp)
undorts_configure_target(undorts_pbr_material_test)
target_link_libraries(undorts_pbr_material_test PRIVATE undorts_renderer)
add_test(NAME undorts.pbr_material COMMAND undorts_pbr_material_test)

add_executable(undorts_sky_light_test sky_light_test.cpp)
undorts_configure_target(undorts_sky_light_test)
target_link_libraries(undorts_sky_light_test PRIVATE undorts_renderer)
add_test(NAME undorts.sky_light COMMAND undorts_sky_light_test)

add_executable(undorts_rts_sky_test rts_sky_test.cpp)
undorts_configure_target(undorts_rts_sky_test)
undorts_copy_wgpu_runtime(undorts_rts_sky_test)
target_link_libraries(undorts_rts_sky_test PRIVATE undorts_renderer)
add_test(NAME undorts.rts_sky COMMAND undorts_rts_sky_test)

add_executable(undorts_terrain_test terrain_test.cpp)
undorts_configure_target(undorts_terrain_test)
undorts_copy_wgpu_runtime(undorts_terrain_test)
target_link_libraries(undorts_terrain_test PRIVATE undorts_renderer)
add_test(NAME undorts.terrain COMMAND undorts_terrain_test)

add_executable(undorts_terrain_cdlod_test terrain_cdlod_test.cpp)
undorts_configure_target(undorts_terrain_cdlod_test)
undorts_copy_wgpu_runtime(undorts_terrain_cdlod_test)
target_link_libraries(undorts_terrain_cdlod_test PRIVATE undorts_renderer)
add_test(NAME undorts.terrain_cdlod COMMAND undorts_terrain_cdlod_test)

add_executable(undorts_lightning_test lightning_test.cpp)
undorts_configure_target(undorts_lightning_test)
undorts_copy_wgpu_runtime(undorts_lightning_test)
target_link_libraries(undorts_lightning_test PRIVATE undorts_renderer)
add_test(NAME undorts.lightning COMMAND undorts_lightning_test)

add_executable(undorts_snow_eddies_test snow_eddies_test.cpp)
undorts_configure_target(undorts_snow_eddies_test)
undorts_copy_wgpu_runtime(undorts_snow_eddies_test)
target_link_libraries(undorts_snow_eddies_test PRIVATE undorts_renderer)
add_test(NAME undorts.snow_eddies COMMAND undorts_snow_eddies_test)

add_executable(undorts_snow_wind_test snow_wind_test.cpp)
undorts_configure_target(undorts_snow_wind_test)
undorts_copy_wgpu_runtime(undorts_snow_wind_test)
target_link_libraries(undorts_snow_wind_test PRIVATE undorts_renderer)
add_test(NAME undorts.snow_wind COMMAND undorts_snow_wind_test)

add_executable(undorts_frustum_test frustum_test.cpp)
undorts_configure_target(undorts_frustum_test)
undorts_copy_wgpu_runtime(undorts_frustum_test)
target_link_libraries(undorts_frustum_test PRIVATE undorts_renderer)
add_test(NAME undorts.frustum COMMAND undorts_frustum_test)

add_executable(undorts_bc7_test bc7_test.cpp)
undorts_configure_target(undorts_bc7_test)
undorts_copy_wgpu_runtime(undorts_bc7_test)
target_link_libraries(undorts_bc7_test PRIVATE undorts_renderer undorts_formats)
add_test(NAME undorts.bc7 COMMAND undorts_bc7_test)

add_executable(undorts_bc_gpu_test bc_gpu_test.cpp)
undorts_configure_target(undorts_bc_gpu_test)
undorts_copy_wgpu_runtime(undorts_bc_gpu_test)
target_link_libraries(undorts_bc_gpu_test PRIVATE undorts_renderer undorts_formats)
add_test(NAME undorts.bc_gpu COMMAND undorts_bc_gpu_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.bc7 COMMAND undorts_bc7_test "${UNDORTS_TEST_ROOT}")
endif()

add_executable(undorts_vfs_test vfs_test.cpp)
undorts_configure_target(undorts_vfs_test)
target_link_libraries(undorts_vfs_test PRIVATE undorts_core)
add_test(NAME undorts.vfs COMMAND undorts_vfs_test)

# UndoRTS's materials: JSON5, the material files, merging and selectors.
add_executable(undorts_material_test material_test.cpp)
undorts_configure_target(undorts_material_test)
target_link_libraries(undorts_material_test PRIVATE undorts_renderer)
target_compile_definitions(undorts_material_test PRIVATE UNDORTS_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
add_test(NAME undorts.material COMMAND undorts_material_test)

add_executable(undorts_retire_queue_test retire_queue_test.cpp)
undorts_configure_target(undorts_retire_queue_test)
add_test(NAME undorts.retire_queue COMMAND undorts_retire_queue_test)

add_executable(undorts_track_test track_test.cpp)
undorts_configure_target(undorts_track_test)
target_link_libraries(undorts_track_test PRIVATE undorts_simulation)
add_test(NAME undorts.track COMMAND undorts_track_test)

# The world's cars: ids given once, released, saved and restored, the
# server's uids (docs/car-architecture.md, step 1).
add_executable(undorts_car_registry_test car_registry_test.cpp)
undorts_configure_target(undorts_car_registry_test)
target_link_libraries(undorts_car_registry_test PRIVATE undorts_simulation)
add_test(NAME undorts.car_registry COMMAND undorts_car_registry_test)

add_executable(undorts_scene_test scene_test.cpp)
undorts_configure_target(undorts_scene_test)
target_link_libraries(undorts_scene_test PRIVATE undorts_scene undorts_simulation undorts_text)
add_test(NAME undorts.scene COMMAND undorts_scene_test)

add_executable(undorts_train_test train_test.cpp)
undorts_configure_target(undorts_train_test)
target_link_libraries(undorts_train_test PRIVATE undorts_simulation undorts_formats)
target_compile_definitions(undorts_train_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.train COMMAND undorts_train_test)

add_executable(undorts_signal_test signal_test.cpp)
undorts_configure_target(undorts_signal_test)
target_link_libraries(undorts_signal_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.signal COMMAND undorts_signal_test)
# The same with Uspensk's signal names on their masts (content).
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.signal_names COMMAND undorts_signal_test "${UNDORTS_TEST_ROOT}")
endif()

# Level crossings: UndoRTS's approach section against RTS's distance / speed,
# on a synthetic track with one crossing.
add_executable(undorts_crossings_test crossings_test.cpp)
undorts_configure_target(undorts_crossings_test)
target_link_libraries(undorts_crossings_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.crossings COMMAND undorts_crossings_test)

# Road cars at a lit level crossing (viewer/src/road_crossing.cpp): they stop
# when they can, pass when they could not stop as the lights came on.
add_executable(undorts_road_crossing_test road_crossing_test.cpp ../viewer/src/road_crossing.cpp)
undorts_configure_target(undorts_road_crossing_test)
add_test(NAME undorts.road_crossing COMMAND undorts_road_crossing_test)

add_executable(undorts_shape_text_test shape_text_test.cpp)
undorts_configure_target(undorts_shape_text_test)
target_link_libraries(undorts_shape_text_test PRIVATE undorts_formats)
add_test(NAME undorts.shape_text COMMAND undorts_shape_text_test)

add_executable(undorts_sound_test sound_test.cpp)
undorts_configure_target(undorts_sound_test)
target_link_libraries(undorts_sound_test PRIVATE undorts_audio undorts_formats undorts_core)
add_test(NAME undorts.sound COMMAND undorts_sound_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.sound_ed9m COMMAND undorts_sound_test "${UNDORTS_TEST_ROOT}")
endif()

# ACE mipmaps: built levels and the files' own chains.
add_executable(undorts_ace_mip_test ace_mip_test.cpp)
undorts_configure_target(undorts_ace_mip_test)
target_link_libraries(undorts_ace_mip_test PRIVATE undorts_formats undorts_core)
add_test(NAME undorts.ace_mip COMMAND undorts_ace_mip_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.ace_mips COMMAND undorts_ace_mip_test "${UNDORTS_TEST_ROOT}")
endif()

# Night and seasonal textures, scenery lamps (ESD_Alternative_Texture, ESD_LightSources).
add_executable(undorts_alternative_texture_test alternative_texture_test.cpp)
undorts_configure_target(undorts_alternative_texture_test)
target_link_libraries(undorts_alternative_texture_test PRIVATE undorts_renderer undorts_simulation undorts_formats undorts_core)
add_test(NAME undorts.alternative_texture COMMAND undorts_alternative_texture_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.night_textures COMMAND undorts_alternative_texture_test "${UNDORTS_TEST_ROOT}")
endif()

# How RTS samples a cab screen's textures (linear, repeated: a point UV at
# the image's corner mixes its four corners); installed, the 2ЭС4К's MSUD's
# ЭПТ page under its full-screen frame (black before 2026-12-13).
add_executable(undorts_cab_screen_sampling_test cab_screen_sampling_test.cpp ../viewer/src/cab_screens.cpp ../viewer/src/screen_glyphs.cpp)
undorts_configure_target(undorts_cab_screen_sampling_test)
target_link_libraries(undorts_cab_screen_sampling_test PRIVATE undorts_formats undorts_core glm::glm)
add_test(NAME undorts.cab_screen_sampling COMMAND undorts_cab_screen_sampling_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.cab_screen_sampling COMMAND undorts_cab_screen_sampling_test "${UNDORTS_TEST_ROOT}")
endif()

# Characters a cab screen's font lacks: look-alikes, I and V put together
# from the font's Т, Н and Х (a dot font here, the КЛУБ's installed).
add_executable(undorts_screen_glyphs_test screen_glyphs_test.cpp ../viewer/src/screen_glyphs.cpp)
undorts_configure_target(undorts_screen_glyphs_test)
target_link_libraries(undorts_screen_glyphs_test PRIVATE undorts_formats undorts_core)
add_test(NAME undorts.screen_glyphs COMMAND undorts_screen_glyphs_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.screen_glyphs COMMAND undorts_screen_glyphs_test "${UNDORTS_TEST_ROOT}")
endif()

# The RTS wire format, package names and the startup snapshot (undorts_net).
add_executable(undorts_net_test net_test.cpp)
undorts_configure_target(undorts_net_test)
target_link_libraries(undorts_net_test PRIVATE undorts_net)
add_test(NAME undorts.net COMMAND undorts_net_test)

add_executable(undorts_net_v2_test net_v2_test.cpp)
undorts_configure_target(undorts_net_v2_test)
target_link_libraries(undorts_net_v2_test PRIVATE undorts_net)
add_test(NAME undorts.net_v2 COMMAND undorts_net_v2_test)

# A snapshot in UndoRTS terms on a synthetic track: distances, junctions,
# train fronts, remote trains' motion.
# The UndoRTS server: the login, the snapshot, the relays, couplings, over
# TCP with UndoRTS's client; with an installation, Kuban against rts_server.exe.
add_executable(undorts_server_test server_test.cpp)
undorts_configure_target(undorts_server_test)
target_link_libraries(undorts_server_test PRIVATE undorts_server)
add_test(NAME undorts.server COMMAND undorts_server_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.server_kuban COMMAND undorts_server_test "${UNDORTS_TEST_ROOT}")
endif()

# The industry's statistics of a network game: loading and unloading by
# the sender, the loaded cars' runs by the driver, JSON and CSV.
add_executable(undorts_industry_stats_test industry_stats_test.cpp)
undorts_configure_target(undorts_industry_stats_test)
target_link_libraries(undorts_industry_stats_test PRIVATE undorts_server)
add_test(NAME undorts.industry_stats COMMAND undorts_industry_stats_test)

add_executable(undorts_net_world_test net_world_test.cpp)
undorts_configure_target(undorts_net_world_test)
target_link_libraries(undorts_net_world_test PRIVATE undorts_net_world undorts_formats)
add_test(NAME undorts.net_world COMMAND undorts_net_world_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.net_multdata COMMAND undorts_net_test "${UNDORTS_TEST_ROOT}")
endif()

add_executable(undorts_path_test path_test.cpp)
undorts_configure_target(undorts_path_test)
target_link_libraries(undorts_path_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.path COMMAND undorts_path_test)

# Labels hidden behind the scene (occlusion queries) and the wide helper lines, on a headless device.
if(UNDORTS_ENABLE_WGPU)
    add_executable(undorts_occlusion_probe_test occlusion_probe_test.cpp)
    undorts_configure_target(undorts_occlusion_probe_test)
    target_link_libraries(undorts_occlusion_probe_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_occlusion_probe_test)
    add_test(NAME undorts.occlusion_probe COMMAND undorts_occlusion_probe_test)

    # Auto exposure (PBR stage 3): the measured light and the factor.
    add_executable(undorts_auto_exposure_test auto_exposure_test.cpp)
    undorts_configure_target(undorts_auto_exposure_test)
    target_link_libraries(undorts_auto_exposure_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_auto_exposure_test)
    add_test(NAME undorts.auto_exposure COMMAND undorts_auto_exposure_test)

    # Every scene shader builds into its pipelines (models, terrain, tone pass).
    add_executable(undorts_shader_compile_test shader_compile_test.cpp)
    undorts_configure_target(undorts_shader_compile_test)
    target_link_libraries(undorts_shader_compile_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_shader_compile_test)
    add_test(NAME undorts.shader_compile COMMAND undorts_shader_compile_test)
endif()

add_executable(undorts_electrification_test electrification_test.cpp)
undorts_configure_target(undorts_electrification_test)
target_link_libraries(undorts_electrification_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.electrification COMMAND undorts_electrification_test)

add_executable(undorts_retarder_test retarder_test.cpp)
undorts_configure_target(undorts_retarder_test)
target_link_libraries(undorts_retarder_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.retarders COMMAND undorts_retarder_test)

# The track map's retarder layer: pick, drag (ImGui without a window).
if(TARGET undorts_trackmap)
    add_executable(undorts_retarder_map_test retarder_map_test.cpp)
    undorts_configure_target(undorts_retarder_map_test)
    target_link_libraries(undorts_retarder_map_test PRIVATE undorts_trackmap)
    add_test(NAME undorts.retarder_map COMMAND undorts_retarder_map_test)
endif()

add_executable(undorts_train_lights_test train_lights_test.cpp)
undorts_configure_target(undorts_train_lights_test)
target_link_libraries(undorts_train_lights_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.train_lights COMMAND undorts_train_lights_test)

# undorts-ace's formats: PNG and ACE written and read back (a real DXT1 one with the content).
add_executable(undorts_ace_png_test ace_png_test.cpp)
undorts_configure_target(undorts_ace_png_test)
target_link_libraries(undorts_ace_png_test PRIVATE undorts_formats ZLIB::ZLIB)
add_test(NAME undorts.ace_png COMMAND undorts_ace_png_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.ace_png COMMAND undorts_ace_png_test "${UNDORTS_TEST_ROOT}")
endif()

# A world tile's objects: every kind keeps its QDirection.
add_executable(undorts_world_parse_test world_parse_test.cpp)
undorts_configure_target(undorts_world_parse_test)
target_link_libraries(undorts_world_parse_test PRIVATE undorts_formats)
add_test(NAME undorts.world_parse COMMAND undorts_world_parse_test)

add_executable(undorts_cargo_test cargo_test.cpp)
undorts_configure_target(undorts_cargo_test)
target_link_libraries(undorts_cargo_test PRIVATE undorts_formats)
target_compile_definitions(undorts_cargo_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.cargo COMMAND undorts_cargo_test)

add_executable(undorts_cargo_sim_test cargo_sim_test.cpp)
undorts_configure_target(undorts_cargo_sim_test)
target_link_libraries(undorts_cargo_sim_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.cargo_sim COMMAND undorts_cargo_sim_test)

# A pickup's several points at once (docs/cargo.md, "Several points"): a car
# at each point, one point a car, the stock and the whole rate shared fairly,
# no flicker at the edge, the same whatever order the cars come in.
add_executable(undorts_cargo_points_test cargo_points_test.cpp)
undorts_configure_target(undorts_cargo_points_test)
target_link_libraries(undorts_cargo_points_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.cargo_points COMMAND undorts_cargo_points_test)

# RTS scenarios (.act): header, services, trains, events; Kuban's with the content.
add_executable(undorts_activity_test activity_test.cpp)
undorts_configure_target(undorts_activity_test)
target_link_libraries(undorts_activity_test PRIVATE undorts_formats)
add_test(NAME undorts.activity COMMAND undorts_activity_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.activity COMMAND undorts_activity_test "${UNDORTS_TEST_ROOT}")
endif()

# A scenario's events run on a made-up world; with the content, Novokuznetsk's
# "Скорый поезд 77" played through when it is installed.
add_executable(undorts_activity_run_test activity_run_test.cpp ../viewer/src/activity_view.cpp)
undorts_configure_target(undorts_activity_run_test)
target_link_libraries(undorts_activity_run_test PRIVATE undorts_formats undorts_simulation undorts_text)
add_test(NAME undorts.activity_run COMMAND undorts_activity_run_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.activity_run COMMAND undorts_activity_run_test "${UNDORTS_TEST_ROOT}")
endif()

# The frame limit: the setting in front, 30 frames/s in the background.
add_executable(undorts_frame_limiter_test frame_limiter_test.cpp ../viewer/src/frame_limiter.cpp)
undorts_configure_target(undorts_frame_limiter_test)
add_test(NAME undorts.frame_limiter COMMAND undorts_frame_limiter_test)

# The driver's head on its neck in the cab: braking, the stop, joints, frame rate.
add_executable(undorts_head_motion_test head_motion_test.cpp ../viewer/src/head_motion.cpp)
undorts_configure_target(undorts_head_motion_test)
target_link_libraries(undorts_head_motion_test PRIVATE glm::glm)
add_test(NAME undorts.head_motion COMMAND undorts_head_motion_test)

# UndoRTS's КЛУБ's electronic map on Kuban's route database (content).
add_executable(undorts_electronic_map_test electronic_map_test.cpp)
undorts_configure_target(undorts_electronic_map_test)
target_link_libraries(undorts_electronic_map_test PRIVATE undorts_simulation)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.electronic_map COMMAND undorts_electronic_map_test "${UNDORTS_TEST_ROOT}")
endif()

# The engineer's keys in the prompts: E and Shift+E on foot in UndoRTS's keys.
add_executable(undorts_key_layout_test key_layout_test.cpp ../viewer/src/key_layout.cpp)
undorts_configure_target(undorts_key_layout_test)
target_link_libraries(undorts_key_layout_test PRIVATE undorts_ui undorts_simulation)
add_test(NAME undorts.key_layout COMMAND undorts_key_layout_test)

# The mouse's look smoothed: the whole move taken, a jump spread over the frames.
add_executable(undorts_mouse_look_test mouse_look_test.cpp)
undorts_configure_target(undorts_mouse_look_test)
add_test(NAME undorts.mouse_look COMMAND undorts_mouse_look_test)

# The rail joints along the track: RTS's layout and UndoRTS's.
add_executable(undorts_rail_joints_test rail_joints_test.cpp)
undorts_configure_target(undorts_rail_joints_test)
target_link_libraries(undorts_rail_joints_test PRIVATE undorts_simulation)
add_test(NAME undorts.rail_joints COMMAND undorts_rail_joints_test)

# The tape (RTS's "tape roll"): the line as RTS writes it, the file's name, a line a game second.
add_executable(undorts_tape_test tape_test.cpp)
undorts_configure_target(undorts_tape_test)
target_link_libraries(undorts_tape_test PRIVATE undorts_simulation)
add_test(NAME undorts.tape COMMAND undorts_tape_test)

# Trains with legacy DLLs under the realistic air: the DLL's valve, UndoRTS's
# valve over Brakes.dll (the DLL controller on outputs made by the test).
add_executable(undorts_dll_air_test dll_air_test.cpp)
undorts_configure_target(undorts_dll_air_test)
target_link_libraries(undorts_dll_air_test PRIVATE undorts_trainplugin undorts_simulation undorts_formats)
add_test(NAME undorts.dll_air COMMAND undorts_dll_air_test)

# Brake distributors: the built-in ones on the stand, the Luau 292 as the
# built-in one, Luau's sandbox and time limit.
add_executable(undorts_cab_brakes_test cab_brakes_test.cpp)
undorts_configure_target(undorts_cab_brakes_test)
target_link_libraries(undorts_cab_brakes_test PRIVATE undorts_simulation)
add_test(NAME undorts.cab_brakes COMMAND undorts_cab_brakes_test)

# The speed recorder's УКБМ check and КПД-3 screen, UndoRTS's.
add_executable(undorts_recorder_test recorder_test.cpp)
undorts_configure_target(undorts_recorder_test)
target_link_libraries(undorts_recorder_test PRIVATE undorts_simulation)
add_test(NAME undorts.recorder COMMAND undorts_recorder_test)

add_executable(undorts_klub_test klub_test.cpp)
undorts_configure_target(undorts_klub_test)
target_link_libraries(undorts_klub_test PRIVATE undorts_simulation)
add_test(NAME undorts.klub COMMAND undorts_klub_test)

add_executable(undorts_distributor_test distributor_test.cpp)
undorts_configure_target(undorts_distributor_test)
target_link_libraries(undorts_distributor_test PRIVATE undorts_simulation undorts_script)
target_compile_definitions(undorts_distributor_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.distributor COMMAND undorts_distributor_test)

# Cab keys held down repeat once per key delay (RTS 0x414340).
add_executable(undorts_key_repeat_test key_repeat_test.cpp ../viewer/src/key_repeat.cpp)
undorts_configure_target(undorts_key_repeat_test)
add_test(NAME undorts.key_repeat COMMAND undorts_key_repeat_test)

# UndoRTS's body motion: the track's errors, cars not in step, curves, joints.
add_executable(undorts_body_motion_test body_motion_test.cpp)
undorts_configure_target(undorts_body_motion_test)
target_link_libraries(undorts_body_motion_test PRIVATE undorts_simulation)
add_test(NAME undorts.body_motion COMMAND undorts_body_motion_test)

# A scenario train's timetable: its stops on the route, the boarding (F6, Ctrl+Num7).
add_executable(undorts_timetable_test timetable_test.cpp)
undorts_configure_target(undorts_timetable_test)
target_link_libraries(undorts_timetable_test PRIVATE undorts_simulation)
add_test(NAME undorts.timetable COMMAND undorts_timetable_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.timetable COMMAND undorts_timetable_test "${UNDORTS_TEST_ROOT}")
endif()

# The graphics settings the start menu and the game share: defaults, presets, what is written.
add_executable(undorts_graphics_settings_test graphics_settings_test.cpp ../viewer/src/graphics_settings.cpp ../viewer/src/viewer_state.cpp)
undorts_configure_target(undorts_graphics_settings_test)
undorts_copy_wgpu_runtime(undorts_graphics_settings_test)
target_link_libraries(undorts_graphics_settings_test PRIVATE undorts_renderer ZLIB::ZLIB)
add_test(NAME undorts.graphics_settings COMMAND undorts_graphics_settings_test)

# UndoRTS's dynamic weather: deterministic, without jumps, by the season, a change by hand.
add_executable(undorts_weather_cycle_test weather_cycle_test.cpp ../viewer/src/weather_cycle.cpp)
undorts_configure_target(undorts_weather_cycle_test)
target_include_directories(undorts_weather_cycle_test PRIVATE ${PROJECT_SOURCE_DIR}/include)
add_test(NAME undorts.weather_cycle COMMAND undorts_weather_cycle_test)

# The start menu's updates: versions, the release JSON, an archive laid over a folder.
if(TARGET undorts_update)
    add_executable(undorts_update_test update_test.cpp)
    undorts_configure_target(undorts_update_test)
    target_link_libraries(undorts_update_test PRIVATE undorts_update)
    add_test(NAME undorts.update COMMAND undorts_update_test)
endif()

add_executable(undorts_ui_text_test ui_text_test.cpp)
undorts_configure_target(undorts_ui_text_test)
target_link_libraries(undorts_ui_text_test PRIVATE undorts_text)
# It reads the server's sources for the keys it writes.
target_compile_definitions(undorts_ui_text_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.ui_text COMMAND undorts_ui_text_test)

# The legacy DLL host end to end with its fake locomotive DLL (no RTS content needed).
if(TARGET undorts_dllhost32)
    add_executable(undorts_dllhost_test dllhost_test.cpp)
    undorts_configure_target(undorts_dllhost_test)
    target_link_libraries(undorts_dllhost_test PRIVATE undorts_trainplugin)
    add_dependencies(undorts_dllhost_test undorts_dllhost32)
    add_test(NAME undorts.dllhost COMMAND undorts_dllhost_test
        "${UNDORTS_DLLHOST_DIR}/$<CONFIG>/undorts-dllhost32.exe"
        "${UNDORTS_DLLHOST_DIR}/$<CONFIG>/undorts_fake_loco.dll")
endif()
# The same with the 64-bit host and the fake locomotive built for x64.
if(TARGET undorts_dllhost_test AND TARGET undorts_dllhost64)
    add_dependencies(undorts_dllhost_test undorts_dllhost64)
    add_test(NAME undorts.dllhost64 COMMAND undorts_dllhost_test
        "${UNDORTS_DLLHOST64_DIR}/$<CONFIG>/undorts-dllhost64.exe"
        "${UNDORTS_DLLHOST64_DIR}/$<CONFIG>/undorts_fake_loco64.dll")
endif()

# A legacy DLL (through the x86 host) and a native plugin with the same logic
# give the same results for one scripted run (docs/train-dll.md, parity).
if(TARGET undorts_dllhost32 AND TARGET undorts_fake_native)
    add_executable(undorts_plugin_parity_test plugin_parity_test.cpp)
    undorts_configure_target(undorts_plugin_parity_test)
    target_link_libraries(undorts_plugin_parity_test PRIVATE undorts_trainplugin)
    add_dependencies(undorts_plugin_parity_test undorts_dllhost32 undorts_fake_native)
    add_test(NAME undorts.plugin_parity COMMAND undorts_plugin_parity_test
        "${UNDORTS_DLLHOST_DIR}/$<CONFIG>/undorts-dllhost32.exe"
        "${UNDORTS_DLLHOST_DIR}/$<CONFIG>/undorts_fake_loco.dll"
        "$<TARGET_FILE:undorts_fake_native>")
endif()

# Tests on real RTS content, when an installation is given:
#   cmake -DUNDORTS_TEST_ROOT=D:/Games/RTS ...
set(UNDORTS_TEST_ROOT "" CACHE PATH "RTS installation for content tests (empty: skipped)")
if(UNDORTS_TEST_ROOT AND TARGET undorts_dllhost32 AND TARGET undorts_train_check)
    # Every installed DLL loads, answers DLLVersion and accepts the host functions.
    add_test(NAME undorts.content.dll_probe COMMAND "${UNDORTS_DLLHOST_DIR}/$<CONFIG>/undorts-dllhost32.exe"
        --probe "${UNDORTS_TEST_ROOT}/TRAINS/TRAINSET" --rts "${UNDORTS_TEST_ROOT}/RTS")
    set_tests_properties(undorts.content.dll_probe PROPERTIES
        PASS_REGULAR_EXPRESSION "[0-9]+ accepted, [0-9]+ refused" FAIL_REGULAR_EXPRESSION "crashed")
    # The VL10k DLL drives the train simulation through the host.
    add_test(NAME undorts.content.dll_vl10k COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll tsrLoco_VL10k-1461 vl10k-1461a vl10k-1461b --script "${CMAKE_CURRENT_SOURCE_DIR}/data/vl10k.script")
    # Section b cut off and coupled back: the DLLs keep their state (RTS 0x4F995C).
    add_test(NAME undorts.content.dll_vl10k_couple COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll tsrLoco_VL10k-1461 vl10k-1461a vl10k-1461b --script "${CMAKE_CURRENT_SOURCE_DIR}/data/vl10k_couple.script")
    # The ED9M's reverser, a KEY switch the DLL locks while another head cab has its key in.
    add_test(NAME undorts.content.dll_ed9m COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0062 mdd_ED9M-0062_G mdd_ED9M-0062_M mdd_ED9M-0062_P mdd_ED9M-0062_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ed9m.script" --seconds 30)
    # Driven from the rear head car: its slaves from it outward, the far head car last.
    add_test(NAME undorts.content.dll_ed9m_rear COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0062 mdd_ED9M-0062_G mdd_ED9M-0062_M mdd_ED9M-0062_P mdd_ED9M-0062_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ed9m_rear.script" --seconds 11)
    # A turned cab's doors: the ED4M's rear head car (Flip in the consist)
    # and an ЭР9П placed the other way open the driver's left.
    add_test(NAME undorts.content.dll_ed4m_rear_doors COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll consist "ED4M-0050 4vag"
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ed4m_rear_doors.script" --seconds 11)
    add_test(NAME undorts.content.dll_er9p_turned_doors COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ER9P-218 mdd_ER9P_01! mdd_ER9P_02! mdd_ER9P_08 mdd_ER9P_09
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/er9p_turned_doors.script" --seconds 11)
    # The ЭР9П's 334 on UndoRTS's cab brakes: I charges, V vents.
    add_test(NAME undorts.content.dll_er9p_334 COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ER9P-199 mdd_ER9P_01 mdd_ER9P_02 mdd_ER9P_03 mdd_ER9P_09! --brakes undorts
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/er9p_334.script" --seconds 18)
    # The ЧС2's compressors at its DLL's rate: both, then one (its rate halved).
    add_test(NAME undorts.content.dll_chs2_compressors_both COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll tsrLoco_CHS2-077 tsrLoco_chs2-077 --start on --brakes undorts
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/chs2_compressors_both.script" --seconds 31)
    add_test(NAME undorts.content.dll_chs2_compressors_one COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll tsrLoco_CHS2-077 tsrLoco_chs2-077 --start on --brakes undorts
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/chs2_compressors_one.script" --seconds 31)
    # The EP20's two cabs: UndoRTS's valve takes the working one's handle.
    add_test(NAME undorts.content.dll_ep20_cabs COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP20-063 mdd_EP20-063 --start on --air own
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ep20_cabs.script" --seconds 11)
    # Changing ends on a six-car ED9M: the new cab's ЭПК key and КЛУБ.
    add_test(NAME undorts.content.dll_ed9m_change_ends COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ed9m_change_ends.script" --seconds 35)
    # UndoRTS's КЛУБ-У beside Brakes.dll's on the ED9M, step by step
    # (docs/brakes-dll-replacement.md, step 3): with the ЭК, and its modes.
    add_test(NAME undorts.content.klub_ed9m COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ed9m_klub.script" --klub shadow)
    add_test(NAME undorts.content.klub_ed9m_modes COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ed9m_klub_modes.script" --klub shadow)
    # Its screens beside Brakes.dll's: the БЛОК (2ЭС6, ЭП20), KLUB_BILTYPE 2
    # (ЭП2К), two cabs (ЭП20, ЭП2К, ЭП1), САУТ's speed (ЭП1); standing, the
    # ЭК, К799 and the aspects (tests/data/golden/klub_*.script).
    add_test(NAME undorts.content.klub_2es6 COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_2ES6-114 mdd_2ES6-114a mdd_2ES6-114b --start on --seconds 66
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/klub_2es6.script" --klub shadow)
    add_test(NAME undorts.content.klub_ep20 COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP20-001 mdd_EP20-001 --start on --seconds 66
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/klub_ep20.script" --klub shadow)
    add_test(NAME undorts.content.klub_ep2k COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP2K-025 mdd_EP2k-025 --start on --seconds 66
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/klub_ep2k.script" --klub shadow)
    # A DLL's own lamp colours (the ЭП2К's "Тускло / Ярко"): InternalLight
    # filled from the .sd and its changes taken back.
    add_test(NAME undorts.content.ep2k_lamp_dim COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP2K-025 mdd_EP2k-025 --start on --seconds 8
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ep2k_lamp_dim.script")
    # The САВПЭ's stops on Novokuznetsk (Prokopyevsk p.3 pass.): 14
    # platforms, each voiced from line 33 of Usavp.sms.
    add_test(NAME undorts.content.savpe_novokuznetsk COMMAND undorts_path_check "${UNDORTS_TEST_ROOT}" Novokuznetsk x "#30" --savpe)
    set_tests_properties(undorts.content.savpe_novokuznetsk PROPERTIES PASS_REGULAR_EXPRESSION "14 stops, 14 voiced \\(line 33\\)")
    add_test(NAME undorts.content.ep2d_saut_permitted COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP2D-0002 mdd_EP2D_LP_01 --start on --seconds 14
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ep2d_saut_permitted.script" --klub undorts)
    # The ЭП2Д braking by its trailer cars on UndoRTS's cab brakes: its motor
    # cars keep the electric brake, as under RTS (testers 2026-12-12).
    add_test(NAME undorts.content.ep2d_edt_trailers COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP2D-0181 mdd_EP2D_HP_01 mdd_EP2D_HP_02 mdd_EP2D_HP_03 mdd_EP2D_HP_04 mdd_EP2D_HP_10! mdd_EP2D_HP_09! --seconds 27
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ep2d_edt_trailers.script" --brakes undorts)
    # The ЭП2Д's 394 in Va with the ЭПТ on: no ЭПТ braking, the ВР by the
    # pipe alone (testers 2026-12-13: every cylinder at 3.8 by the ЭПТ).
    add_test(NAME undorts.content.ep2d_394_va COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP2D-0181 mdd_EP2D_HP_01 mdd_EP2D_HP_02 mdd_EP2D_HP_03 mdd_EP2D_HP_04 mdd_EP2D_HP_10! mdd_EP2D_HP_09! --start on
        --seconds 43 --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ep2d_394_va.script" --brakes undorts --numbers books)
    add_test(NAME undorts.content.klub_ep1 COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP1-002 mdd_EP1-002_RTS --start on --seconds 66
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/klub_ep1.script" --klub shadow)
    # The same in the game's way: UndoRTS's КЛУБ in place of Brakes.dll's
    # (Brakes.dll's switched off), on the realistic air and UndoRTS's brakes.
    # ТСКБМ (PB_SETUP 4) in UndoRTS's КЛУБ: beside Brakes.dll's, and working the train.
    add_test(NAME undorts.content.klub_ed9m_tskbm COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ed9m_tskbm.script" --klub shadow)
    add_test(NAME undorts.content.klub_ed9m_tskbm_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ed9m_tskbm.script" --klub undorts --brakes undorts)
    # Brakes.dll not loaded where every part of it is UndoRTS's (the КЛУБ's
    # cabs on UndoRTS's brakes; docs/brakes-dll-replacement.md "The rest", 7).
    add_test(NAME undorts.content.klub_ed9m_no_brakes_dll COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ed9m_klub.script" --klub undorts --brakes undorts --brakes-dll none)
    add_test(NAME undorts.content.klub_ep20_no_brakes_dll COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP20-001 mdd_EP20-001 --start on --seconds 66
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/klub_ep20.script" --klub undorts --brakes undorts --brakes-dll none)
    # The speed recorder and ALSN vigilance of a cab without the КЛУБ
    # (SL_SPEED1, the ВЛ10): beside Brakes.dll's, and working the train.
    add_test(NAME undorts.content.recorder_vl10 COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_vl10-127 mdd_VL10-127A mdd_VL10-127B --start on --seconds 680
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/vl10_recorder.script" --klub shadow)
    # A ВЛ85 with САУТ (PB_SETUP 17): its vigilance waits for САУТ's power.
    add_test(NAME undorts.content.recorder_vl85_saut COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_VL85-200 mdd_VL85-200a mdd_VL85-200b --start on --seconds 60
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/vl85_saut_recorder.script" --klub shadow)
    # Without Brakes.dll: a ВЛ85 with САУТ alone and a ВЛ80с with the КПД
    # stand silent.
    add_test(NAME undorts.content.recorder_vl85_saut_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_VL85-165 mdd_VL85-165a mdd_VL85-165b --start on --seconds 31
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/recorder_no_brakes_dll.script" --klub undorts --brakes undorts --brakes-dll none)
    # A 2ТЭ116's speed recorder: no code ahead is Б, the ВК's Б on К stays
    # (testers 2026-12-12); Brakes.dll's and UndoRTS's on one script.
    add_test(NAME undorts.content.recorder_vk_white COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_2TE116-773 mdd_2te116-773a mdd_2te116-773b --start on --seconds 41
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/recorder_vk_white.script")
    add_test(NAME undorts.content.recorder_vk_white_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_2TE116-773 mdd_2te116-773a mdd_2te116-773b --start on --seconds 41
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/recorder_vk_white.script" --klub undorts --brakes undorts --brakes-dll none)
    # UndoRTS's brake gauges on the cab's displays the train's DLL reads:
    # the 2ЭС6's ТЦ1 from its ТЦ2 (testers 2026-12-10).
    add_test(NAME undorts.content.2es6_cylinder_gauges COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_2ES6-474 mdd_2ES6-474a mdd_2ES6-474b --start on --seconds 21
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/2es6_cylinder_gauges.script" --klub undorts --brakes undorts --brakes-dll none)
    add_test(NAME undorts.content.vl80s_kpd_gauges COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_VL80s-1274 vl80s-1274a vl80s-1274b --start on --seconds 10
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/vl80s_kpd_gauges.script" --klub undorts --brakes undorts --brakes-dll none)
    add_test(NAME undorts.content.recorder_vl80_kpd_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_VL80cm-3001 mdd_VL80cm-3001a mdd_VL80cm-3001b --start on --seconds 31
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/recorder_no_brakes_dll.script" --klub undorts --brakes undorts --brakes-dll none)
    # The ВЛ10's compressor on UndoRTS's brakes: none under 25 kV AC (a DC
    # engine), its governor under 3 kV DC (testers 2026-11-23).
    foreach(kind ac dc)
        add_test(NAME undorts.content.vl10_compressor_${kind} COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
            --dll mdd_vl10u-053 mdd_VL10u-053A mdd_VL10u-053B --start on --brakes undorts --seconds 150
            --script "${CMAKE_CURRENT_SOURCE_DIR}/data/vl10_compressor_${kind}.script")
    endforeach()
    # The Д1's second diesel from the head cab: the control cable through
    # its trailers (SMECable in the .rtswag's Wagon block; testers 2026-11-30).
    add_test(NAME undorts.content.d1_second_diesel COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll tsrDMU_D1-770_RTS D1-770-1-rts D1-770-2-rts D1-770-4-rts D1-770-3-rts --start on --seconds 45
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/d1_second_diesel.script")
    # The ВЛ82М's armrest: its DLL reads the cab's windows (testers 2026-12-01).
    add_test(NAME undorts.content.vl82m_armrest COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll ev_VL82m-032 vl82m-032a vl82m-032b --start on --seconds 8
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/vl82m_armrest.script")
    # The 2TE10L's and TEP10L's driver's armrest: their DLL reads the cab's
    # windows as RTS fills them (testers 2026-12-10).
    add_test(NAME undorts.content.te10l_armrest COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_2TE10L-3621 2TE10L-3621a 2TE10L-3621b --start on --seconds 6
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/te10l_armrest.script")
    add_test(NAME undorts.content.tep10l_armrest COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_TEP10L-115 TEP10L-115 --start on --seconds 6
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/te10l_armrest.script")
    add_test(NAME undorts.content.recorder_vl10_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_vl10-127 mdd_VL10-127A mdd_VL10-127B --start on --seconds 680
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/vl10_recorder.script" --klub undorts --brakes undorts)
    # The same without Brakes.dll at all (2026-11-24): the cab without the
    # КЛУБ, its vigilance the speed recorder's, the ALSN delay UndoRTS's.
    add_test(NAME undorts.content.recorder_vl10_no_brakes_dll COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_vl10-127 mdd_VL10-127A mdd_VL10-127B --start on --seconds 680
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/vl10_recorder.script" --klub undorts --brakes undorts --brakes-dll none)
    # САУТ (PB_SETUP 1) in UndoRTS's КЛУБ, working the train.
    add_test(NAME undorts.content.klub_ed9m_saut_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ed9m_saut.script" --seconds 600 --klub undorts --brakes undorts)
    add_test(NAME undorts.content.klub_ed9m_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ed9m_klub.script" --klub undorts --brakes undorts)
    add_test(NAME undorts.content.klub_ed9m_modes_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0060 mdd_ED9M-0060_G mdd_ED9M-0060_M mdd_ED9M-0060_P mdd_ED9M-0060_M mdd_ED9M-0060_MR mdd_ED9M-0060_GR
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ed9m_klub_modes.script" --klub undorts --brakes undorts)
    # The start state: the ED9M started cold.
    add_test(NAME undorts.content.dll_ed9m_cold COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_ED9M-0062 mdd_ED9M-0062_G mdd_ED9M-0062_GR --start cold
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ed9m_cold.script" --seconds 2)
endif()

# The installed routes' electrification: Pavlovsk AC and DC, Kuban AC,
# Chernyshevsk DC.
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.electrification COMMAND undorts_electrification_test "${UNDORTS_TEST_ROOT}")
endif()

# The installed routes' track retarders (Novokuznetsk, Stepy_Priazovya):
# every point on the track.
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.retarders COMMAND undorts_retarder_test "${UNDORTS_TEST_ROOT}")
endif()

# The engineer on foot in the VL10k's cab: sits, stands, walks through the
# doors, gets off and climbs in.
if(UNDORTS_TEST_ROOT AND TARGET undorts_viewer)
    add_executable(undorts_engineer_test engineer_test.cpp
        ../viewer/src/cab_view.cpp ../viewer/src/cab_screens.cpp ../viewer/src/screen_glyphs.cpp ../viewer/src/engineer.cpp ../viewer/src/walk_rules.cpp ../viewer/src/key_layout.cpp ../viewer/src/camera.cpp)
    undorts_configure_target(undorts_engineer_test)
    target_link_libraries(undorts_engineer_test PRIVATE undorts_assets undorts_audio undorts_formats undorts_renderer undorts_trainplugin undorts_text)
    add_test(NAME undorts.content.engineer_vl10k COMMAND undorts_engineer_test "${UNDORTS_TEST_ROOT}")
endif()

# The engineer's walking rules without content: the way out through a cab's
# outer door by its rooms (the M62's cab.sd), the see-through primitives of
# world objects he walks through (trees' cards, grass).
add_executable(undorts_walk_rules_test walk_rules_test.cpp ../viewer/src/walk_rules.cpp)
undorts_configure_target(undorts_walk_rules_test)
target_link_libraries(undorts_walk_rules_test PRIVATE undorts_formats undorts_core glm::glm)
add_test(NAME undorts.walk_rules COMMAND undorts_walk_rules_test)

# UndoRTS's braking sound: the squeal's highs remade, a train braking to a
# stop squeals, its moan ends with the stop, all quiet standing.
add_executable(undorts_brake_squeal_test brake_squeal_test.cpp ../viewer/src/train_extra_sounds.cpp)
undorts_configure_target(undorts_brake_squeal_test)
target_link_libraries(undorts_brake_squeal_test PRIVATE undorts_audio undorts_core)
add_test(NAME undorts.brake_squeal COMMAND undorts_brake_squeal_test)

# UndoRTS's pantograph arcs: at the touch and the leaving, on ice only at
# the leading pantograph, none on a dead line; the made crack.
add_executable(undorts_pantograph_arcs_test pantograph_arcs_test.cpp ../viewer/src/pantograph_arcs.cpp)
undorts_configure_target(undorts_pantograph_arcs_test)
target_link_libraries(undorts_pantograph_arcs_test PRIVATE undorts_audio undorts_core)
add_test(NAME undorts.pantograph_arcs COMMAND undorts_pantograph_arcs_test)

add_executable(undorts_discord_presence_test discord_presence_test.cpp)
undorts_configure_target(undorts_discord_presence_test)
target_link_libraries(undorts_discord_presence_test PRIVATE undorts_platform)
add_test(NAME undorts.discord_presence COMMAND undorts_discord_presence_test)

add_executable(undorts_log_console_test log_console_test.cpp)
undorts_configure_target(undorts_log_console_test)
undorts_copy_wgpu_runtime(undorts_log_console_test)
target_link_libraries(undorts_log_console_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.log_console COMMAND undorts_log_console_test)

add_executable(undorts_console_place_test console_place_test.cpp)
undorts_configure_target(undorts_console_place_test)
undorts_copy_wgpu_runtime(undorts_console_place_test)
target_link_libraries(undorts_console_place_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.console_place COMMAND undorts_console_place_test)

# The handover's state into the train that took the cars in (net_session.cpp).
add_executable(undorts_handover_merge_test handover_merge_test.cpp)
undorts_configure_target(undorts_handover_merge_test)
undorts_copy_wgpu_runtime(undorts_handover_merge_test)
target_link_libraries(undorts_handover_merge_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.handover_merge COMMAND undorts_handover_merge_test)

# The gamepad as the keyboard and the mouse (viewer/src/gamepad.cpp).
add_executable(undorts_gamepad_test gamepad_test.cpp)
undorts_configure_target(undorts_gamepad_test)
undorts_copy_wgpu_runtime(undorts_gamepad_test)
target_link_libraries(undorts_gamepad_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.gamepad COMMAND undorts_gamepad_test)

add_executable(undorts_savpe_test savpe_test.cpp)
undorts_configure_target(undorts_savpe_test)
target_link_libraries(undorts_savpe_test PRIVATE undorts_simulation)
add_test(NAME undorts.savpe COMMAND undorts_savpe_test)

add_executable(undorts_ray_mask_test ray_mask_test.cpp)
undorts_configure_target(undorts_ray_mask_test)
target_link_libraries(undorts_ray_mask_test PRIVATE undorts_renderer)
add_test(NAME undorts.ray_mask COMMAND undorts_ray_mask_test)
add_executable(undorts_ray_hit_test ray_hit_test.cpp)
undorts_configure_target(undorts_ray_hit_test)
undorts_copy_wgpu_runtime(undorts_ray_hit_test)
target_link_libraries(undorts_ray_hit_test PRIVATE undorts_renderer)
# The surface a ray meets on the GPU, once a graphics API (skipped without ray queries).
add_test(NAME undorts.ray_hit.vulkan COMMAND undorts_ray_hit_test vulkan)
add_test(NAME undorts.ray_hit.dx12 COMMAND undorts_ray_hit_test dx12)

add_executable(undorts_opacity_micromap_test opacity_micromap_test.cpp)
undorts_configure_target(undorts_opacity_micromap_test)
target_link_libraries(undorts_opacity_micromap_test PRIVATE undorts_renderer)
add_test(NAME undorts.opacity_micromap COMMAND undorts_opacity_micromap_test)

# ZDSimulator routes: the files read, the side tracks laid out (a made-up route).
add_executable(undorts_zds_route_test zds_route_test.cpp ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/layout.cpp)
undorts_configure_target(undorts_zds_route_test)
target_link_libraries(undorts_zds_route_test PRIVATE undorts_formats undorts_core glm::glm)
add_test(NAME undorts.zds_route COMMAND undorts_zds_route_test)

# Dynamic track: a world file's Dyntrack read, RTS's piece of track bent along it.
add_executable(undorts_dynamic_track_test dynamic_track_test.cpp)
undorts_configure_target(undorts_dynamic_track_test)
target_link_libraries(undorts_dynamic_track_test PRIVATE undorts_renderer undorts_formats undorts_core glm::glm)
add_test(NAME undorts.dynamic_track COMMAND undorts_dynamic_track_test)

# A car whose files are not here: its stand-in and its dark box.
add_executable(undorts_stand_in_car_test stand_in_car_test.cpp)
undorts_configure_target(undorts_stand_in_car_test)
target_link_libraries(undorts_stand_in_car_test PRIVATE undorts_renderer undorts_formats undorts_core glm::glm)
add_test(NAME undorts.stand_in_car COMMAND undorts_stand_in_car_test)

# The ZDS converter's RTS route: main tracks fitted, written, read back and walked.
add_executable(undorts_zds_rts_route_test zds_rts_route_test.cpp ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/layout.cpp
               ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/route_writer.cpp ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/location.cpp
               ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/convert.cpp ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/msts_text.cpp
               ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/textures.cpp ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/shape_writer.cpp
               ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/scenery.cpp ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/lamps.cpp
               ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/signal_set.cpp ${CMAKE_SOURCE_DIR}/tools/zds-convert/src/electrification.cpp)
undorts_configure_target(undorts_zds_rts_route_test)
target_link_libraries(undorts_zds_rts_route_test PRIVATE undorts_simulation undorts_formats undorts_core glm::glm ZLIB::ZLIB)
add_test(NAME undorts.zds_rts_route COMMAND undorts_zds_rts_route_test)

# The map editor's shell: a point in the game panel, the target's steady
# size, the MCP server (both protocol eras, token, Origin, HTTP).
if(TARGET undorts_editor)
    add_executable(undorts_editor_test editor_test.cpp)
    undorts_configure_target(undorts_editor_test)
    target_link_libraries(undorts_editor_test PRIVATE undorts_editor undorts_mcp undorts_core)
    add_test(NAME undorts.editor COMMAND undorts_editor_test)
    # Its live world (docs/editor.md 3.1): steps, undo, paste, lights.
    add_executable(undorts_editor_world_test editor_world_test.cpp)
    undorts_configure_target(undorts_editor_world_test)
    target_link_libraries(undorts_editor_world_test PRIVATE undorts_editor undorts_project undorts_assets undorts_scene undorts_core)
    target_include_directories(undorts_editor_world_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_world COMMAND undorts_editor_world_test)
endif()

add_executable(undorts_moving_cars_test moving_cars_test.cpp)
undorts_configure_target(undorts_moving_cars_test)
target_link_libraries(undorts_moving_cars_test PRIVATE undorts_renderer)
add_test(NAME undorts.moving_cars COMMAND undorts_moving_cars_test)

# UndoRTS's own model (docs/editor.md, 2.2): the .orc container, the MSTS
# shape importer, the import cache.
add_executable(undorts_asset_model_test asset_model_test.cpp)
undorts_configure_target(undorts_asset_model_test)
target_link_libraries(undorts_asset_model_test PRIVATE undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.asset_model COMMAND undorts_asset_model_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.asset_model COMMAND undorts_asset_model_test "${UNDORTS_TEST_ROOT}")
endif()

# UndoRTS's own terrain tile and the height sampler (docs/editor.md 3.2).
add_executable(undorts_terrain_tile_test terrain_tile_test.cpp)
undorts_configure_target(undorts_terrain_tile_test)
target_link_libraries(undorts_terrain_tile_test PRIVATE undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.terrain_tile COMMAND undorts_terrain_tile_test)

# The glTF importer (docs/editor.md 3.1): a small glTF made by the test.
add_executable(undorts_gltf_import_test gltf_import_test.cpp)
undorts_configure_target(undorts_gltf_import_test)
target_link_libraries(undorts_gltf_import_test PRIVATE undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.gltf_import COMMAND undorts_gltf_import_test)

# Projects and building them into routes (docs/editor.md, 2.3).
add_executable(undorts_project_build_test project_build_test.cpp)
undorts_configure_target(undorts_project_build_test)
target_link_libraries(undorts_project_build_test PRIVATE undorts_project)
add_test(NAME undorts.project_build COMMAND undorts_project_build_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.project_build COMMAND undorts_project_build_test "${UNDORTS_TEST_ROOT}")
endif()

# A world tile as a scene and back (docs/editor.md, 2.5).
add_executable(undorts_world_scene_test world_scene_test.cpp)
undorts_configure_target(undorts_world_scene_test)
target_link_libraries(undorts_world_scene_test PRIVATE undorts_assets)
add_test(NAME undorts.world_scene COMMAND undorts_world_scene_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.world_scene COMMAND undorts_world_scene_test "${UNDORTS_TEST_ROOT}")
endif()

# The track retarders' sound (viewer/src/retarder_sounds.cpp): triggers,
# the cars braked, UndoRTS's own script.
add_executable(undorts_retarder_sounds_test retarder_sounds_test.cpp)
undorts_configure_target(undorts_retarder_sounds_test)
undorts_copy_wgpu_runtime(undorts_retarder_sounds_test)
target_link_libraries(undorts_retarder_sounds_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.retarder_sounds COMMAND undorts_retarder_sounds_test)

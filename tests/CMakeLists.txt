# A test that falls on the build server and nowhere else: debug information in
# its program and in `library`, a PDB beside it, for the stack its crash report
# prints (crash_stack.hpp). /Z7: in the objects, as sccache wants; the code
# stays the same.
function(undorts_test_with_pdb test library)
    if(MSVC)
        target_compile_options(${test} PRIVATE /Z7)
        target_compile_options(${library} PRIVATE /Z7)
        target_link_options(${test} PRIVATE /DEBUG /OPT:REF /OPT:ICF)
    endif()
endfunction()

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

# What a pixel of the models' shader pays for, counted in its WGSL.
add_executable(undorts_pixel_cost_test pixel_cost_test.cpp)
undorts_configure_target(undorts_pixel_cost_test)
target_compile_definitions(undorts_pixel_cost_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.pixel_cost COMMAND undorts_pixel_cost_test)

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

add_executable(undorts_grass_blockers_test grass_blockers_test.cpp)
undorts_configure_target(undorts_grass_blockers_test)
undorts_copy_wgpu_runtime(undorts_grass_blockers_test)
target_link_libraries(undorts_grass_blockers_test PRIVATE undorts_renderer)
add_test(NAME undorts.grass_blockers COMMAND undorts_grass_blockers_test)

add_executable(undorts_grass_growing_test grass_growing_test.cpp)
undorts_configure_target(undorts_grass_growing_test)
undorts_copy_wgpu_runtime(undorts_grass_growing_test)
target_link_libraries(undorts_grass_growing_test PRIVATE undorts_renderer)
add_test(NAME undorts.grass_growing COMMAND undorts_grass_growing_test)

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

# The spheres tested four at a time (renderer/sphere_cull.hpp) against the plain tests.
add_executable(undorts_sphere_cull_test sphere_cull_test.cpp)
undorts_configure_target(undorts_sphere_cull_test)
undorts_copy_wgpu_runtime(undorts_sphere_cull_test)
target_link_libraries(undorts_sphere_cull_test PRIVATE undorts_renderer)
add_test(NAME undorts.sphere_cull COMMAND undorts_sphere_cull_test)

# The route's still objects, tiles coming and going: the list brought over against one made from nothing.
add_executable(undorts_still_objects_test still_objects_test.cpp)
undorts_configure_target(undorts_still_objects_test)
undorts_copy_wgpu_runtime(undorts_still_objects_test)
target_include_directories(undorts_still_objects_test PRIVATE ${CMAKE_SOURCE_DIR}/viewer/src)
target_link_libraries(undorts_still_objects_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.still_objects COMMAND undorts_still_objects_test)

add_executable(undorts_thin_wires_test thin_wires_test.cpp)
undorts_configure_target(undorts_thin_wires_test)
undorts_copy_wgpu_runtime(undorts_thin_wires_test)
target_link_libraries(undorts_thin_wires_test PRIVATE undorts_renderer)
add_test(NAME undorts.renderer_thin_wires COMMAND undorts_thin_wires_test)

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

# A car's data by its description (docs/mods-api.md §6.5): read by a path,
# set for one car alone on its own copy, which its train reads.
add_executable(undorts_car_data_test car_data_test.cpp)
undorts_configure_target(undorts_car_data_test)
target_link_libraries(undorts_car_data_test PRIVATE undorts_simulation)
add_test(NAME undorts.car_data COMMAND undorts_car_data_test)

add_executable(undorts_scene_test scene_test.cpp)
undorts_configure_target(undorts_scene_test)
target_link_libraries(undorts_scene_test PRIVATE undorts_scene undorts_simulation undorts_text)
add_test(NAME undorts.scene COMMAND undorts_scene_test)

add_executable(undorts_pneumatics_test pneumatics_test.cpp)
undorts_configure_target(undorts_pneumatics_test)
target_link_libraries(undorts_pneumatics_test PRIVATE undorts_pneumatics)
add_test(NAME undorts.pneumatics COMMAND undorts_pneumatics_test)

add_executable(undorts_pneumatics_devices_test pneumatics_devices_test.cpp)
undorts_configure_target(undorts_pneumatics_devices_test)
target_link_libraries(undorts_pneumatics_devices_test PRIVATE undorts_pneumatics)
add_test(NAME undorts.pneumatics.devices COMMAND undorts_pneumatics_devices_test)

add_executable(undorts_pneumatics_car_test pneumatics_car_test.cpp)
undorts_configure_target(undorts_pneumatics_car_test)
target_link_libraries(undorts_pneumatics_car_test PRIVATE undorts_pneumatics)
add_test(NAME undorts.pneumatics.car COMMAND undorts_pneumatics_car_test)

add_executable(undorts_pneumatics_292_test pneumatics_292_test.cpp)
undorts_configure_target(undorts_pneumatics_292_test)
target_link_libraries(undorts_pneumatics_292_test PRIVATE undorts_pneumatics)
add_test(NAME undorts.pneumatics.292 COMMAND undorts_pneumatics_292_test)

# The catalogue of references (docs/pneumatics.md): what undorts-pneumatics
# catalogue prints, its runs on several threads.
add_executable(undorts_pneumatics_catalogue_test pneumatics_catalogue_test.cpp
    ${PROJECT_SOURCE_DIR}/tools/pneumatics/src/catalogue.cpp ${PROJECT_SOURCE_DIR}/tools/pneumatics/src/stock.cpp)
undorts_configure_target(undorts_pneumatics_catalogue_test)
target_include_directories(undorts_pneumatics_catalogue_test PRIVATE ${PROJECT_SOURCE_DIR}/tools/pneumatics/src)
target_link_libraries(undorts_pneumatics_catalogue_test PRIVATE undorts_simulation undorts_formats undorts_pneumatics)
add_test(NAME undorts.pneumatics.catalogue COMMAND undorts_pneumatics_catalogue_test)

add_executable(undorts_train_test train_test.cpp)
undorts_configure_target(undorts_train_test)
target_link_libraries(undorts_train_test PRIVATE undorts_simulation undorts_formats undorts_pneumatics)
target_compile_definitions(undorts_train_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.train COMMAND undorts_train_test)

# The world's step whatever order its trains step in (docs/net-protocol-v2.md,
# step 3: "State ownership" 4 and 6).
add_executable(undorts_world_order_test world_order_test.cpp)
undorts_configure_target(undorts_world_order_test)
target_link_libraries(undorts_world_order_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.world_order COMMAND undorts_world_order_test)

add_executable(undorts_world_threads_test world_threads_test.cpp)
undorts_configure_target(undorts_world_threads_test)
target_link_libraries(undorts_world_threads_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.world_threads COMMAND undorts_world_threads_test)

# A switch under a train is never free nor thrown: a train following another
# closer than ClearanceDist (2026-12-14).
add_executable(undorts_junction_occupancy_test junction_occupancy_test.cpp)
undorts_configure_target(undorts_junction_occupancy_test)
target_link_libraries(undorts_junction_occupancy_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.junction_occupancy COMMAND undorts_junction_occupancy_test)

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

# A train display's canvas (docs/train-displays.md, "The canvas"): the
# commands checked and carried out, a display's Luau script drawing with
# Garry's Mod's surface functions. No GPU.
add_executable(undorts_display_canvas_test display_canvas_test.cpp ../viewer/src/display_canvas.cpp ../viewer/src/display_script.cpp)
undorts_configure_target(undorts_display_canvas_test)
target_link_libraries(undorts_display_canvas_test PRIVATE undorts_formats undorts_script)
add_test(NAME undorts.display_canvas COMMAND undorts_display_canvas_test)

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
add_executable(undorts_cab_screen_sampling_test cab_screen_sampling_test.cpp ../viewer/src/cab_screens.cpp ../viewer/src/screen_glyphs.cpp ../viewer/src/screen_glow.cpp)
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

# The САВПЭ's screen as a vacuum fluorescent display: its text's colour and
# glow, the other displays as they were.
add_executable(undorts_screen_glow_test screen_glow_test.cpp ../viewer/src/cab_screens.cpp ../viewer/src/screen_glyphs.cpp ../viewer/src/screen_glow.cpp)
undorts_configure_target(undorts_screen_glow_test)
target_link_libraries(undorts_screen_glow_test PRIVATE undorts_formats undorts_core glm::glm)
add_test(NAME undorts.screen_glow COMMAND undorts_screen_glow_test)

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
target_link_libraries(undorts_server_test PRIVATE undorts_server ZLIB::ZLIB)
target_compile_definitions(undorts_server_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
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

# Where the cars of a network game go to be worked (docs/cargo.md,
# "Destinations"): chosen by the server, told to the players, ordered by
# hand, kept through cuts and placements; with the content, Kuban's.
add_executable(undorts_car_destinations_test car_destinations_test.cpp)
undorts_configure_target(undorts_car_destinations_test)
target_link_libraries(undorts_car_destinations_test PRIVATE undorts_server)
add_test(NAME undorts.car_destinations COMMAND undorts_car_destinations_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.car_destinations COMMAND undorts_car_destinations_test "${UNDORTS_TEST_ROOT}")
endif()

# The points where freight trains appear (docs/server.md): the train made of
# what is installed, the track it is put on, how many are kept, their file;
# with the content, an electrified route's and one without a wire.
add_executable(undorts_spawn_points_test spawn_points_test.cpp)
undorts_configure_target(undorts_spawn_points_test)
target_link_libraries(undorts_spawn_points_test PRIVATE undorts_server)
add_test(NAME undorts.spawn_points COMMAND undorts_spawn_points_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.spawn_points COMMAND undorts_spawn_points_test "${UNDORTS_TEST_ROOT}")
endif()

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

    # Every loop of the shaders has a constant over it (their modules go without wgpu's count).
    add_executable(undorts_shader_loops_test shader_loops_test.cpp)
    undorts_configure_target(undorts_shader_loops_test)
    target_compile_definitions(undorts_shader_loops_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    target_link_libraries(undorts_shader_loops_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_shader_loops_test)
    add_test(NAME undorts.shader_loops COMMAND undorts_shader_loops_test)

    # The sky's light over its round of six frames: what a whole one makes.
    add_executable(undorts_sky_light_round_test sky_light_round_test.cpp)
    undorts_configure_target(undorts_sky_light_round_test)
    target_link_libraries(undorts_sky_light_round_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_sky_light_round_test)
    add_test(NAME undorts.sky_light_round COMMAND undorts_sky_light_round_test)

    # A lamp's cone test (rts_light_shapes.hpp): no point the light's shape lights is left out.
    add_executable(undorts_light_cone_test light_cone_test.cpp)
    undorts_configure_target(undorts_light_cone_test)
    target_link_libraries(undorts_light_cone_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_light_cone_test)
    add_test(NAME undorts.light_cone COMMAND undorts_light_cone_test)

    # The clusters' lamps (effects/light_clusters.wgsl) on the video card: none reaching a point is lost.
    add_executable(undorts_light_cluster_test light_cluster_test.cpp)
    undorts_configure_target(undorts_light_cluster_test)
    target_link_libraries(undorts_light_cluster_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_light_cluster_test)
    add_test(NAME undorts.light_clusters COMMAND undorts_light_cluster_test)

    # Every scene shader builds into its pipelines (models, terrain, tone pass).
    add_executable(undorts_shader_compile_test shader_compile_test.cpp)
    undorts_configure_target(undorts_shader_compile_test)
    target_link_libraries(undorts_shader_compile_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_shader_compile_test)
    add_test(NAME undorts.shader_compile COMMAND undorts_shader_compile_test)

    # The ground after the solid models: the picture as with the ground first.
    add_executable(undorts_ground_order_test ground_order_test.cpp)
    undorts_configure_target(undorts_ground_order_test)
    target_link_libraries(undorts_ground_order_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_ground_order_test)
    add_test(NAME undorts.ground_order COMMAND undorts_ground_order_test)

    # The models' short shader draws what the whole one draws.
    add_executable(undorts_plain_shader_test plain_shader_test.cpp)
    undorts_configure_target(undorts_plain_shader_test)
    target_link_libraries(undorts_plain_shader_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_plain_shader_test)
    add_test(NAME undorts.plain_shader COMMAND undorts_plain_shader_test)

    # Models made on the loading threads while their shared pages are first drawn from: none lost.
    add_executable(undorts_model_pages_test model_pages_test.cpp)
    undorts_configure_target(undorts_model_pages_test)
    target_link_libraries(undorts_model_pages_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_model_pages_test)
    add_test(NAME undorts.model_pages COMMAND undorts_model_pages_test)

    # They fell on the build server's software Direct3D 12 and not on this
    # system's (2026-12-26).
    foreach(test IN ITEMS undorts_ground_order_test undorts_plain_shader_test undorts_model_pages_test)
        undorts_test_with_pdb(${test} undorts_renderer)
    endforeach()

    # Lights whose texture gives none (a route board's black letters) laid over, lamps added.
    add_executable(undorts_glow_paint_test glow_paint_test.cpp)
    undorts_configure_target(undorts_glow_paint_test)
    target_link_libraries(undorts_glow_paint_test PRIVATE undorts_renderer)
    undorts_copy_wgpu_runtime(undorts_glow_paint_test)
    add_test(NAME undorts.glow_paint COMMAND undorts_glow_paint_test)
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
    # Collapsed windows as wide as their title (ui/layout.hpp, 2026-12-22).
    add_executable(undorts_collapsed_windows_test collapsed_windows_test.cpp)
    undorts_configure_target(undorts_collapsed_windows_test)
    target_link_libraries(undorts_collapsed_windows_test PRIVATE undorts_ui)
    add_test(NAME undorts.collapsed_windows COMMAND undorts_collapsed_windows_test)
    # The start menu's Mods tab, its boxes and buttons pressed (2026-12-25).
    if(TARGET undorts_mods_tab)
        add_executable(undorts_mods_tab_test mods_tab_test.cpp)
        undorts_configure_target(undorts_mods_tab_test)
        target_link_libraries(undorts_mods_tab_test PRIVATE undorts_mods_tab)
        add_test(NAME undorts.mods_tab COMMAND undorts_mods_tab_test)
    endif()
    # The map's names kept apart (label_layout.hpp, 2026-12-21).
    add_executable(undorts_trackmap_labels_test trackmap_labels_test.cpp)
    undorts_configure_target(undorts_trackmap_labels_test)
    target_link_libraries(undorts_trackmap_labels_test PRIVATE undorts_trackmap)
    add_test(NAME undorts.trackmap_labels COMMAND undorts_trackmap_labels_test)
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

# Where a route is on the globe: its own point's projection, MSTS's map, the .trk's block.
add_executable(undorts_route_geo_test route_geo_test.cpp)
undorts_configure_target(undorts_route_geo_test)
target_link_libraries(undorts_route_geo_test PRIVATE undorts_formats)
add_test(NAME undorts.route_geo COMMAND undorts_route_geo_test)

# Marks and lines out of .gpx, .kml and .kmz files.
add_executable(undorts_geo_marks_test geo_marks_test.cpp)
undorts_configure_target(undorts_geo_marks_test)
target_link_libraries(undorts_geo_marks_test PRIVATE undorts_formats)
add_test(NAME undorts.geo_marks COMMAND undorts_geo_marks_test)

add_executable(undorts_cargo_test cargo_test.cpp)
undorts_configure_target(undorts_cargo_test)
target_link_libraries(undorts_cargo_test PRIVATE undorts_formats)
target_compile_definitions(undorts_cargo_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.cargo COMMAND undorts_cargo_test)

# The ЕТСНГ cargo classifier (etsng/): its table, the search, the codes of the
# game's kinds; with the content, of the installation's.
add_executable(undorts_etsng_test etsng_test.cpp)
undorts_configure_target(undorts_etsng_test)
target_link_libraries(undorts_etsng_test PRIVATE undorts_etsng undorts_formats undorts_core)
target_compile_definitions(undorts_etsng_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.etsng COMMAND undorts_etsng_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.etsng COMMAND undorts_etsng_test "${UNDORTS_TEST_ROOT}")
endif()

add_executable(undorts_cargo_sim_test cargo_sim_test.cpp)
undorts_configure_target(undorts_cargo_sim_test)
target_link_libraries(undorts_cargo_sim_test PRIVATE undorts_simulation undorts_formats)
add_test(NAME undorts.cargo_sim COMMAND undorts_cargo_sim_test)

# The industries: labels, places of work, where a car goes next (docs/cargo.md); with the
# content, Kuban's.
add_executable(undorts_industry_test industry_test.cpp)
undorts_configure_target(undorts_industry_test)
target_link_libraries(undorts_industry_test PRIVATE undorts_industry undorts_simulation undorts_formats)
target_compile_definitions(undorts_industry_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.industry COMMAND undorts_industry_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.industry COMMAND undorts_industry_test "${UNDORTS_TEST_ROOT}")
endif()

# A car loaded from the start (docs/cargo.md, "Loaded from the start"): a
# consist's FreightAnim that names a cargo is the car's load, one that names
# none stays fastened; the loads a placement keeps.
add_executable(undorts_consist_cargo_test consist_cargo_test.cpp)
undorts_configure_target(undorts_consist_cargo_test)
target_link_libraries(undorts_consist_cargo_test PRIVATE undorts_net_world undorts_net undorts_simulation undorts_formats)
add_test(NAME undorts.consist_cargo COMMAND undorts_consist_cargo_test)

# A car's weight limit from its loaded pair, *e.wag and *f.wag (docs/cargo.md,
# "A car's weight limit"); with the content, the cars that get one.
add_executable(undorts_loaded_pair_test loaded_pair_test.cpp)
undorts_configure_target(undorts_loaded_pair_test)
target_link_libraries(undorts_loaded_pair_test PRIVATE undorts_industry undorts_net_world undorts_net undorts_simulation undorts_formats undorts_core)
add_test(NAME undorts.loaded_pair COMMAND undorts_loaded_pair_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.loaded_pair COMMAND undorts_loaded_pair_test "${UNDORTS_TEST_ROOT}")
endif()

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

# A traffic train's lines of a saved game; one saved up to 0.78.0.
add_executable(undorts_saved_traffic_test saved_traffic_test.cpp ../viewer/src/saved_traffic.cpp)
undorts_configure_target(undorts_saved_traffic_test)
target_link_libraries(undorts_saved_traffic_test PRIVATE undorts_simulation)
add_test(NAME undorts.saved_traffic COMMAND undorts_saved_traffic_test)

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
target_compile_definitions(undorts_electronic_map_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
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

# The tape read back (tape/): its brake journal, profile, analysis and rules, table and CSV.
add_executable(undorts_tape_analysis_test tape_analysis_test.cpp)
undorts_configure_target(undorts_tape_analysis_test)
target_link_libraries(undorts_tape_analysis_test PRIVATE undorts_tape undorts_text)
add_test(NAME undorts.tape_analysis COMMAND undorts_tape_analysis_test)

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

# The train physics settings the start menu and the game share: derailment's default, presets, what is remembered.
add_executable(undorts_brake_settings_test brake_settings_test.cpp ../viewer/src/brake_settings_ui.cpp ../viewer/src/viewer_state.cpp)
undorts_configure_target(undorts_brake_settings_test)
target_link_libraries(undorts_brake_settings_test PRIVATE undorts_text undorts_core)
add_test(NAME undorts.brake_settings COMMAND undorts_brake_settings_test)

add_executable(undorts_graphics_quality_test graphics_quality_test.cpp ../viewer/src/graphics_quality.cpp ../viewer/src/graphics_settings.cpp ../viewer/src/viewer_state.cpp)
undorts_configure_target(undorts_graphics_quality_test)
undorts_copy_wgpu_runtime(undorts_graphics_quality_test)
target_link_libraries(undorts_graphics_quality_test PRIVATE undorts_renderer undorts_text ZLIB::ZLIB)
add_test(NAME undorts.graphics_quality COMMAND undorts_graphics_quality_test)

# The video memory and the graphics API (renderer/video_memory.hpp): the automatic
# API on Intel's integrated graphics, the driver shown, the textures' step down,
# the floods of lines counted (testers 2026-12-21).
add_executable(undorts_graphics_memory_test graphics_memory_test.cpp)
undorts_configure_target(undorts_graphics_memory_test)
undorts_copy_wgpu_runtime(undorts_graphics_memory_test)
target_link_libraries(undorts_graphics_memory_test PRIVATE undorts_renderer undorts_text)
add_test(NAME undorts.graphics_memory COMMAND undorts_graphics_memory_test)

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
target_link_libraries(undorts_ui_text_test PRIVATE undorts_text undorts_pneumatics)
# It reads the server's sources for the keys it writes.
target_compile_definitions(undorts_ui_text_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.ui_text COMMAND undorts_ui_text_test)

# The dispatchers' station diagram (diagram/): the layout, routes, a click.
if(TARGET undorts_diagram_ui)
    add_executable(undorts_diagram_test diagram_test.cpp)
    undorts_configure_target(undorts_diagram_test)
    target_link_libraries(undorts_diagram_test PRIVATE undorts_diagram_ui undorts_text)
    target_compile_definitions(undorts_diagram_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME undorts.diagram COMMAND undorts_diagram_test)
endif()

# The diagram's builder: synthetic stations, edits, parks; with content,
# Краснодар-1 and every station of Kuban and Uspensk (stage 1a).
if(TARGET undorts_diagram AND TARGET undorts_signalling_derive)
    add_executable(undorts_diagram_builder_test diagram_builder_test.cpp)
    undorts_configure_target(undorts_diagram_builder_test)
    target_link_libraries(undorts_diagram_builder_test PRIVATE undorts_diagram undorts_signalling_derive undorts_simulation undorts_formats
                                                               undorts_core undorts_text)
    add_test(NAME undorts.diagram_builder COMMAND undorts_diagram_builder_test)
    # CI's runner crashed in this test and nowhere else (2026-12-21).
    undorts_test_with_pdb(undorts_diagram_builder_test undorts_diagram)
    if(UNDORTS_TEST_ROOT)
        add_test(NAME undorts.content.diagram_builder COMMAND undorts_diagram_builder_test "${UNDORTS_TEST_ROOT}")
    endif()
endif()

# The timetables' library (timetables/, docs/timetables.md): the file, the
# train model and its running times, the conflicts, the forecast, a made
# timetable; with a game folder, the timetable read from Kuban's scenarios.
add_executable(undorts_timetables_test timetables_test.cpp)
undorts_configure_target(undorts_timetables_test)
target_link_libraries(undorts_timetables_test PRIVATE undorts_timetables undorts_timetables_rts undorts_core undorts_text)
add_test(NAME undorts.timetables COMMAND undorts_timetables_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.timetables COMMAND undorts_timetables_test "${UNDORTS_TEST_ROOT}")
endif()

# The interlocking on the simulator's line (signalling/): routes, refusals,
# time delays, responsible commands, the canonical form and its hash, the
# session's mirror, snapshots; and the recordings of simulator sessions kept
# as regression tests (tests/data/signalling, docs/signalling-recordings.md).
if(TARGET undorts_signalling_sim)
    add_executable(undorts_signalling_test signalling_test.cpp)
    undorts_configure_target(undorts_signalling_test)
    target_link_libraries(undorts_signalling_test PRIVATE undorts_signalling_sim undorts_text)
    target_compile_definitions(undorts_signalling_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME undorts.signalling COMMAND undorts_signalling_test)
    add_executable(undorts_signalling_replay signalling_replay_test.cpp)
    undorts_configure_target(undorts_signalling_replay)
    target_link_libraries(undorts_signalling_replay PRIVATE undorts_signalling_sim undorts_text)
    target_compile_definitions(undorts_signalling_replay PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME undorts.signalling_replay COMMAND undorts_signalling_replay)
    # A server's line and its consoles over a wire, in one process: the
    # seats, the mirrors against the server's state, the wire's faults.
    add_executable(undorts_signalling_net_test signalling_net_test.cpp)
    undorts_configure_target(undorts_signalling_net_test)
    target_link_libraries(undorts_signalling_net_test PRIVATE undorts_signalling_sim undorts_text)
    target_compile_definitions(undorts_signalling_net_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME undorts.signalling_net COMMAND undorts_signalling_net_test)
    add_executable(undorts_signalling_graph_test signalling_graph_test.cpp)
    undorts_configure_target(undorts_signalling_graph_test)
    target_link_libraries(undorts_signalling_graph_test PRIVATE undorts_signalling_sim undorts_text)
    target_compile_definitions(undorts_signalling_graph_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME undorts.signalling_graph COMMAND undorts_signalling_graph_test)
endif()

# A console's bells (dispatch/sounds.hpp): when the approach bell and the
# selector's calls ring, what they sound like, the setting's text.
if(TARGET undorts_dispatch)
    # ... and the АРМ's player of them (arm/src/sound.cpp), mixed without a device.
    add_executable(undorts_signalling_sound_test signalling_sound_test.cpp "${PROJECT_SOURCE_DIR}/arm/src/sound.cpp"
        "${PROJECT_SOURCE_DIR}/viewer/src/console_bell.cpp")
    undorts_configure_target(undorts_signalling_sound_test)
    target_include_directories(undorts_signalling_sound_test PRIVATE "${PROJECT_SOURCE_DIR}/arm/src" "${PROJECT_SOURCE_DIR}/viewer/src")
    target_link_libraries(undorts_signalling_sound_test PRIVATE undorts_dispatch undorts_signalling_sim undorts_audio undorts_text)
    target_compile_definitions(undorts_signalling_sound_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME undorts.signalling_sound COMMAND undorts_signalling_sound_test)
    # The ГИД's rows and the mini-diagram beside it on them (dispatch/graph.hpp): rows apart,
    # «по окну» scrolling, plates on the rows at every height, block sections and badges clear.
    add_executable(undorts_dispatch_graph_layout_test dispatch_graph_layout_test.cpp)
    undorts_configure_target(undorts_dispatch_graph_layout_test)
    target_link_libraries(undorts_dispatch_graph_layout_test PRIVATE undorts_dispatch undorts_etsng undorts_text)
    target_compile_definitions(undorts_dispatch_graph_layout_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME undorts.dispatch_graph_layout COMMAND undorts_dispatch_graph_layout_test)
    # With a game folder: the variant buttons of its routes' stations, their names clear of the others.
    if(TARGET undorts_signalling_route)
        target_link_libraries(undorts_dispatch_graph_layout_test PRIVATE undorts_signalling_route undorts_simulation undorts_formats undorts_core)
        target_compile_definitions(undorts_dispatch_graph_layout_test PRIVATE UNDORTS_WITH_ROUTES=1)
        if(UNDORTS_TEST_ROOT)
            add_test(NAME undorts.content.variant_buttons COMMAND undorts_dispatch_graph_layout_test "${UNDORTS_TEST_ROOT}")
        endif()
    endif()
endif()

# The interlocking's infrastructure of a real route (stage 1): a station and a
# stretch written as the derivation gives them, built, its routes found, a
# route set and used; with a game folder, Kuban whole. `--report <game>`
# prints a route's numbers.
if(TARGET undorts_signalling_route)
    add_executable(undorts_signalling_route_test signalling_route_test.cpp)
    undorts_configure_target(undorts_signalling_route_test)
    target_link_libraries(undorts_signalling_route_test PRIVATE undorts_signalling_route undorts_signalling_sim undorts_timetables undorts_simulation undorts_assets undorts_formats undorts_core undorts_text)
    # The content checks lay the routes out with UndoRTS's corrections of them (packs/signalling).
    target_compile_definitions(undorts_signalling_route_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME undorts.signalling_route COMMAND undorts_signalling_route_test)
    if(UNDORTS_TEST_ROOT)
        add_test(NAME undorts.content.signalling_route COMMAND undorts_signalling_route_test "${UNDORTS_TEST_ROOT}")
    endif()
endif()
# The cars and locomotives of the trains for a dispatcher's card (server/src/train_sheets.cpp).
if(TARGET undorts_signalling_route AND TARGET undorts_server)
    add_executable(undorts_train_sheets_test train_sheets_test.cpp)
    undorts_configure_target(undorts_train_sheets_test)
    target_link_libraries(undorts_train_sheets_test PRIVATE undorts_server undorts_signalling undorts_formats undorts_core undorts_text)
    add_test(NAME undorts.train_sheets COMMAND undorts_train_sheets_test)
endif()
# The interlocking on the server's own route (--signalling-route,
# server/src/signalling_route_host.cpp) on Kuban: a reception asked at the
# server's console, a TRAFFIC train running in by it, the switches thrown in
# the game.
if(TARGET undorts_signalling_route AND TARGET undorts_server)
    add_executable(undorts_signalling_server_test signalling_server_test.cpp)
    undorts_configure_target(undorts_signalling_server_test)
    target_link_libraries(undorts_signalling_server_test PRIVATE undorts_server undorts_signalling_route undorts_signalling_sim undorts_simulation undorts_formats undorts_core undorts_text)
    if(UNDORTS_TEST_ROOT)
        add_test(NAME undorts.content.signalling_server COMMAND undorts_signalling_server_test "${UNDORTS_TEST_ROOT}")
    endif()
endif()
# The route's own signals compared with the interlocking's (server/src/signalling_compare.cpp).
if(TARGET undorts_signalling_route AND TARGET undorts_server)
    add_executable(undorts_signalling_compare_test signalling_compare_test.cpp)
    undorts_configure_target(undorts_signalling_compare_test)
    target_link_libraries(undorts_signalling_compare_test PRIVATE undorts_server undorts_signalling_route undorts_signalling_sim undorts_simulation undorts_formats undorts_core undorts_text)
    add_test(NAME undorts.signalling_compare COMMAND undorts_signalling_compare_test)
    if(UNDORTS_TEST_ROOT)
        add_test(NAME undorts.content.signalling_compare COMMAND undorts_signalling_compare_test "${UNDORTS_TEST_ROOT}")
    endif()
endif()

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
    # A ВЛ80С of three sections driven from the rear cab: the sections ahead of the master pull too.
    add_test(NAME undorts.content.dll_vl80s_rear_cab COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_VL80s-261 vl80s-261a vl80s-261b vl80s-309a --start on
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/vl80s_rear_cab.script" --seconds 68)
    # A turned cab's doors: the ED4M's rear head car (Flip in the consist)
    # and an ЭР9П placed the other way open the driver's left.
    add_test(NAME undorts.content.dll_ed4m_rear_doors COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll consist "ED4M-0050 4vag"
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ed4m_rear_doors.script" --seconds 11)
    # The ED4M's ЭПТ on UndoRTS's cab brakes: its «НМ» and «ТМ» cocks shut
    # (the valve off the pipe) the handle still applies and holds it; VI
    # applies it too (testers 2026-12-17).
    add_test(NAME undorts.content.dll_ed4m_ept_cocks COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll consist "ED4M-0383 4 vag" --brakes undorts
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ed4m_ept_cocks.script")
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
    if(EXISTS "${UNDORTS_TEST_ROOT}/USAVPP_ROUTES")
        add_test(NAME undorts.content.dll_ep20_autopilot_menu COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
            --dll mdd_EP20-077 mdd_EP20-077 --start on
            --script "${CMAKE_CURRENT_SOURCE_DIR}/data/ep20_autopilot_menu.script" --seconds 43)
    endif()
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
    set_tests_properties(undorts.content.savpe_novokuznetsk PROPERTIES PASS_REGULAR_EXPRESSION "14 stops, 14 voiced \\(line 33\\)"
        FAIL_REGULAR_EXPRESSION " [1-9][0-9]* files missing")
    # The device along that path: every announcement's files there.
    add_test(NAME undorts.content.savpe_novokuznetsk_heard COMMAND undorts_path_check "${UNDORTS_TEST_ROOT}" Novokuznetsk x "#30" --savpe)
    set_tests_properties(undorts.content.savpe_novokuznetsk_heard PROPERTIES PASS_REGULAR_EXPRESSION "heard: [1-9][0-9]* announcements, [0-9]+ silent, 0 files missing")
    # The Moscow line (testers 2026-12-17): voiced from the files installed
    # (this installation has none of its name files, only the trains'
    # numbered phrases), none missing; Нара with a leaving and an arriving
    # phrase; and a route of another line not voiced by chance (Зерново by
    # Kuzbass's).
    add_test(NAME undorts.content.savpe_moscow_installed COMMAND undorts_path_check "${UNDORTS_TEST_ROOT}" Kievskij_hod_RTS x "#12" --savpe)
    set_tests_properties(undorts.content.savpe_moscow_installed PROPERTIES PASS_REGULAR_EXPRESSION "39 stops, 3[0-9] voiced \\(line 20\\)"
        FAIL_REGULAR_EXPRESSION " [1-9][0-9]* files missing")
    add_test(NAME undorts.content.savpe_moscow_heard COMMAND undorts_path_check "${UNDORTS_TEST_ROOT}" Kievskij_hod_RTS x "#12" --savpe)
    set_tests_properties(undorts.content.savpe_moscow_heard PROPERTIES
        PASS_REGULAR_EXPRESSION "heard: [1-9][0-9]* announcements, [0-9]+ silent, 0 files missing")
    add_test(NAME undorts.content.savpe_moscow_nara COMMAND undorts_path_check "${UNDORTS_TEST_ROOT}" Kievskij_hod_RTS x "#12" --savpe)
    set_tests_properties(undorts.content.savpe_moscow_nara PROPERTIES
        PASS_REGULAR_EXPRESSION "Нара +station +at +[0-9]+ m, platform +[0-9]+ m, km +[0-9.]+  name \\[[a-z0-9_.]*\\] approach \\[[a-z0-9][a-z0-9_./+ ]*\\] arrival \\[[a-z0-9]")
    add_test(NAME undorts.content.savpe_no_chance_line COMMAND undorts_path_check "${UNDORTS_TEST_ROOT}" Kievskij_hod_RTS x "#7" --savpe)
    set_tests_properties(undorts.content.savpe_no_chance_line PROPERTIES PASS_REGULAR_EXPRESSION "12 stops, 0 voiced \\(line -1\\)")
    # Pavlovsk's airport path stops twice at Ильичёвск-II, at its parks
    # Взлётная and Аэропорт: told by the platforms' names (testers 2026-12-21).
    add_test(NAME undorts.content.savpe_station_twice COMMAND undorts_path_check "${UNDORTS_TEST_ROOT}" Pavlovsk_RTS x "#14" --savpe)
    set_tests_properties(undorts.content.savpe_station_twice PROPERTIES
        PASS_REGULAR_EXPRESSION "Ильичёвск-II \\(парк Взлётная\\)[^\n]*\n[^\n]*Ильичёвск-II \\(парк Аэропорт\\)")
    # Its line's odd trains run with the kilometres falling, by the line's
    # own timetables (MDD's наряд: 6001 Павловск-1 - Ильичёвск-2; testers
    # 2026-12-21).
    add_test(NAME undorts.content.savpe_odd_way COMMAND undorts_path_check "${UNDORTS_TEST_ROOT}" Pavlovsk_RTS x "#14" --savpe)
    set_tests_properties(undorts.content.savpe_odd_way PROPERTIES PASS_REGULAR_EXPRESSION "line 2: [0-9]+ trains, [0-9]+ points, odd trains km falling")
    add_test(NAME undorts.content.ep2d_saut_permitted COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP2D-0002 mdd_EP2D_LP_01 --start on --seconds 14
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ep2d_saut_permitted.script" --klub undorts)
    # UndoRTS's КЛУБ on the ЭП2Д, the testers' rules of 2026-12-21: Б after Ж
    # (without the ЭК) and the keypad's ОТПР as К280; КЖ without the ЭК at a
    # stand, 0 until a track number is entered.
    add_test(NAME undorts.content.klub_ep2d_white_after_yellow COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP2D-0002 mdd_EP2D_LP_01 --start on --seconds 110
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ep2d_klub_white_after_yellow.script" --klub undorts)
    add_test(NAME undorts.content.klub_ep2d_kzh_standing COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_EP2D-0002 mdd_EP2D_LP_01 --start on --seconds 17
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/ep2d_klub_kzh_standing.script" --klub undorts)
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
    # The same cab before another train's cars: no code past them (2026-12-25).
    add_test(NAME undorts.content.recorder_cars_ahead_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_2TE116-773 mdd_2te116-773a mdd_2te116-773b --start on --seconds 47
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/recorder_cars_ahead.script" --klub undorts --brakes undorts --brakes-dll none)
    # And before a shunting signal: no codes from it either.
    add_test(NAME undorts.content.recorder_shunting_own COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll mdd_2TE116-773 mdd_2te116-773a mdd_2te116-773b --start on --seconds 29
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/recorder_shunting.script" --klub undorts --brakes undorts --brakes-dll none)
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
    # The ЧС7 started on runs on: the УКБМ powered at the start in the driver's
    # section alone (the second's vented the pipe after 12 s, 2026-12-19).
    add_test(NAME undorts.content.chs7_started_on_runs COMMAND undorts_train_check "${UNDORTS_TEST_ROOT}"
        --dll consist "CHS7-187" --start on --seconds 46
        --script "${CMAKE_CURRENT_SOURCE_DIR}/data/golden/chs7_started_on_runs.script" --klub undorts --brakes undorts --numbers books --brakes-dll none)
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
        ../viewer/src/cab_view.cpp ../viewer/src/cab_screens.cpp ../viewer/src/screen_glyphs.cpp ../viewer/src/screen_glow.cpp ../viewer/src/engineer.cpp ../viewer/src/walk_rules.cpp ../viewer/src/key_layout.cpp ../viewer/src/camera.cpp)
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

# The САВПЭ's loudspeaker: clean leaves the file, a car's and a worn-out one
# keep the voice's band, its level and length, hold the peaks.
add_executable(undorts_speaker_filter_test speaker_filter_test.cpp)
undorts_configure_target(undorts_speaker_filter_test)
target_link_libraries(undorts_speaker_filter_test PRIVATE undorts_audio)
add_test(NAME undorts.speaker_filter COMMAND undorts_speaker_filter_test)

# The voice at a poor link: the listener's reserve on drawn arrivals; the
# server and its listeners through a spoiled UDP, no network.
add_executable(undorts_voice_playout_test voice_playout_test.cpp)
undorts_configure_target(undorts_voice_playout_test)
target_link_libraries(undorts_voice_playout_test PRIVATE undorts_audio)
add_test(NAME undorts.voice_playout COMMAND undorts_voice_playout_test)

add_executable(undorts_voice_link_test voice_link_test.cpp)
undorts_configure_target(undorts_voice_link_test)
target_link_libraries(undorts_voice_link_test PRIVATE undorts_server undorts_net undorts_audio)
add_test(NAME undorts.voice_link COMMAND undorts_voice_link_test)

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

# The server's car data on a player's own trains (viewer/src/game_mods_world.cpp).
add_executable(undorts_game_car_data_test game_car_data_test.cpp)
undorts_configure_target(undorts_game_car_data_test)
undorts_copy_wgpu_runtime(undorts_game_car_data_test)
target_link_libraries(undorts_game_car_data_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.game_car_data COMMAND undorts_game_car_data_test)

# A train's cars made ready before the train is built (mods/train_spawn.hpp):
# the server's way and single player's give the same train for the same mod
# and the same draft.
add_executable(undorts_train_spawn_test train_spawn_test.cpp)
undorts_configure_target(undorts_train_spawn_test)
undorts_copy_wgpu_runtime(undorts_train_spawn_test)
target_link_libraries(undorts_train_spawn_test PRIVATE undorts_viewer_core undorts_server undorts_mods undorts_mods_engine)
add_test(NAME undorts.train_spawn COMMAND undorts_train_spawn_test)

# The budgets of UndoRTS's own Luau scripts (distributors, displays, track
# formulas): operations, not real time; what they compute is the same with
# the usual budgets and with none. `--dump <file>` writes it as exact numbers.
add_executable(undorts_script_budget_test script_budget_test.cpp ../viewer/src/display_canvas.cpp ../viewer/src/display_script.cpp)
undorts_configure_target(undorts_script_budget_test)
target_link_libraries(undorts_script_budget_test PRIVATE undorts_simulation undorts_track undorts_formats undorts_script undorts_text)
target_compile_definitions(undorts_script_budget_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.script_budget COMMAND undorts_script_budget_test)

# Native modules of mods (docs/mods-api.md, "Native modules"): the SDK's
# example module, pure C, built here as a mod author would build it, and
# loaded through the mods host with every rule that keeps a program out.
add_subdirectory("${PROJECT_SOURCE_DIR}/sdk/native/examples/hello" "${CMAKE_BINARY_DIR}/sdk-native-hello")
add_executable(undorts_native_module_test native_module_test.cpp)
undorts_configure_target(undorts_native_module_test)
target_link_libraries(undorts_native_module_test PRIVATE undorts_mods undorts_core undorts_text)
target_compile_definitions(undorts_native_module_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_dependencies(undorts_native_module_test undorts_native_hello)
add_test(NAME undorts.native_module COMMAND undorts_native_module_test "$<TARGET_FILE:undorts_native_hello>")

# The handover's state into the train that took the cars in (net_session.cpp).
add_executable(undorts_handover_merge_test handover_merge_test.cpp)
undorts_configure_target(undorts_handover_merge_test)
undorts_copy_wgpu_runtime(undorts_handover_merge_test)
target_link_libraries(undorts_handover_merge_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.handover_merge COMMAND undorts_handover_merge_test)

# The way back after a broken connection (2026-12-20): the viewer's
# NetRejoin against the server over a stalled link, the train his again.
add_executable(undorts_net_rejoin_test net_rejoin_test.cpp)
undorts_configure_target(undorts_net_rejoin_test)
undorts_copy_wgpu_runtime(undorts_net_rejoin_test)
target_link_libraries(undorts_net_rejoin_test PRIVATE undorts_viewer_core undorts_server)
add_test(NAME undorts.net_rejoin COMMAND undorts_net_rejoin_test)

# Where the cars go to be worked, in the game (viewer/src/car_works.cpp).
add_executable(undorts_car_works_test car_works_test.cpp)
undorts_configure_target(undorts_car_works_test)
undorts_copy_wgpu_runtime(undorts_car_works_test)
target_link_libraries(undorts_car_works_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.car_works COMMAND undorts_car_works_test)

# The trains' heads on the consoles' maps: the arrow by the way a train
# goes, at a stand by its driver's car (viewer/src/track_control.cpp).
add_executable(undorts_train_heads_test train_heads_test.cpp)
undorts_configure_target(undorts_train_heads_test)
undorts_copy_wgpu_runtime(undorts_train_heads_test)
target_link_libraries(undorts_train_heads_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.train_heads COMMAND undorts_train_heads_test)

# The benchmark: frames summarised, a run's course, the result's file and
# its message for Discord (viewer/src/benchmark.cpp).
add_executable(undorts_benchmark_test benchmark_test.cpp)
undorts_configure_target(undorts_benchmark_test)
undorts_copy_wgpu_runtime(undorts_benchmark_test)
target_link_libraries(undorts_benchmark_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.benchmark COMMAND undorts_benchmark_test)

# The exhausts' smoke against its plain form (viewer/src/smoke_puffs.hpp).
add_executable(undorts_smoke_puffs_test smoke_puffs_test.cpp)
undorts_configure_target(undorts_smoke_puffs_test)
undorts_copy_wgpu_runtime(undorts_smoke_puffs_test)
target_link_libraries(undorts_smoke_puffs_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.smoke_puffs COMMAND undorts_smoke_puffs_test)

# The main pass's draws kept between frames (renderer/src/draw_groups.hpp).
add_executable(undorts_draw_groups_test draw_groups_test.cpp)
undorts_configure_target(undorts_draw_groups_test)
target_include_directories(undorts_draw_groups_test PRIVATE "${PROJECT_SOURCE_DIR}/renderer/src")
add_test(NAME undorts.draw_groups COMMAND undorts_draw_groups_test)

# Windows' power throttling off for a program, read back from Windows
# (platform/src/power_throttling.cpp).
add_executable(undorts_power_throttling_test power_throttling_test.cpp)
undorts_configure_target(undorts_power_throttling_test)
target_link_libraries(undorts_power_throttling_test PRIVATE undorts_platform)
add_test(NAME undorts.power_throttling COMMAND undorts_power_throttling_test)

# The frames going on while Windows holds a window (platform/src/event_pump.cpp).
add_executable(undorts_event_pump_test event_pump_test.cpp)
undorts_configure_target(undorts_event_pump_test)
target_link_libraries(undorts_event_pump_test PRIVATE undorts_platform)
add_test(NAME undorts.event_pump COMMAND undorts_event_pump_test)

# The system's file and folder dialogs beside COM as the sound leaves it (viewer/src/file_dialog.cpp).
add_executable(undorts_file_dialog_test file_dialog_test.cpp "${PROJECT_SOURCE_DIR}/viewer/src/file_dialog.cpp")
undorts_configure_target(undorts_file_dialog_test)
target_include_directories(undorts_file_dialog_test PRIVATE "${PROJECT_SOURCE_DIR}/viewer/src")
if(WIN32)
    target_link_libraries(undorts_file_dialog_test PRIVATE comdlg32 ole32 shell32)
endif()
add_test(NAME undorts.file_dialog COMMAND undorts_file_dialog_test)
set_tests_properties(undorts.file_dialog PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 200)

# The gamepad as the keyboard and the mouse (viewer/src/gamepad.cpp).
add_executable(undorts_gamepad_test gamepad_test.cpp)
undorts_configure_target(undorts_gamepad_test)
undorts_copy_wgpu_runtime(undorts_gamepad_test)
target_link_libraries(undorts_gamepad_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.gamepad COMMAND undorts_gamepad_test)

# The player's own control desk: its axes and buttons as the cab's controls
# (viewer/src/desk_controls.cpp), with a desk and a cab made up here.
add_executable(undorts_desk_controls_test desk_controls_test.cpp)
undorts_configure_target(undorts_desk_controls_test)
undorts_copy_wgpu_runtime(undorts_desk_controls_test)
target_link_libraries(undorts_desk_controls_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.desk_controls COMMAND undorts_desk_controls_test)

# The cab keys of a shape with a desk at each end (viewer/src/legacy_cab.cpp):
# the desk the engineer is at only.
add_executable(undorts_cab_keys_test cab_keys_test.cpp)
undorts_configure_target(undorts_cab_keys_test)
undorts_copy_wgpu_runtime(undorts_cab_keys_test)
target_link_libraries(undorts_cab_keys_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.cab_keys COMMAND undorts_cab_keys_test)

# The cab for other programs (viewer/src/cab_api.cpp): the protocol on a made-up
# cab, and its port on 127.0.0.1 with a page of a browser turned away.
add_executable(undorts_cab_api_test cab_api_test.cpp)
undorts_configure_target(undorts_cab_api_test)
undorts_copy_wgpu_runtime(undorts_cab_api_test)
target_link_libraries(undorts_cab_api_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.cab_api COMMAND undorts_cab_api_test)

add_executable(undorts_savpe_test savpe_test.cpp)
undorts_configure_target(undorts_savpe_test)
target_link_libraries(undorts_savpe_test PRIVATE undorts_simulation undorts_trainplugin undorts_formats)
add_test(NAME undorts.savpe COMMAND undorts_savpe_test)

add_executable(undorts_savpe_route_test savpe_route_test.cpp)
undorts_configure_target(undorts_savpe_route_test)
undorts_copy_wgpu_runtime(undorts_savpe_route_test)
target_link_libraries(undorts_savpe_route_test PRIVATE undorts_viewer_core)
add_test(NAME undorts.savpe_route COMMAND undorts_savpe_route_test)

# The timetable maker's window in an ImGui of the test's own: the doors' order
# and the voice chosen, kept for the next trains, saved with each.
if(TARGET undorts_ui)
    add_executable(undorts_savpe_maker_test savpe_maker_test.cpp)
    undorts_configure_target(undorts_savpe_maker_test)
    undorts_copy_wgpu_runtime(undorts_savpe_maker_test)
    target_link_libraries(undorts_savpe_maker_test PRIVATE undorts_viewer_core undorts_ui undorts_formats undorts_text)
    add_test(NAME undorts.savpe_maker COMMAND undorts_savpe_maker_test)
endif()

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
# The rays' tables filled by the loading threads while they are first read from: nothing lost.
add_executable(undorts_ray_tables_test ray_tables_test.cpp)
undorts_configure_target(undorts_ray_tables_test)
undorts_copy_wgpu_runtime(undorts_ray_tables_test)
target_link_libraries(undorts_ray_tables_test PRIVATE undorts_renderer)
add_test(NAME undorts.ray_tables COMMAND undorts_ray_tables_test)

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
target_link_libraries(undorts_zds_rts_route_test PRIVATE undorts_simulation undorts_formats undorts_core undorts_track glm::glm ZLIB::ZLIB)
add_test(NAME undorts.zds_rts_route COMMAND undorts_zds_rts_route_test)

# The consist editor's document (docs/consist-editor.md, stage 1): a .con kept
# whole, edited car by car; with the test installation, every .con of it
# read there and written to a scratch folder in the build tree.
add_executable(undorts_consist_document_test consist_document_test.cpp)
undorts_configure_target(undorts_consist_document_test)
target_link_libraries(undorts_consist_document_test PRIVATE undorts_formats undorts_core)
add_test(NAME undorts.consist_document COMMAND undorts_consist_document_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.consist_document COMMAND undorts_consist_document_test "${UNDORTS_TEST_ROOT}" "${CMAKE_BINARY_DIR}/consist_document_scratch")
endif()

# The map editor's shell: a point in the game panel, the target's steady
# size, the MCP server (both protocol eras, token, Origin, HTTP).
if(TARGET undorts_editor)
    add_executable(undorts_editor_test editor_test.cpp)
    undorts_configure_target(undorts_editor_test)
    target_link_libraries(undorts_editor_test PRIVATE undorts_editor undorts_mcp undorts_core)
    add_test(NAME undorts.editor COMMAND undorts_editor_test)
    # Its look (ui/look.hpp): on round the editor's frame, ImGui's own style
    # and font after it as before (the game's windows keep theirs).
    add_executable(undorts_editor_look_test editor_look_test.cpp)
    undorts_configure_target(undorts_editor_look_test)
    target_link_libraries(undorts_editor_look_test PRIVATE undorts_editor undorts_ui undorts_core)
    add_test(NAME undorts.editor_look COMMAND undorts_editor_look_test)
    # What is not saved asked about before a project is left (editor/src/host.cpp, let_go).
    add_executable(undorts_editor_unsaved_test editor_unsaved_test.cpp)
    undorts_configure_target(undorts_editor_unsaved_test)
    target_link_libraries(undorts_editor_unsaved_test PRIVATE undorts_editor undorts_mcp undorts_project undorts_assets undorts_ui undorts_core)
    add_test(NAME undorts.editor_unsaved COMMAND undorts_editor_unsaved_test)
    # Its copy: made, put back after the editor was killed (editor/src/autosave.hpp).
    add_executable(undorts_editor_autosave_test editor_autosave_test.cpp)
    undorts_configure_target(undorts_editor_autosave_test)
    target_link_libraries(undorts_editor_autosave_test PRIVATE undorts_editor undorts_mcp undorts_project undorts_assets undorts_ui undorts_core)
    add_test(NAME undorts.editor_autosave COMMAND undorts_editor_autosave_test)
    # Its gizmo by the mouse (editor/src/objects.cpp, draw_gizmo): arrows, rings and handles dragged over the picture.
    add_executable(undorts_editor_gizmo_test editor_gizmo_test.cpp)
    undorts_configure_target(undorts_editor_gizmo_test)
    target_link_libraries(undorts_editor_gizmo_test PRIVATE undorts_editor undorts_mcp undorts_project undorts_assets undorts_ui undorts_core)
    add_test(NAME undorts.editor_gizmo COMMAND undorts_editor_gizmo_test)
    # The consist editor's model (docs/consist-editor.md, stages 1, 2): edits as
    # steps of the undo, the totals, the checks, saving.
    add_executable(undorts_consist_editor_test consist_editor_test.cpp)
    undorts_configure_target(undorts_consist_editor_test)
    target_link_libraries(undorts_consist_editor_test PRIVATE undorts_editor undorts_formats undorts_text undorts_core)
    add_test(NAME undorts.consist_editor COMMAND undorts_consist_editor_test)
    # Its window (stage 2) in an ImGui of the test's own: clicks, keys, drops.
    add_executable(undorts_consist_window_test consist_window_test.cpp)
    undorts_configure_target(undorts_consist_window_test)
    target_link_libraries(undorts_consist_window_test PRIVATE undorts_editor undorts_ui undorts_formats undorts_text undorts_core)
    target_include_directories(undorts_consist_window_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.consist_window COMMAND undorts_consist_window_test)
    # Its train as the pictures place it (docs/consist-editor.md, "The 3D
    # view"): places, turns, lengths, the side picture's window; no window.
    add_executable(undorts_consist_scene_test consist_scene_test.cpp)
    undorts_configure_target(undorts_consist_scene_test)
    target_link_libraries(undorts_consist_scene_test PRIVATE undorts_editor undorts_formats undorts_text undorts_core)
    add_test(NAME undorts.consist_scene COMMAND undorts_consist_scene_test)
    # The consist editor's catalogue of cars (docs/consist-editor.md): the
    # sections from the cars' files, the search, the cache file, with no window.
    add_executable(undorts_consist_catalog_test consist_catalog_test.cpp)
    undorts_configure_target(undorts_consist_catalog_test)
    target_link_libraries(undorts_consist_catalog_test PRIVATE undorts_editor undorts_formats undorts_text undorts_core)
    add_test(NAME undorts.consist_catalog COMMAND undorts_consist_catalog_test)
    # Its train's picture and catalogue in its window, in an ImGui of the
    # test's own with no graphics: clicks, drags, the wheel, a card taken.
    add_executable(undorts_consist_views_test consist_views_test.cpp)
    undorts_configure_target(undorts_consist_views_test)
    target_link_libraries(undorts_consist_views_test PRIVATE undorts_editor undorts_ui undorts_formats undorts_text undorts_core)
    target_include_directories(undorts_consist_views_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.consist_views COMMAND undorts_consist_views_test)
    # The data of a car (docs/consist-editor.md, stage 3): fields set, taken back
    # and kept in a project; with the test installation, on every car of it (in
    # four parts side by side), the project in the build tree.
    add_executable(undorts_car_data_editor_test car_data_editor_test.cpp)
    undorts_configure_target(undorts_car_data_editor_test)
    target_link_libraries(undorts_car_data_editor_test PRIVATE undorts_editor undorts_simulation undorts_formats undorts_text undorts_core)
    add_test(NAME undorts.car_data_editor COMMAND undorts_car_data_editor_test)
    if(UNDORTS_TEST_ROOT)
        foreach(part RANGE 3)
            add_test(NAME undorts.content.car_data_editor_${part}
                COMMAND undorts_car_data_editor_test "${UNDORTS_TEST_ROOT}" "${CMAKE_BINARY_DIR}/car_data_scratch" ${part} 4)
        endforeach()
    endif()
    # What does not hold together in a car's data, and the curves it gives
    # (docs/car-editor.md); with the test installation, over every car of it.
    add_executable(undorts_car_checks_test car_checks_test.cpp)
    undorts_configure_target(undorts_car_checks_test)
    target_link_libraries(undorts_car_checks_test PRIVATE undorts_editor undorts_simulation undorts_formats undorts_text undorts_core)
    add_test(NAME undorts.car_checks COMMAND undorts_car_checks_test)
    if(UNDORTS_TEST_ROOT)
        add_test(NAME undorts.content.car_checks COMMAND undorts_car_checks_test "${UNDORTS_TEST_ROOT}")
    endif()
    # A car as a tree of its parts, outside and cab; with the test
    # installation, every twelfth engine's ("all" after its folder: every one's).
    add_executable(undorts_car_tree_test car_tree_test.cpp)
    undorts_configure_target(undorts_car_tree_test)
    target_link_libraries(undorts_car_tree_test PRIVATE undorts_editor undorts_simulation undorts_assets undorts_formats undorts_text undorts_core)
    add_test(NAME undorts.car_tree COMMAND undorts_car_tree_test)
    if(UNDORTS_TEST_ROOT)
        add_test(NAME undorts.content.car_tree COMMAND undorts_car_tree_test "${UNDORTS_TEST_ROOT}")
        set_tests_properties(undorts.content.car_tree PROPERTIES TIMEOUT 300)
    endif()
    # The Inspector's body for cars in an ImGui of the test's own.
    add_executable(undorts_car_panel_test car_panel_test.cpp)
    undorts_configure_target(undorts_car_panel_test)
    target_link_libraries(undorts_car_panel_test PRIVATE undorts_editor undorts_ui undorts_formats undorts_text undorts_core)
    target_include_directories(undorts_car_panel_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.car_panel COMMAND undorts_car_panel_test)
    # The car editor's mode in one too: its tree, the picture's clicks and eye.
    add_executable(undorts_car_view_test car_view_test.cpp)
    undorts_configure_target(undorts_car_view_test)
    target_link_libraries(undorts_car_view_test PRIVATE undorts_editor undorts_ui undorts_mcp undorts_formats undorts_text undorts_core)
    target_include_directories(undorts_car_view_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.car_view COMMAND undorts_car_view_test)
    # Its live world (docs/editor.md 3.1): steps, undo, paste, lights.
    add_executable(undorts_editor_world_test editor_world_test.cpp)
    undorts_configure_target(undorts_editor_world_test)
    target_link_libraries(undorts_editor_world_test PRIVATE undorts_editor undorts_project undorts_assets undorts_scene undorts_core)
    target_include_directories(undorts_editor_world_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_world COMMAND undorts_editor_world_test)
    # Prefabs in it (docs/scene.md, "Prefabs"): copies, their changes, the prefab open, its windows.
    add_executable(undorts_editor_prefab_test editor_prefab_test.cpp)
    undorts_configure_target(undorts_editor_prefab_test)
    target_link_libraries(undorts_editor_prefab_test PRIVATE undorts_editor undorts_mcp undorts_project undorts_assets undorts_scene undorts_core)
    target_include_directories(undorts_editor_prefab_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_prefab COMMAND undorts_editor_prefab_test)
    # Prefabs in "Where it is used" and "Rename or move" (docs/editor.md, stage 6).
    add_executable(undorts_prefab_links_test prefab_links_test.cpp)
    undorts_configure_target(undorts_prefab_links_test)
    target_link_libraries(undorts_prefab_links_test PRIVATE undorts_editor undorts_project undorts_assets undorts_scene undorts_text undorts_core)
    target_include_directories(undorts_prefab_links_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.prefab_links COMMAND undorts_prefab_links_test)
    # Its shared materials (docs/editor.md 3.1): the files' changes, the window, the tools.
    add_executable(undorts_editor_materials_test editor_materials_test.cpp)
    undorts_configure_target(undorts_editor_materials_test)
    target_link_libraries(undorts_editor_materials_test PRIVATE undorts_editor undorts_project undorts_assets undorts_formats undorts_scene undorts_ui undorts_core)
    target_include_directories(undorts_editor_materials_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_materials COMMAND undorts_editor_materials_test)
    # Its terrain tools (docs/editor.md 3.3): brushes, undo, heightmaps.
    add_executable(undorts_editor_terrain_test editor_terrain_test.cpp)
    undorts_configure_target(undorts_editor_terrain_test)
    target_link_libraries(undorts_editor_terrain_test PRIVATE undorts_editor undorts_project undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_terrain_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_terrain COMMAND undorts_editor_terrain_test)
    # Its track laying (docs/editor.md stage 4, part 2): pieces, the magnet, drawing, joints.
    add_executable(undorts_editor_track_test editor_track_test.cpp)
    undorts_configure_target(undorts_editor_track_test)
    target_link_libraries(undorts_editor_track_test PRIVATE undorts_editor undorts_track undorts_project undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_track_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_track COMMAND undorts_editor_track_test)
    # Its moves of files (docs/editor.md, "Moving assets"): shown first, over
    # scenes not saved, one step of the undo.
    add_executable(undorts_editor_asset_move_test editor_asset_move_test.cpp)
    undorts_configure_target(undorts_editor_asset_move_test)
    target_link_libraries(undorts_editor_asset_move_test PRIVATE undorts_editor undorts_project undorts_assets undorts_scene undorts_text undorts_core)
    target_include_directories(undorts_editor_asset_move_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_asset_move COMMAND undorts_editor_asset_move_test)
    # The Assets window's tiles, ImGui without a window.
    add_executable(undorts_editor_asset_tiles_test editor_asset_tiles_test.cpp)
    undorts_configure_target(undorts_editor_asset_tiles_test)
    target_link_libraries(undorts_editor_asset_tiles_test PRIVATE undorts_editor)
    target_include_directories(undorts_editor_asset_tiles_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_asset_tiles COMMAND undorts_editor_asset_tiles_test)
    # Models brought in from elsewhere (docs/editor.md 2.3): what goes with them, their window.
    add_executable(undorts_editor_import_test editor_import_test.cpp)
    undorts_configure_target(undorts_editor_import_test)
    target_link_libraries(undorts_editor_import_test PRIVATE undorts_editor undorts_project undorts_assets undorts_formats undorts_mcp undorts_ui undorts_core)
    target_include_directories(undorts_editor_import_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_import COMMAND undorts_editor_import_test)
    # Its train paths (docs/editor.md stage 5): drawn, changed, checked, built, read back.
    add_executable(undorts_editor_train_path_test editor_train_path_test.cpp)
    undorts_configure_target(undorts_editor_train_path_test)
    target_link_libraries(undorts_editor_train_path_test PRIVATE undorts_editor undorts_track undorts_project undorts_simulation undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_train_path_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_train_path COMMAND undorts_editor_train_path_test)
    # The ground brought to the track (docs/editor.md 3.3) and a drawn track's profile along the ground.
    add_executable(undorts_editor_track_ground_test editor_track_ground_test.cpp)
    undorts_configure_target(undorts_editor_track_ground_test)
    target_link_libraries(undorts_editor_track_ground_test PRIVATE undorts_editor undorts_track undorts_project undorts_simulation undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_track_ground_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_track_ground COMMAND undorts_editor_track_ground_test)

    # Its signals (docs/editor.md, 2026-12-28): their letters, flags, types, the window, the build.
    add_executable(undorts_editor_signal_test editor_signal_test.cpp)
    undorts_configure_target(undorts_editor_signal_test)
    target_link_libraries(undorts_editor_signal_test PRIVATE undorts_editor undorts_ui undorts_track undorts_project undorts_simulation undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_signal_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_signal COMMAND undorts_editor_signal_test)

    # Its contact lines (docs/editor.md, "Contact line"): laid, changed, checked, built, their current.
    add_executable(undorts_editor_catenary_test editor_catenary_test.cpp)
    undorts_configure_target(undorts_editor_catenary_test)
    target_link_libraries(undorts_editor_catenary_test PRIVATE undorts_editor undorts_ui undorts_track undorts_project undorts_simulation undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_catenary_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_catenary COMMAND undorts_editor_catenary_test)
    # Its map overlays (docs/editor.md 3.4): images, map tiles, their cache.
    add_executable(undorts_editor_overlay_test editor_overlay_test.cpp)
    undorts_configure_target(undorts_editor_overlay_test)
    target_link_libraries(undorts_editor_overlay_test PRIVATE undorts_editor undorts_project undorts_formats undorts_platform undorts_ui undorts_imgui undorts_core)
    target_include_directories(undorts_editor_overlay_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_overlay COMMAND undorts_editor_overlay_test)
    # Its layers of marks and lines (docs/editor.md 3.4): .gpx and .kml on the route's ground.
    add_executable(undorts_editor_marks_test editor_marks_test.cpp)
    undorts_configure_target(undorts_editor_marks_test)
    target_link_libraries(undorts_editor_marks_test PRIVATE undorts_editor undorts_project undorts_formats undorts_platform undorts_ui undorts_imgui undorts_core)
    target_include_directories(undorts_editor_marks_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_marks COMMAND undorts_editor_marks_test)
    # Relief from geodata (docs/editor.md stage 7): HGT, GeoTIFF, UTM, the cache, the tiles.
    add_executable(undorts_editor_dem_test editor_dem_test.cpp)
    undorts_configure_target(undorts_editor_dem_test)
    target_link_libraries(undorts_editor_dem_test PRIVATE undorts_editor undorts_project undorts_assets undorts_formats undorts_scene undorts_platform undorts_core ZLIB::ZLIB)
    target_include_directories(undorts_editor_dem_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_dem COMMAND undorts_editor_dem_test)
    # Its Fill tool (docs/editor.md stage 8): the scatter brush, its files, the undo, the build.
    add_executable(undorts_editor_fill_test editor_fill_test.cpp)
    undorts_configure_target(undorts_editor_fill_test)
    target_link_libraries(undorts_editor_fill_test PRIVATE undorts_editor undorts_track undorts_project undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_fill_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_fill COMMAND undorts_editor_fill_test)
    # Its roads (docs/editor.md, "Roads"): drawn, laid with their ground, undone, built.
    add_executable(undorts_editor_road_test editor_road_test.cpp)
    undorts_configure_target(undorts_editor_road_test)
    target_link_libraries(undorts_editor_road_test PRIVATE undorts_editor undorts_track undorts_project undorts_simulation undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_road_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_road COMMAND undorts_editor_road_test)
    # Its platforms (docs/editor.md, "Platforms"): placed along the track, their ground, following it, undone, built.
    add_executable(undorts_editor_platform_test editor_platform_test.cpp)
    undorts_configure_target(undorts_editor_platform_test)
    target_link_libraries(undorts_editor_platform_test PRIVATE undorts_editor undorts_track undorts_project undorts_simulation undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_platform_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_platform COMMAND undorts_editor_platform_test)
    # Its fences (docs/editor.md, "Fences"): drawn, on the ground, their gates, along the track, undone, built.
    add_executable(undorts_editor_fence_test editor_fence_test.cpp)
    undorts_configure_target(undorts_editor_fence_test)
    target_link_libraries(undorts_editor_fence_test PRIVATE undorts_editor undorts_track undorts_project undorts_simulation undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_fence_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_fence COMMAND undorts_editor_fence_test)
    # The Track tool's aids (docs/editor.md, "Track tools"): the ruler, a track beside, a curve between straights.
    add_executable(undorts_editor_track_aids_test editor_track_aids_test.cpp)
    undorts_configure_target(undorts_editor_track_aids_test)
    target_link_libraries(undorts_editor_track_aids_test PRIVATE undorts_editor undorts_track undorts_project undorts_assets undorts_formats undorts_scene undorts_core)
    target_include_directories(undorts_editor_track_aids_test PRIVATE ${PROJECT_SOURCE_DIR}/editor/src)
    add_test(NAME undorts.editor_track_aids COMMAND undorts_editor_track_aids_test)
endif()

add_executable(undorts_moving_cars_test moving_cars_test.cpp)
undorts_configure_target(undorts_moving_cars_test)
target_link_libraries(undorts_moving_cars_test PRIVATE undorts_renderer)
add_test(NAME undorts.moving_cars COMMAND undorts_moving_cars_test)

# A picture of models from their side (the consist editor's cards of cars,
# docs/consist-editor.md): made with no card.
add_executable(undorts_side_picture_test side_picture_test.cpp)
undorts_configure_target(undorts_side_picture_test)
target_link_libraries(undorts_side_picture_test PRIVATE undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.side_picture COMMAND undorts_side_picture_test)

# The consist editor's cards' pictures (viewer/src/consist_pictures.hpp):
# their folder held under its size; with the test installation, pictures of
# a sample of its cars made, kept as files and read back.
if(TARGET undorts_viewer_core AND TARGET undorts_editor)
    add_executable(undorts_consist_pictures_test consist_pictures_test.cpp)
    undorts_configure_target(undorts_consist_pictures_test)
    undorts_copy_wgpu_runtime(undorts_consist_pictures_test)
    target_link_libraries(undorts_consist_pictures_test PRIVATE undorts_viewer_core)
    add_test(NAME undorts.consist_pictures COMMAND undorts_consist_pictures_test)
    if(UNDORTS_TEST_ROOT)
        add_test(NAME undorts.content.consist_pictures
                 COMMAND undorts_consist_pictures_test "${UNDORTS_TEST_ROOT}" "${CMAKE_BINARY_DIR}/consist_pictures_scratch")
    endif()
endif()

# UndoRTS's own model (docs/editor.md, 2.2): the .orc container, the MSTS
# shape importer, the import cache.
add_executable(undorts_asset_model_test asset_model_test.cpp)
undorts_configure_target(undorts_asset_model_test)
target_link_libraries(undorts_asset_model_test PRIVATE undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.asset_model COMMAND undorts_asset_model_test)
if(UNDORTS_TEST_ROOT)
    # In four parts side by side: every shape and texture of the installation once.
    foreach(part RANGE 3)
        add_test(NAME undorts.content.asset_model_${part} COMMAND undorts_asset_model_test "${UNDORTS_TEST_ROOT}" ${part} 4)
    endforeach()
endif()

# UndoRTS's own terrain tile and the height sampler (docs/editor.md 3.2).
add_executable(undorts_terrain_tile_test terrain_tile_test.cpp)
undorts_configure_target(undorts_terrain_tile_test)
target_link_libraries(undorts_terrain_tile_test PRIVATE undorts_renderer undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.terrain_tile COMMAND undorts_terrain_tile_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.terrain_tile COMMAND undorts_terrain_tile_test "${UNDORTS_TEST_ROOT}")
endif()

# The track's model (docs/editor.md stage 4): clothoids, alignments,
# pieces, the components' files; the installed routes' track as the scene.
add_executable(undorts_track_model_test track_model_test.cpp)
undorts_configure_target(undorts_track_model_test)
target_link_libraries(undorts_track_model_test PRIVATE undorts_track undorts_text)
add_test(NAME undorts.track_model COMMAND undorts_track_model_test)
# The overhead contact line (docs/editor.md): the masts' places, the wires,
# their models, no window.
add_executable(undorts_catenary_test catenary_test.cpp)
undorts_configure_target(undorts_catenary_test)
undorts_copy_wgpu_runtime(undorts_catenary_test)
target_link_libraries(undorts_catenary_test PRIVATE undorts_renderer undorts_track undorts_assets undorts_scene)
add_test(NAME undorts.catenary COMMAND undorts_catenary_test)

# Roads (track/road.hpp): the line, its heights, crossings and mouths, the
# mesh and the model the renderer makes of it.
add_executable(undorts_road_test road_test.cpp)
undorts_configure_target(undorts_road_test)
undorts_copy_wgpu_runtime(undorts_road_test)
target_link_libraries(undorts_road_test PRIVATE undorts_renderer undorts_track undorts_assets undorts_scene)
add_test(NAME undorts.road COMMAND undorts_road_test)

# Platforms (track/platform_body.hpp): the edge by the clearance, islands,
# the mesh, the models on it, the issues.
add_executable(undorts_platform_test platform_test.cpp)
undorts_configure_target(undorts_platform_test)
undorts_copy_wgpu_runtime(undorts_platform_test)
target_link_libraries(undorts_platform_test PRIVATE undorts_renderer undorts_track undorts_assets undorts_scene)
add_test(NAME undorts.platform COMMAND undorts_platform_test)
# Fences (track/fence.hpp): the posts, the corners, the gates, the mesh,
# the issues.
add_executable(undorts_fence_test fence_test.cpp)
undorts_configure_target(undorts_fence_test)
undorts_copy_wgpu_runtime(undorts_fence_test)
target_link_libraries(undorts_fence_test PRIVATE undorts_renderer undorts_track undorts_assets undorts_scene)
add_test(NAME undorts.fence COMMAND undorts_fence_test)
add_executable(undorts_track_build_test track_build_test.cpp)
undorts_configure_target(undorts_track_build_test)
target_link_libraries(undorts_track_build_test PRIVATE undorts_track undorts_simulation undorts_formats)
add_test(NAME undorts.track_build COMMAND undorts_track_build_test)
add_executable(undorts_track_scene_test track_scene_test.cpp)
undorts_configure_target(undorts_track_scene_test)
target_link_libraries(undorts_track_scene_test PRIVATE undorts_project undorts_track undorts_assets undorts_simulation undorts_formats undorts_core)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.track_scene COMMAND undorts_track_scene_test "${UNDORTS_TEST_ROOT}")
endif()

# The glTF importer (docs/editor.md 3.1): a small glTF made by the test.
add_executable(undorts_gltf_import_test gltf_import_test.cpp)
undorts_configure_target(undorts_gltf_import_test)
target_link_libraries(undorts_gltf_import_test PRIVATE undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.gltf_import COMMAND undorts_gltf_import_test)

# BMP and TGA: every kind read, wrong headers refused, spoilt and cut files.
add_executable(undorts_bmp_tga_test bmp_tga_test.cpp)
undorts_configure_target(undorts_bmp_tga_test)
target_link_libraries(undorts_bmp_tga_test PRIVATE undorts_formats)
add_test(NAME undorts.bmp_tga COMMAND undorts_bmp_tga_test)

# The model importers (docs/editor.md 3.1): small models made by the test,
# the files of each format spoilt and cut too.
add_executable(undorts_model_import_test model_import_test.cpp)
undorts_configure_target(undorts_model_import_test)
target_link_libraries(undorts_model_import_test PRIVATE undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.model_import COMMAND undorts_model_import_test)

# The map editor's pictures of a material: the lit ball, a model's part.
add_executable(undorts_material_preview_test material_preview_test.cpp)
undorts_configure_target(undorts_material_preview_test)
target_link_libraries(undorts_material_preview_test PRIVATE undorts_assets undorts_formats undorts_core)
add_test(NAME undorts.material_preview COMMAND undorts_material_preview_test)

# Projects and building them into routes (docs/editor.md, 2.3).
add_executable(undorts_project_build_test project_build_test.cpp)
undorts_configure_target(undorts_project_build_test)
target_link_libraries(undorts_project_build_test PRIVATE undorts_project)
add_test(NAME undorts.project_build COMMAND undorts_project_build_test)
# The signals' names and flags in the .rtsdb (docs/editor.md, 2026-12-28).
add_executable(undorts_signal_units_test signal_units_test.cpp)
undorts_configure_target(undorts_signal_units_test)
target_link_libraries(undorts_signal_units_test PRIVATE undorts_project undorts_track undorts_simulation undorts_scene)
add_test(NAME undorts.signal_units COMMAND undorts_signal_units_test)
# A project's consists and cars' data in its built route, for the game and the server.
add_executable(undorts_project_trains_test project_trains_test.cpp)
undorts_configure_target(undorts_project_trains_test)
target_link_libraries(undorts_project_trains_test PRIVATE undorts_project undorts_server undorts_track undorts_scene)
add_test(NAME undorts.project_trains COMMAND undorts_project_trains_test)
# Which files use which (docs/editor.md, "Asset references").
add_executable(undorts_project_references_test project_references_test.cpp)
undorts_configure_target(undorts_project_references_test)
target_link_libraries(undorts_project_references_test PRIVATE undorts_project undorts_track undorts_scene)
add_test(NAME undorts.project_references COMMAND undorts_project_references_test)

# Moving files with the references to them (docs/editor.md, "Moving assets").
add_executable(undorts_project_move_test project_move_test.cpp)
undorts_configure_target(undorts_project_move_test)
target_link_libraries(undorts_project_move_test PRIVATE undorts_project undorts_track undorts_scene undorts_text)
add_test(NAME undorts.project_move COMMAND undorts_project_move_test)
# The copies of what is not saved (docs/editor.md, "Autosave").
add_executable(undorts_project_autosave_test project_autosave_test.cpp)
undorts_configure_target(undorts_project_autosave_test)
target_link_libraries(undorts_project_autosave_test PRIVATE undorts_project undorts_core)
add_test(NAME undorts.project_autosave COMMAND undorts_project_autosave_test)
if(UNDORTS_TEST_ROOT)
    add_test(NAME undorts.content.project_build COMMAND undorts_project_build_test "${UNDORTS_TEST_ROOT}")
endif()

# Prefabs: a scene used as an object of another, and built into the route
# (docs/scene.md, "Prefabs").
add_executable(undorts_prefab_test prefab_test.cpp)
undorts_configure_target(undorts_prefab_test)
target_link_libraries(undorts_prefab_test PRIVATE undorts_project)
add_test(NAME undorts.prefab COMMAND undorts_prefab_test)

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

# A file's time on the system clock without clock_cast (MSVC's needs icu.dll,
# missing on some Windows: a network game's join ended there, 2026-12-15).
add_executable(undorts_file_time_test file_time_test.cpp)
undorts_configure_target(undorts_file_time_test)
target_include_directories(undorts_file_time_test PRIVATE ${PROJECT_SOURCE_DIR}/include)
add_test(NAME undorts.file_time COMMAND undorts_file_time_test)

# Script mods, stage 1 (docs/mods-api.md, "the base"): manifests, where mods
# are found, the host of each side and its sandbox, the SDK's examples
# (it reads them from the sources). `undorts_mods_test --bench` measures.
add_executable(undorts_mods_test mods_test.cpp)
undorts_configure_target(undorts_mods_test)
target_link_libraries(undorts_mods_test PRIVATE undorts_mods undorts_scene undorts_script undorts_text undorts_trainplugin)
target_compile_definitions(undorts_mods_test PRIVATE UNDORTS_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME undorts.mods COMMAND undorts_mods_test)
# Its misbehaving mods are timed (a 50 ms limit, a tick's 10 ms): alone, not
# beside seven other tests on the CPU.
set_tests_properties(undorts.mods PROPERTIES RUN_SERIAL TRUE)

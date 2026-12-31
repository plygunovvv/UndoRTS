# undorts_trackmap: the map of a route's track from above (Track map,
# include/undorts/trackmap/track_map.hpp), drawn with ImGui: the viewer's
# Track control and the server's window are built on it.
add_library(undorts_trackmap STATIC
    src/label_layout.cpp
    src/track_map.cpp)
undorts_configure_target(undorts_trackmap)
target_link_libraries(undorts_trackmap PUBLIC undorts_simulation undorts_formats undorts_ui undorts_imgui)

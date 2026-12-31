# undorts-signalling: a route's station diagrams for checking (stage 1a of
# docs/native-signalling-implementation.md): the stations, tracks and parks
# derived from the labels and the route database, a station laid out by the
# builder with its report, its picture drawn by the consoles' own drawing
# (rasterised in software: no window, no GPU) and its layout file.
add_executable(undorts_signalling_check src/main.cpp src/hand_switches.cpp src/journal.cpp src/raster.cpp)
set_target_properties(undorts_signalling_check PROPERTIES OUTPUT_NAME undorts-signalling)
undorts_configure_target(undorts_signalling_check)
target_link_libraries(undorts_signalling_check PRIVATE undorts_diagram_ui undorts_signalling_route undorts_signalling_derive undorts_simulation undorts_assets undorts_formats
    undorts_core undorts_text)

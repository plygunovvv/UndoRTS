# undorts_diagram: a station's schematic diagram as data (its layout, read
# from a file until the stage 1a builder computes it);
# undorts_diagram_ui: drawing it with its live state into an ImGui draw list
# (docs/native-signalling-implementation.md, "The diagram").
# The builder (stage 1a, include/undorts/diagram/builder.hpp): a station cut
# out of the route's track laid out on the grid, its edits as constraints.
add_library(undorts_diagram STATIC
    src/layout.cpp
    src/slice.cpp
    src/rows.cpp
    src/main_lines.cpp
    src/near_rows.cpp
    src/streets.cpp
    src/columns.cpp
    src/crossings.cpp
    src/edits.cpp
    src/labels.cpp
    src/build.cpp
    src/spacing.cpp
    src/write.cpp)
undorts_configure_target(undorts_diagram)
target_link_libraries(undorts_diagram PUBLIC undorts_core PRIVATE undorts_text)

add_library(undorts_diagram_ui STATIC
    src/draw.cpp)
undorts_configure_target(undorts_diagram_ui)
target_link_libraries(undorts_diagram_ui PUBLIC undorts_diagram undorts_imgui PRIVATE undorts_text)

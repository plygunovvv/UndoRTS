# The reflection (docs/scripting.md, "The reflection"): types described once,
# their values to JSON5 and back, a JSON5 tree as bytes (built scenes, undo).
add_library(undorts_reflect STATIC
    src/reflect.cpp
    src/binary.cpp)
undorts_configure_target(undorts_reflect)
target_link_libraries(undorts_reflect PUBLIC undorts_core glm::glm)

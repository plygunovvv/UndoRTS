# undorts_industry: the route's industries (docs/cargo.md, "Destinations"):
# its pickups by the tracks they serve, what each loads and unloads, and
# where a car goes to be worked next. The game and the server run the same
# code; no ImGui, no network.
add_library(undorts_industry STATIC
    src/labels.cpp
    src/industries.cpp
    src/destination.cpp
    src/destinations.cpp
    src/load.cpp)
undorts_configure_target(undorts_industry)
target_link_libraries(undorts_industry PUBLIC undorts_simulation undorts_assets undorts_formats undorts_core
                                       PRIVATE undorts_signalling_derive)

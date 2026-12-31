# undorts_signalling_route: a real route as a line for the interlocking
# (include/undorts/signalling/route_line.hpp): the track and the stations
# derived from the route's files, each station's diagram laid out, the
# interlocking's infrastructure built under the diagrams' names. Apart from
# undorts_signalling, which links neither the simulation nor the diagrams.
add_library(undorts_signalling_route STATIC
    crossing_watch.cpp
    route_crossings.cpp
    route_line.cpp
    route_profile.cpp
    route_wire.cpp)
undorts_configure_target(undorts_signalling_route)
target_link_libraries(undorts_signalling_route PUBLIC undorts_signalling undorts_signalling_derive undorts_diagram
    PRIVATE undorts_simulation undorts_formats undorts_text)

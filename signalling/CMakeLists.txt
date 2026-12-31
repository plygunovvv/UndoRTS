# undorts_signalling: the interlocking (docs/native-signalling-implementation.md,
# stages 1 and 3): the infrastructure built from station plans, the run-time
# state, the commands with their refusals, the tick, the canonical form with
# its hash. No ImGui, no diagram, no clock of the machine: the server and the
# АРМ's simulator run the same code.
add_library(undorts_signalling STATIC
    src/plan.cpp
    src/routes.cpp
    src/variants.cpp
    src/route_infrastructure.cpp
    src/occupancy.cpp
    src/way.cpp
    src/world.cpp
    src/commands.cpp
    src/road_crossings.cpp
    src/chain.cpp
    src/reasons.cpp
    src/canonical.cpp
    src/infra_text.cpp
    src/session.cpp
    src/train_papers.cpp
    src/graph_marks.cpp
    src/schedule.cpp
    src/profile.cpp)
undorts_configure_target(undorts_signalling)
target_link_libraries(undorts_signalling PUBLIC undorts_core PRIVATE undorts_text)

# The derivation's step 4 (stage 1a): a route's track for the station
# diagrams and its stations, tracks and parks from the labels and the route
# database (include/undorts/signalling/derive_stations.hpp). Apart from
# undorts_signalling, which links no simulation.
add_library(undorts_signalling_derive STATIC
    src/derive_stations.cpp
    src/route_corrections.cpp)
undorts_configure_target(undorts_signalling_derive)
target_link_libraries(undorts_signalling_derive PUBLIC undorts_core PRIVATE undorts_simulation undorts_formats undorts_text)

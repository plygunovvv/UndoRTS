# undorts_net: the RTS network protocol (docs/net.md): the framing, the
# package names, the startup snapshot, the packages of a game in play, and a
# TCP connection to an RTS server as a player; UndoRTS's protocol v2
# (src/v2: its message format, frames and messages).
add_library(undorts_net STATIC
    src/bots.cpp
    src/connection.cpp
    src/packages.cpp
    src/placement.cpp
    src/snapshot.cpp
    src/voice.cpp
    src/wire.cpp
    src/v2/clock.cpp
    src/v2/codec.cpp
    src/v2/frames.cpp
    src/v2/messages.cpp
    src/v2/signalling.cpp)
undorts_configure_target(undorts_net)
if(WIN32)
    target_link_libraries(undorts_net PUBLIC ws2_32)
endif()
find_package(Threads REQUIRED)
target_link_libraries(undorts_net PUBLIC Threads::Threads)
# The bots say this UndoRTS's version in their hello (core::version_text()).
target_link_libraries(undorts_net PRIVATE undorts_core)

# undorts_net_world: a snapshot in UndoRTS terms (junctions, signal
# overrides, train fronts, remote trains' motion), on top of the simulation.
add_library(undorts_net_world STATIC
    src/world.cpp)
undorts_configure_target(undorts_net_world)
target_link_libraries(undorts_net_world PUBLIC undorts_net undorts_simulation)

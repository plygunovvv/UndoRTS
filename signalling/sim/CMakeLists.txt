# undorts_signalling_sim: the АРМ's simulator (undorts-arm --sim): the
# interlocking with a simple train engine, the faults of its menu, recordings
# and snapshots, and the session a console has with it in the same process.
# Its line is made of diagram layouts, hence undorts_diagram.
add_library(undorts_signalling_sim STATIC
    line.cpp
    simulator.cpp
    graph_watch.cpp
    recording.cpp
    local_session.cpp
    room.cpp
    remote.cpp
    timetable_line.cpp)
undorts_configure_target(undorts_signalling_sim)
# Its trains run by the timetables' train model (timetables/running.hpp), and a timetable's
# trains become its plans (timetable_line.cpp): the simulator is a consumer of that library.
target_link_libraries(undorts_signalling_sim PUBLIC undorts_signalling undorts_diagram undorts_timetables PRIVATE undorts_text)

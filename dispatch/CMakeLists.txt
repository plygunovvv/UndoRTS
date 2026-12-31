# undorts_dispatch: the consoles' windows (docs/native-signalling-implementation.md,
# "Modules"): the АРМ ДСП's station window, command bar, object panel, route
# queue, journal, status line and legends, drawn from a Console. ImGui only,
# no renderer's backend: undorts-arm draws them with OpenGL, the game client
# later with WebGPU.
add_library(undorts_dispatch STATIC
    src/blocks.cpp
    src/blocks_diagram.cpp
    src/blocks_json.cpp
    src/client.cpp
    src/desk.cpp
    src/frame.cpp
    src/legend_window.cpp
    src/line_desk.cpp
    src/graph_forms.cpp
    src/sounds.cpp
    src/train_card.cpp
    src/object_window.cpp
    src/queue_journal.cpp
    src/sheet_table.cpp
    src/sheets.cpp
    src/sheets_dsp.cpp
    src/sheets_queue.cpp
    src/sheets_auto.cpp
    src/sheets_author.cpp
    src/sheets_line.cpp
    src/sheets_graph.cpp
    src/station_window.cpp
    src/timetable_desk.cpp
    src/train_papers.cpp
    src/workplace.cpp)
undorts_configure_target(undorts_dispatch)
# The consoles in work (client.hpp, desk.hpp) talk to the interlocking through
# signalling::Session: the simulator or a server's line (workplace.hpp), in
# undorts-arm and in the game's console mode alike.
target_link_libraries(undorts_dispatch PUBLIC undorts_diagram_ui undorts_ui undorts_imgui undorts_core undorts_signalling undorts_signalling_sim
                                       PRIVATE undorts_etsng)

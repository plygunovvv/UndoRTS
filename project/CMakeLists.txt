# Projects and building them into routes (docs/editor.md, 2.3).
add_library(undorts_project STATIC
    src/autosave.cpp
    src/build.cpp
    src/file_lock.cpp
    src/files.cpp
    src/materials.cpp
    src/move.cpp
    src/project.cpp
    src/signal_units.cpp
    src/references.cpp
    src/train_paths.cpp
    src/catenary_power.cpp
    src/walk.cpp)
undorts_configure_target(undorts_project)
target_link_libraries(undorts_project PUBLIC undorts_assets undorts_formats undorts_simulation undorts_core PRIVATE undorts_signalling_derive undorts_text)
if(WIN32)
    target_link_libraries(undorts_project PRIVATE shell32 ole32)
endif()

# Projects and building them into routes (docs/editor.md, 2.3).
add_library(undorts_project STATIC
    src/build.cpp
    src/project.cpp)
undorts_configure_target(undorts_project)
target_link_libraries(undorts_project PUBLIC undorts_assets undorts_formats undorts_core)
if(WIN32)
    target_link_libraries(undorts_project PRIVATE shell32 ole32)
endif()

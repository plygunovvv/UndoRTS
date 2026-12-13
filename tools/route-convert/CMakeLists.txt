# An RTS route made an UndoRTS project (docs/editor.md, 2.5).
add_library(undorts_route_convert STATIC src/route_convert.cpp)
undorts_configure_target(undorts_route_convert)
target_link_libraries(undorts_route_convert PUBLIC undorts_project undorts_assets)

add_executable(undorts_route_convert_tool src/main.cpp)
set_target_properties(undorts_route_convert_tool PROPERTIES OUTPUT_NAME undorts-route-convert)
undorts_configure_target(undorts_route_convert_tool)
target_link_libraries(undorts_route_convert_tool PRIVATE undorts_route_convert)
if(WIN32)
    target_link_libraries(undorts_route_convert_tool PRIVATE shell32)
endif()

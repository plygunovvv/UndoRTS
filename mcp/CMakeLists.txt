# undorts_mcp: the editor's MCP server (docs/editor.md, "MCP"): the
# protocol (endpoint.cpp) and a small HTTP server on 127.0.0.1
# (http_server.cpp), without ImGui or the GPU.
add_library(undorts_mcp STATIC
    src/endpoint.cpp
    src/http_server.cpp)
undorts_configure_target(undorts_mcp)
target_link_libraries(undorts_mcp PUBLIC undorts_core)
if(WIN32)
    target_link_libraries(undorts_mcp PRIVATE ws2_32)
endif()

# undorts-bots: headless players over the real protocol, through a slow
# link if asked (docs/net.md, "Bots").
add_executable(undorts_bots src/main.cpp)
set_target_properties(undorts_bots PROPERTIES OUTPUT_NAME undorts-bots)
undorts_configure_target(undorts_bots)
target_link_libraries(undorts_bots PRIVATE undorts_net undorts_core)

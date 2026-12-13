# undorts-ace: ACE textures to PNG and back (DXT1, RGB, RGB + mask, RGBA),
# a file, a folder, or a double click on an .ace once registered.
add_executable(undorts_ace src/main.cpp)
set_target_properties(undorts_ace PROPERTIES OUTPUT_NAME undorts-ace)
undorts_configure_target(undorts_ace)
target_link_libraries(undorts_ace PRIVATE undorts_formats undorts_core)
if(WIN32)
    target_link_libraries(undorts_ace PRIVATE shell32 user32 advapi32)
endif()

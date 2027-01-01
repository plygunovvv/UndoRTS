# A single native object, compiled with the host's Rust toolchain. The game,
# renderer and launcher share it without a second allocator or runtime DLL.
find_program(UNDORTS_RUSTC rustc REQUIRED)
set(runtime_obj "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/undorts_runtime${CMAKE_CXX_OUTPUT_EXTENSION}")
set(runtime_sources src/lib.rs src/visibility.rs src/launcher.rs src/streaming.rs src/pacing.rs)
add_custom_command(OUTPUT "${runtime_obj}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>"
    COMMAND "${UNDORTS_RUSTC}" --edition=2021 --crate-name undorts_runtime --crate-type=lib
        --emit=obj -C panic=abort -C opt-level=3 -C codegen-units=1
        "${CMAKE_CURRENT_SOURCE_DIR}/src/lib.rs" -o "${runtime_obj}"
    DEPENDS ${runtime_sources} VERBATIM)
add_library(undorts_runtime STATIC "${runtime_obj}")
set_target_properties(undorts_runtime PROPERTIES LINKER_LANGUAGE CXX)
if(BUILD_TESTING)
    set(runtime_test "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/undorts_runtime_test${CMAKE_EXECUTABLE_SUFFIX}")
    add_custom_command(OUTPUT "${runtime_test}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>"
        COMMAND "${UNDORTS_RUSTC}" --edition=2021 --test -O "${CMAKE_CURRENT_SOURCE_DIR}/src/lib.rs" -o "${runtime_test}"
        DEPENDS ${runtime_sources} VERBATIM)
    add_custom_target(undorts_test_runtime ALL DEPENDS "${runtime_test}")
    add_test(NAME undorts.runtime COMMAND "${runtime_test}")
endif()

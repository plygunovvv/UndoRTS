# undorts_etsng: the ЕТСНГ cargo classifier (docs/cargo.md, "The ЕТСНГ codes"):
# its codes, names and groups, a search among them, the codes of the game's
# cargo kinds. Its table (data/etsng.tsv, made by tools/etsng/make_etsng.py)
# is built into the programs: the consoles, the server and the game have it
# with no file beside them. It knows no RTS file, no network and no window.
add_library(undorts_etsng STATIC
    src/etsng.cpp)
undorts_configure_target(undorts_etsng)
target_link_libraries(undorts_etsng PUBLIC undorts_core)
set(UNDORTS_ETSNG_INC "${CMAKE_CURRENT_BINARY_DIR}/generated/etsng_data.inc")
add_custom_command(
    OUTPUT "${UNDORTS_ETSNG_INC}"
    COMMAND "${CMAKE_COMMAND}" "-DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/data/etsng.tsv" "-DOUTPUT=${UNDORTS_ETSNG_INC}" "-DNAME=etsng_data"
            -P "${PROJECT_SOURCE_DIR}/cmake/embed_file.cmake"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/data/etsng.tsv" "${PROJECT_SOURCE_DIR}/cmake/embed_file.cmake"
    COMMENT "Building the cargo classifier in"
    VERBATIM)
target_sources(undorts_etsng PRIVATE "${UNDORTS_ETSNG_INC}")
target_include_directories(undorts_etsng PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")

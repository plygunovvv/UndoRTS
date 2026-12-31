# The example native module "hello" (docs/mods-api.md, "Native modules").
# On its own:  cmake -S . -B build && cmake --build build --config Release
# UndoRTS builds it with its tests too (tests/CMakeLists.txt).
cmake_minimum_required(VERSION 3.20)
project(undorts_native_hello C)

add_library(undorts_native_hello MODULE hello.c)
# sdk/native/undorts_luau.h: the only header a module needs.
target_include_directories(undorts_native_hello PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set_target_properties(undorts_native_hello PROPERTIES C_STANDARD 99 PREFIX "")
# The file's name is the module's with the platform: hello.win64.dll.
if(WIN32)
    set_target_properties(undorts_native_hello PROPERTIES OUTPUT_NAME "hello.win64" SUFFIX ".dll")
elseif(APPLE)
    set_target_properties(undorts_native_hello PROPERTIES OUTPUT_NAME "hello.macos" SUFFIX ".dylib")
else()
    set_target_properties(undorts_native_hello PROPERTIES OUTPUT_NAME "hello.linux64" SUFFIX ".so")
endif()

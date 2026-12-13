# The UndoRTS train plugin SDK: the C ABI (include/undorts/plugin/train_plugin.h),
# its C++ layer (train_plugin.hpp) and samples. A plugin needs nothing else
# from UndoRTS.
add_library(undorts_fake_native SHARED samples/fake_native/fake_native.cpp)
target_compile_features(undorts_fake_native PRIVATE cxx_std_20)
target_include_directories(undorts_fake_native PRIVATE "${PROJECT_SOURCE_DIR}/include")
if(MSVC)
    target_compile_options(undorts_fake_native PRIVATE /W4 /permissive- /utf-8)
endif()

# The ВЛ10к's logic ported from its RTS DLL (an example of a real plugin).
add_library(undorts_vl10k_native SHARED samples/vl10k/vl10k_native.cpp)
target_compile_features(undorts_vl10k_native PRIVATE cxx_std_20)
target_include_directories(undorts_vl10k_native PRIVATE "${PROJECT_SOURCE_DIR}/include")
set_target_properties(undorts_vl10k_native PROPERTIES OUTPUT_NAME vl10k_native)
if(MSVC)
    target_compile_options(undorts_vl10k_native PRIVATE /W4 /permissive- /utf-8)
endif()

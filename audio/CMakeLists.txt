add_library(undorts_audio STATIC
    src/announcer.cpp
    src/audio_engine.cpp
    src/echo_node.cpp
    src/interior_acoustics.cpp
    src/miniaudio.cpp
    src/sound_bank.cpp
    src/sound_instance.cpp
    src/speaker_filter.cpp
    src/voice.cpp
    src/voice_playout.cpp
    src/world_sounds.cpp)
undorts_configure_target(undorts_audio)
target_link_libraries(undorts_audio PUBLIC undorts_core undorts_formats glm::glm PRIVATE undorts_text opus)
target_include_directories(undorts_audio SYSTEM PRIVATE "${miniaudio_SOURCE_DIR}" "${miniaudio_SOURCE_DIR}/extras")
# Third-party implementation file: no project warnings.
if(MSVC)
    set_source_files_properties(src/miniaudio.cpp PROPERTIES COMPILE_OPTIONS "/W0")
else()
    set_source_files_properties(src/miniaudio.cpp PROPERTIES COMPILE_OPTIONS "-w")
endif()

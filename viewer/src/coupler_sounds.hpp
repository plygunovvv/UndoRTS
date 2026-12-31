#pragma once

// UndoRTS's couplers' jerk (testers 2026-12-13): with UndoRTS's couplers
// (CouplerModel::undorts, the draft gears at every joint) a joint pulled out
// to the end of its slack jerks (Train's coupler_jerk event, its amount how
// fast the joint opened, m/s), heard at the joint. RTS has no such sound.
//
// SOUND/UNDORTS/COUPLER/coupler.sms when the content has it, else UndoRTS's
// own script (default_coupler_script): coupler_jerk.wav once, its discrete
// trigger 1, its speed the joint's opening speed (louder the faster).
// UndoRTS ships no clips; a mod lays them down
// (MODS_UNDORTS/<mod>/SOUND/UNDORTS/COUPLER). Off with the sound settings'
// "Couplers jerking" (SoundExtras::coupler_jerks).

#include <cstdint>
#include <memory>
#include <vector>

#include <glm/vec3.hpp>

#include <undorts/audio/sound_bank.hpp>
#include <undorts/audio/sound_instance.hpp>
#include <undorts/core/vfs.hpp>

namespace undorts::viewer {

// UndoRTS's own coupler script (without SOUND/UNDORTS/COUPLER/coupler.sms).
[[nodiscard]] const char* default_coupler_script() noexcept;
// Its discrete trigger: a joint jerked.
inline constexpr std::uint32_t coupler_jerk_trigger = 1;

// A jerk to be heard: where (the scene's place) and how fast the joint opened.
struct CouplerJerkSound {
    glm::vec3 at{};
    float speed{}; // m/s
};

class CouplerSounds {
public:
    explicit CouplerSounds(std::shared_ptr<const core::Vfs> vfs);
    ~CouplerSounds();
    CouplerSounds(const CouplerSounds&) = delete;
    CouplerSounds& operator=(const CouplerSounds&) = delete;

    // Each frame, with the jerks since the last one. `gain` the share of
    // outside sound that gets into the listener's room.
    void update(float elapsed, const std::vector<CouplerJerkSound>& jerks, const glm::vec3& listener, audio::VoiceSink* sink, float gain);
    void stop(audio::VoiceSink& sink);
    // Jerks sounding now.
    [[nodiscard]] std::size_t heard() const noexcept { return voices_.size(); }

private:
    struct Voice {
        std::unique_ptr<audio::SoundInstance> sound;
        glm::vec3 at{};
        float speed{};
        float age{};
        bool started = false;
    };
    void load();

    std::shared_ptr<const core::Vfs> vfs_;
    audio::SoundBank bank_;
    bool loaded_ = false;
    std::shared_ptr<const formats::SoundScript> script_; // none: silent
    core::VirtualPath path_;                             // its clips are looked for from here
    std::vector<Voice> voices_;
    std::uint32_t seed_ = 1;
};

} // namespace undorts::viewer

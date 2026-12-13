#pragma once

// The track retarders' sound (docs/reverse/track.md, "Track retarders";
// docs/track.md). RTS: a retarder's `Sound ( file.sms )`, one sound at the
// ref's Position, its discrete triggers 1 / 2 the setting rises / falls,
// 3 / 4 it is changing / it stopped, 5 / 6 a car starts / stops being
// braked; its variables the speed of the car braked (m/s), Variable1 the
// setting (%), Variable2 the force on that car (N), Variable3 the set force
// (N). No installed retarder has one.
//
// UndoRTS (2026-12-12, testers): a retarder without one plays
// SOUND/UNDORTS/RETARDER/retarder.sms when the content has it, else its own
// script (default_retarder_script): retarder_brake.wav looped while a car
// rolls through it braked (at least half its force on the car), louder the
// faster, retarder_release.wav once
// when it is let go to 0 (UndoRTS's trigger 7). UndoRTS ships no clips; a
// mod lays them down (MODS_UNDORTS/<mod>/SOUND/UNDORTS/RETARDER). Off with
// the sound settings' "Track retarders" (SoundExtras::track_retarders).

#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

#include <glm/vec3.hpp>

#include <undorts/audio/sound_bank.hpp>
#include <undorts/audio/sound_instance.hpp>
#include <undorts/core/vfs.hpp>
#include <undorts/formats/route_world.hpp>
#include <undorts/simulation/retarders.hpp>
#include <undorts/simulation/train.hpp>

namespace undorts::viewer {

// UndoRTS's own retarder script (used without a retarder's Sound and the
// content's SOUND/UNDORTS/RETARDER/retarder.sms).
[[nodiscard]] const char* default_retarder_script() noexcept;
// UndoRTS's trigger beyond RTS's 1..6: the setting let go to 0 from above.
inline constexpr std::uint32_t retarder_released_trigger = 7;

// What one retarder does this frame, for its sound (worked out from the
// trains by RetarderSounds; apart for the tests).
struct RetarderHearing {
    float setting = 0.0f;   // %, the highest of its points'
    float set_force = 0.0f; // N, the highest of its points' at their settings
    std::uint32_t braked = 0; // cars it brakes (force > 0)
    float speed = 0.0f;     // m/s, the fastest of them
    float car_force = 0.0f; // N, its force on that car
};
// A car where a retarder may reach it: its centre on the track, its speed.
struct RetarderCar {
    std::uint32_t node{};
    double offset{};
    float speed{}; // m/s, without its sign
};
// Every car of the trains (on the track).
[[nodiscard]] std::vector<RetarderCar> retarder_cars(const std::vector<const simulation::Train*>& trains);
// The retarder `retarder`'s points' forces on `cars`. A car counts as
// braked with a force above 0 (RTS's), or at least `share` of the set force
// (UndoRTS's own script: 0.5, so a car in the force's fading tail past the
// beams does not set its whole squeal off).
[[nodiscard]] RetarderHearing hear_retarder(const simulation::Retarders& retarders, const simulation::Retarders::Retarder& retarder,
                                            std::span<const RetarderCar> cars, float share = 0.0f);
// The share UndoRTS's own script takes.
inline constexpr float own_script_braked_share = 0.5f;

// Its triggers between two frames: the setting's rise (1) or fall (2),
// changing (3) and stopped (4, a quarter of a second without a change),
// the first car braked (5) and the last let go (6), and UndoRTS's 7.
struct RetarderTriggerState {
    float setting = 0.0f;
    bool changing = false;
    float still = 0.0f; // s since the last change
    std::uint32_t braked = 0;
};
void retarder_triggers(RetarderTriggerState& state, const RetarderHearing& now, float elapsed, std::vector<std::uint32_t>& out);

class RetarderSounds {
public:
    RetarderSounds(std::shared_ptr<const core::Vfs> vfs, core::VirtualPath route);
    ~RetarderSounds();
    RetarderSounds(const RetarderSounds&) = delete;
    RetarderSounds& operator=(const RetarderSounds&) = delete;

    // Each frame. `origin`: the scene's; `gain` the share of outside sound
    // that gets into the listener's room.
    void update(float elapsed, const simulation::Retarders& retarders, const std::vector<const simulation::Train*>& trains,
                const formats::RoutePosition& origin, const glm::vec3& listener, audio::VoiceSink* sink, float gain);
    void stop(audio::VoiceSink& sink);
    // Retarders heard now (a sound playing).
    [[nodiscard]] std::size_t heard() const noexcept;

private:
    struct Script {
        std::shared_ptr<const formats::SoundScript> script; // none: silent
        core::VirtualPath path; // its clips are looked for from here
        bool own = false;       // UndoRTS's (the retarder has no Sound)
    };
    struct State {
        bool seen = false;
        RetarderTriggerState triggers;
        std::vector<std::uint32_t> pending;
        std::unique_ptr<audio::SoundInstance> sound;
    };
    [[nodiscard]] const Script* script_for(const simulation::Retarders::Retarder& retarder);

    std::shared_ptr<const core::Vfs> vfs_;
    core::VirtualPath route_;
    audio::SoundBank bank_;
    std::unordered_map<std::string, std::unique_ptr<Script>> scripts_; // by the .sms's key; "" UndoRTS's own
    std::unordered_map<std::uint32_t, State> states_;                   // by the ref's ID
};

} // namespace undorts::viewer

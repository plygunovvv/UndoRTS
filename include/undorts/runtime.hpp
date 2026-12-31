#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace undorts::runtime {

// C ABI shared with runtime/src. All arrays are borrowed for one call.
struct View {
    float planes[6][4];
    float eye[3];
    float far_distance, near_distance;
};
struct Quality {
    float seconds{};
    std::uint32_t frames{}, pressure{}, recovery{};
};
struct Text {
    const char* bytes;
    std::size_t length;
};
inline Text text(std::string_view s) { return {s.data(), s.size()}; }

struct Layout {
    float rail, row, options;
};
static_assert(sizeof(View) == 29 * sizeof(float) && sizeof(Quality) == 16);
static_assert(sizeof(Layout) == 12 && sizeof(Text) == 2 * sizeof(std::size_t));

extern "C" {
void undorts_visibility(const View*, const float* x, const float* y, const float* z, const float* radius,
                        std::size_t count, std::uint8_t* masks);
std::uint32_t undorts_frame_budget(Quality*, float elapsed);
std::size_t undorts_filter(const Text*, std::size_t count, Text query, int* result);
Layout undorts_layout(float width, float height, bool icons);
}
} // namespace undorts::runtime

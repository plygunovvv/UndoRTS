#include <undorts/renderer/sphere_cull.hpp>
#include <undorts/runtime.hpp>

#include <algorithm>
#include <bit>

namespace undorts::renderer {

void cull_spheres(const SphereList& spheres, const Frustum& frustum, const glm::vec3& eye, const float draw_distance, const float near_distance,
                  std::vector<SeenSphere>& seen) {
    seen.clear();
    runtime::View view{{}, {eye.x, eye.y, eye.z}, draw_distance, near_distance};
    for (std::size_t p = 0; p < 6; ++p) {
        const auto& plane = frustum.planes()[p];
        for (int c = 0; c < 4; ++c) view.planes[p][c] = plane[c];
    }
    // A fixed 1 KiB scratch area, even on the largest routes. Only unpack
    // set bits. The Rust kernel always clears unused lanes in the tail.
    constexpr std::size_t block = 4096;
    std::uint8_t masks[block / 4];
    for (std::size_t start = 0; start < spheres.size(); start += block) {
        const auto n = (std::min)(spheres.size() - start, block);
        runtime::undorts_visibility(&view, spheres.x.data() + start, spheres.y.data() + start, spheres.z.data() + start,
                                    spheres.radius.data() + start, n, masks);
        for (std::size_t i = 0; i < (n + 3) / 4; ++i) {
            const unsigned mask = masks[i];
            for (unsigned bits = (mask | (mask >> 4)) & 15u; bits; bits &= bits - 1) {
                const auto lane = static_cast<unsigned>(std::countr_zero(bits));
                seen.push_back({static_cast<std::uint32_t>(start + i * 4 + lane), (mask & (1u << lane)) != 0});
            }
        }
    }
}

} // namespace undorts::renderer

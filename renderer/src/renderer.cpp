#include <undorts/renderer/renderer.hpp>

namespace undorts::renderer {

std::string_view backend_name() noexcept {
#ifdef UNDORTS_HAS_WGPU
    return "wgpu-native";
#else
    return "null";
#endif
}

bool webgpu_available() noexcept {
#ifdef UNDORTS_HAS_WGPU
    return true;
#else
    return false;
#endif
}

} // namespace undorts::renderer

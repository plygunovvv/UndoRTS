#pragma once

#include <string_view>

namespace undorts::renderer {

[[nodiscard]] std::string_view backend_name() noexcept;

[[nodiscard]] bool webgpu_available() noexcept;

} // namespace undorts::renderer

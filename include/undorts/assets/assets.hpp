#pragma once

#include <string_view>

#include <undorts/assets/content_resolver.hpp>

namespace undorts::assets {

[[nodiscard]] std::string_view module_name() noexcept;

} // namespace undorts::assets

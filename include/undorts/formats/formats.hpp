#pragma once

#include <string_view>

#include <undorts/formats/ace_file.hpp>
#include <undorts/formats/shape_description.hpp>
#include <undorts/formats/shape_binary.hpp>
#include <undorts/formats/shape_file.hpp>

namespace undorts::formats {

[[nodiscard]] std::string_view module_name() noexcept;

} // namespace undorts::formats

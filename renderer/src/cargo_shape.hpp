#pragma once

// Builds the cargo pile and stream models (undorts/renderer/cargo_shape.hpp).
// Internal to undorts_renderer.

#include <optional>
#include <string>

#include <undorts/core/vfs.hpp>
#include <undorts/formats/shape_binary.hpp>

namespace undorts::renderer {

struct CargoShape {
    formats::ShapeModel model;
    std::optional<core::VirtualPath> texture; // its texture file
    std::string error;
};

[[nodiscard]] CargoShape build_cargo_shape(const core::VirtualPath& path);

} // namespace undorts::renderer

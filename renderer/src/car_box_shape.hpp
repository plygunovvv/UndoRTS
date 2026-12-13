#pragma once

// Builds the stand-in box of a car not here (undorts/renderer/car_box_shape.hpp).
// Internal to undorts_renderer.

#include <undorts/core/virtual_path.hpp>
#include <undorts/formats/ace_file.hpp>
#include <undorts/formats/shape_binary.hpp>

#include <string>

namespace undorts::renderer {

struct CarBoxShape {
    formats::ShapeModel model;
    formats::AceRgbaImage image; // its texture, made here
    std::string error;
};

[[nodiscard]] CarBoxShape build_car_box_shape(const core::VirtualPath& path);

} // namespace undorts::renderer

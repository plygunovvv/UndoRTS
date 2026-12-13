#pragma once

// The LightSource entries of an ESD_LightSources block (a shape's .sd) or of
// the LightSources block of UndoRTS's override of a shape (shape_override).
// Internal to undorts_formats.

#include <vector>

#include <undorts/formats/shape_description.hpp>

#include "text_tree.hpp"

namespace undorts::formats::detail {

[[nodiscard]] std::vector<ShapeLight> read_light_sources(const TextNode& list);

} // namespace undorts::formats::detail

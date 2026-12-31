#pragma once

// The MSTS shape importer (docs/editor.md, 2.2): a parsed .s
// (formats::ShapeModel) to UndoRTS's model, one to one. A primitive state
// becomes a material (its vertex state and texture states folded in, its
// number kept), the matrices and their hierarchy become nodes, the images
// keep their names ('/' for '\'), the wheels are measured here once.
// The .sd's data and an .undorts override are applied by the loader.

#include <cstdint>

#include <undorts/assets/model.hpp>
#include <undorts/formats/shape_binary.hpp>

namespace undorts::assets {

// Raise when the importer's output changes: the cached and built models
// made by an older one are imported again.
inline constexpr std::uint32_t msts_shape_importer_version = 2; // 2: the second UV set

[[nodiscard]] Model import_msts_shape(const formats::ShapeModel& shape);

} // namespace undorts::assets

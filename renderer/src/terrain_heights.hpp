#pragma once

// The terrain height under a point, as UndoRTS's terrain mesh has it, for the
// shapes RTS builds on the ground (transfers, forests): the route's MSTS
// tiles through assets::HeightField (its rule: each 2x2 block of samples
// fanned round its odd-odd centre, a cell's diagonal alternating in a
// checkerboard, so a transfer lies on what is drawn). Internal to
// undorts_renderer.

#include <utility>

#include <undorts/assets/height_field.hpp>
#include <undorts/core/vfs.hpp>

namespace undorts::renderer {

class TerrainHeights : public assets::HeightField {
public:
    TerrainHeights(const core::Vfs& vfs, core::VirtualPath tiles) : HeightField(msts_tiles(vfs, std::move(tiles))) {}
};

} // namespace undorts::renderer

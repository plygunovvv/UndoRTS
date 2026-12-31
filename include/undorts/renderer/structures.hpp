#pragma once

// UndoRTS's own roads, platforms and fences (formats::StructureShape) as the
// models the streamer names "<world file>.<UiD>.structure".

#include <memory>

#include <undorts/core/vfs.hpp>
#include <undorts/formats/route_world.hpp>

namespace undorts::renderer {

// The mesh such a path names (null: another's path, or it is gone).
[[nodiscard]] std::shared_ptr<const formats::StructureShape> structure_of(const core::Vfs& vfs, const core::VirtualPath& path);

} // namespace undorts::renderer

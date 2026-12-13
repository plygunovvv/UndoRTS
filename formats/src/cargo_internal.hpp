#pragma once

// Internal to undorts_formats: ESD_Pickup_Object read from a .sd's tree.

#include <undorts/formats/cargo.hpp>

#include "text_tree.hpp"

namespace undorts::formats::detail {

[[nodiscard]] PickupDescription read_pickup_description(const TextNode& node);

} // namespace undorts::formats::detail

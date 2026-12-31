#pragma once

#include <undorts/core/vfs.hpp>

#include <string>

namespace undorts::tools {

// --by-hand: the route's switches thrown on foot, and the stations they are in.
int hand_switches_report(core::Vfs& vfs, const std::string& name, bool list);

} // namespace undorts::tools

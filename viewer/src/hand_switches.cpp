#include "hand_switches.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>
#include <utility>

#include <undorts/core/guarded_job.hpp>
#include <undorts/core/load_budget.hpp>
#include <undorts/signalling/derive_stations.hpp>
#include <undorts/ui/text.hpp>

namespace undorts::viewer {

void HandSwitches::seek(const simulation::TrackNetwork& network, std::shared_ptr<const formats::RouteDatabase> database) {
    if (sought_ || !database) return;
    sought_ = true;
    finding_ = std::async(std::launch::async, [&network, database = std::move(database)] {
        const core::LoadSlot load_slot; // the loading threads' budget
        // A throw: none but the hand ones by their shape.
        return core::guarded_job([&] { return signalling::works_switches(network, *database); }, [](const std::string&) { return std::vector<std::uint32_t>{}; });
    });
}

void HandSwitches::take_found() {
    if (!finding_.valid() || finding_.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return;
    works_ = finding_.get();
    if (!works_.empty()) std::cout << ui::trf("access tracks: %zu switches are thrown on foot", works_.size()) << std::endl;
}

bool HandSwitches::by_hand(const simulation::TrackNetwork& network, const std::uint32_t node) {
    take_found();
    const auto* n = network.node(node);
    return n && ((n->shape && n->shape->manual_junction) || std::binary_search(works_.begin(), works_.end(), node));
}

} // namespace undorts::viewer

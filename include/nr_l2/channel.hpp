#pragma once

#include "nr_l2/event_scheduler.hpp"
#include "nr_l2/packet.hpp"

#include <cstddef>
#include <functional>
#include <random>

namespace nr_l2 {

struct ChannelConfig {
    SimTime one_way_delay{5};
    double loss_probability{0.0};
    double duplicate_probability{0.0};
    std::uint32_t seed{1};
};

struct ChannelStats {
    std::size_t transmitted{};
    std::size_t dropped{};
    std::size_t delivered{};
    std::size_t duplicated{};
};

class ImpairedChannel {
public:
    using Receiver = std::function<void(const Packet&)>;

    ImpairedChannel(EventScheduler& scheduler, ChannelConfig config = {});
    void set_uplink_receiver(Receiver receiver) { uplink_receiver_ = std::move(receiver); }
    void set_downlink_receiver(Receiver receiver) { downlink_receiver_ = std::move(receiver); }
    void transmit(Packet packet);
    [[nodiscard]] const ChannelStats& stats() const noexcept { return stats_; }

private:
    void deliver(Packet packet, Receiver receiver);
    bool random_event(double probability);

    EventScheduler& scheduler_;
    ChannelConfig config_;
    std::mt19937 random_;
    Receiver uplink_receiver_;
    Receiver downlink_receiver_;
    ChannelStats stats_;
};

} // namespace nr_l2

#include "nr_l2/channel.hpp"

#include <stdexcept>

namespace nr_l2 {

ImpairedChannel::ImpairedChannel(EventScheduler& scheduler, ChannelConfig config)
    : scheduler_(scheduler), config_(config), random_(config.seed) {
    if (config_.loss_probability < 0.0 || config_.loss_probability > 1.0 ||
        config_.duplicate_probability < 0.0 || config_.duplicate_probability > 1.0) {
        throw std::invalid_argument("channel probabilities must be between 0 and 1");
    }
}

bool ImpairedChannel::random_event(double probability) {
    std::bernoulli_distribution distribution(probability);
    return distribution(random_);
}

void ImpairedChannel::transmit(Packet packet) {
    ++stats_.transmitted;
    if (random_event(config_.loss_probability)) {
        ++stats_.dropped;
        return;
    }

    Receiver receiver = packet.direction == Direction::Uplink
        ? uplink_receiver_ : downlink_receiver_;
    if (!receiver) return;

    scheduler_.schedule(scheduler_.now() + config_.one_way_delay,
                        [this, packet = std::move(packet), receiver]() mutable {
                            deliver(std::move(packet), receiver);
                        });
    if (random_event(config_.duplicate_probability)) {
        ++stats_.duplicated;
        scheduler_.schedule(scheduler_.now() + config_.one_way_delay,
                            [this, packet, receiver]() { deliver(packet, receiver); });
    }
}

void ImpairedChannel::deliver(Packet packet, Receiver receiver) {
    ++stats_.delivered;
    receiver(packet);
}

} // namespace nr_l2

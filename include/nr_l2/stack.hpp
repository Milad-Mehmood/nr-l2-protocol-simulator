#pragma once

#include "nr_l2/channel.hpp"

#include <cstddef>
#include <functional>
#include <vector>

namespace nr_l2 {

struct EndpointStats {
    std::size_t submitted{};
    std::size_t received{};
};

class StackEndpoint {
public:
    StackEndpoint(std::uint8_t endpoint_id, Direction transmit_direction,
                  ImpairedChannel& channel);
    void submit(std::vector<std::uint8_t> payload, std::uint8_t bearer_id = 1);
    void set_receive_callback(std::function<void(const Packet&)> callback) {
        receive_callback_ = std::move(callback);
    }
    void receive(const Packet& packet);
    [[nodiscard]] std::uint8_t endpoint_id() const noexcept { return endpoint_id_; }
    [[nodiscard]] const EndpointStats& stats() const noexcept { return stats_; }

private:
    std::uint8_t endpoint_id_;
    Direction transmit_direction_;
    ImpairedChannel& channel_;
    std::uint64_t next_packet_id_{1};
    std::uint32_t next_sequence_{0};
    EndpointStats stats_;
    std::function<void(const Packet&)> receive_callback_;
};

} // namespace nr_l2

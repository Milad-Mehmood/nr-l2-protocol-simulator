#pragma once

#include <cstdint>
#include <vector>

namespace nr_l2 {

enum class Direction { Uplink, Downlink };

struct Packet {
    std::uint64_t id{};
    Direction direction{Direction::Uplink};
    std::uint8_t bearer_id{};
    std::uint32_t sequence_number{};
    std::vector<std::uint8_t> payload;

    [[nodiscard]] bool empty() const noexcept { return payload.empty(); }
};

} // namespace nr_l2

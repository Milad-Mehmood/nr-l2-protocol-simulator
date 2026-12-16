#include "nr_l2/stack.hpp"

namespace nr_l2 {

StackEndpoint::StackEndpoint(std::uint8_t endpoint_id, Direction transmit_direction,
                             ImpairedChannel& channel)
    : endpoint_id_(endpoint_id), transmit_direction_(transmit_direction), channel_(channel) {}

void StackEndpoint::submit(std::vector<std::uint8_t> payload, std::uint8_t bearer_id) {
    Packet packet{next_packet_id_++, transmit_direction_, bearer_id,
                  next_sequence_++, std::move(payload)};
    ++stats_.submitted;
    channel_.transmit(std::move(packet));
}

void StackEndpoint::receive(const Packet& packet) {
    ++stats_.received;
    if (receive_callback_) receive_callback_(packet);
}

} // namespace nr_l2

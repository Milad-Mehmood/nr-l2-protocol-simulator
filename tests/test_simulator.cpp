#include "nr_l2/channel.hpp"
#include "nr_l2/event_scheduler.hpp"
#include "nr_l2/stack.hpp"

#include <cassert>
#include <iostream>
#include <vector>

void scheduler_preserves_time_and_order() {
    nr_l2::EventScheduler scheduler;
    std::vector<int> order;
    scheduler.schedule(10, [&] { order.push_back(1); });
    scheduler.schedule(5, [&] { order.push_back(2); });
    scheduler.schedule(5, [&] { order.push_back(3); });
    assert(scheduler.run_until_idle() == 3);
    assert((order == std::vector<int>{2, 3, 1}));
    assert(scheduler.now() == 10);
}

void channel_delivers_after_delay() {
    nr_l2::EventScheduler scheduler;
    nr_l2::ImpairedChannel channel(scheduler, {.one_way_delay = 7, .seed = 9});
    nr_l2::StackEndpoint ue(1, nr_l2::Direction::Uplink, channel);
    nr_l2::StackEndpoint gnb(2, nr_l2::Direction::Downlink, channel);
    std::vector<nr_l2::Packet> received;
    channel.set_uplink_receiver([&gnb](const auto& packet) { gnb.receive(packet); });
    channel.set_downlink_receiver([&ue](const auto& packet) { ue.receive(packet); });
    gnb.set_receive_callback([&received](const auto& packet) { received.push_back(packet); });
    ue.submit({1, 2, 3});
    assert(received.empty());
    scheduler.run_until(6);
    assert(received.empty());
    scheduler.run_until(7);
    assert(received.size() == 1);
    assert(received.front().payload == std::vector<std::uint8_t>({1, 2, 3}));
}

void loss_is_deterministic() {
    nr_l2::EventScheduler scheduler;
    nr_l2::ImpairedChannel channel(scheduler, {.loss_probability = 1.0, .seed = 1});
    nr_l2::StackEndpoint ue(1, nr_l2::Direction::Uplink, channel);
    nr_l2::StackEndpoint gnb(2, nr_l2::Direction::Downlink, channel);
    channel.set_uplink_receiver([&gnb](const auto& packet) { gnb.receive(packet); });
    ue.submit({4});
    scheduler.run_until_idle();
    assert(channel.stats().dropped == 1);
    assert(gnb.stats().received == 0);
}

int main() {
    scheduler_preserves_time_and_order();
    channel_delivers_after_delay();
    loss_is_deterministic();
    std::cout << "All simulator tests passed\n";
}

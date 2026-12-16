#include "nr_l2/stack.hpp"

#include <iostream>

int main() {
    nr_l2::EventScheduler scheduler;
    nr_l2::ImpairedChannel channel(scheduler, {.one_way_delay = 3, .loss_probability = 0.1,
                                               .duplicate_probability = 0.05, .seed = 42});
    nr_l2::StackEndpoint ue(1, nr_l2::Direction::Uplink, channel);
    nr_l2::StackEndpoint gnb(2, nr_l2::Direction::Downlink, channel);

    channel.set_uplink_receiver([&ue](const nr_l2::Packet& packet) { ue.receive(packet); });
    channel.set_downlink_receiver([&gnb](const nr_l2::Packet& packet) { gnb.receive(packet); });
    ue.set_receive_callback([&ue](const nr_l2::Packet& packet) {
        std::cout << "Endpoint " << static_cast<int>(ue.endpoint_id())
                  << " (UE) received packet " << packet.id << " at sequence "
                  << packet.sequence_number << "\n";
    });
    
    gnb.set_receive_callback([&gnb](const nr_l2::Packet& packet) {
        std::cout << "Endpoint " << static_cast<int>(gnb.endpoint_id())
                  << " (gNB) received packet " << packet.id << " at sequence "
                  << packet.sequence_number << "\n";
    });

    for (int i = 0; i < 10; ++i) ue.submit({static_cast<std::uint8_t>(i)});
    for (int i = 0; i < 3; ++i) gnb.submit({static_cast<std::uint8_t>(100 + i)});
    scheduler.run_until_idle();

    const auto& stats = channel.stats();
    std::cout << "transmitted=" << stats.transmitted << " dropped=" << stats.dropped
              << " delivered=" << stats.delivered << " duplicated=" << stats.duplicated << "\n";
}

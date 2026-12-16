#pragma once

#include <cstdint>
#include <functional>
#include <queue>
#include <vector>

namespace nr_l2 {

using SimTime = std::uint64_t;

class EventScheduler {
public:
    using EventId = std::uint64_t;
    using Callback = std::function<void()>;

    EventId schedule(SimTime at, Callback callback);
    bool run_next();
    std::size_t run_until_idle();
    std::size_t run_until(SimTime limit);
    void clear();
    [[nodiscard]] SimTime now() const noexcept { return now_; }
    [[nodiscard]] std::size_t pending() const noexcept { return events_.size(); }

private:
    struct Event {
        SimTime at;
        EventId id;
        Callback callback;
        bool operator>(const Event& other) const noexcept {
            return at > other.at || (at == other.at && id > other.id);
        }
    };

    SimTime now_{0};
    EventId next_id_{0};
    std::priority_queue<Event, std::vector<Event>, std::greater<>> events_;
};

} // namespace nr_l2

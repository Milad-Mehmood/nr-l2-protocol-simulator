#include "nr_l2/event_scheduler.hpp"

#include <stdexcept>

namespace nr_l2 {

EventScheduler::EventId EventScheduler::schedule(SimTime at, Callback callback) {
    if (!callback) {
        throw std::invalid_argument("scheduled callback must not be empty");
    }
    if (at < now_) {
        throw std::invalid_argument("cannot schedule an event in the past");
    }
    const auto id = next_id_++;
    events_.push(Event{at, id, std::move(callback)});
    return id;
}

bool EventScheduler::run_next() {
    if (events_.empty()) return false;
    Event event = std::move(const_cast<Event&>(events_.top()));
    events_.pop();
    now_ = event.at;
    event.callback();
    return true;
}

std::size_t EventScheduler::run_until_idle() {
    std::size_t count = 0;
    while (run_next()) ++count;
    return count;
}

std::size_t EventScheduler::run_until(SimTime limit) {
    std::size_t count = 0;
    while (!events_.empty() && events_.top().at <= limit) {
        run_next();
        ++count;
    }
    now_ = limit;
    return count;
}

void EventScheduler::clear() {
    events_ = {};
}

} // namespace nr_l2

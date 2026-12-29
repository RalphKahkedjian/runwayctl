#include <runwayctl/tower.hpp>

namespace runwayctl
{
  void Tower::request(Flight flight)
  {
    flight.requestTick = now_;
    flight.sequence = nextSequence_++;
    queues_[static_cast<int>(flight.priority)].push_back(flight);
  }

  std::vector<Event> Tower::tick()
  {
    std::vector<Event> events;
    ++now_;
    runway_.tick();

    if (runway_.isFree()) {
      for (auto& queue: queues_) {
        if (!queue.empty()) {
          Flight next = queue.front();
          queue.pop_front();
          runway_.assign(next);

          events.push_back(Event{now_, next.callSign, next.requestType == RequestType::Landing ? EventKind::StartLanding : EventKind::StartTakeOff});
          break; 
        }
      }
    }

    return events;
  }

  int Tower::now() const
  {
    return now_;
  }

  const Runway& Tower::runway() const
  {
    return runway_;
  }

  std::size_t Tower::waiting() const
  {
    return queues_[0].size() + queues_[1].size() + queues_[2].size();
  }

} // namespace runwayctl

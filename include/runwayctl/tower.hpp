#pragma once

#include <runwayctl/flight.hpp>
#include <runwayctl/runway.hpp>
#include <runwayctl/event.hpp>

#include <deque>
#include <array>
#include <vector>

namespace runwayctl
{
  class Tower
  {
    private:
      int now_ = 0;
      int nextSequence_ = 0;
      Runway runway_;
      std::array<std::deque<Flight>, 3> queues_;

    public:
      void request(Flight flight);
      std::vector<Event> tick();
      int now() const;
      std::size_t waiting() const;
      const Runway& runway() const;
  };
} // namespace runwayctl
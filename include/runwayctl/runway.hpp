#pragma once

#include <runwayctl/flight.hpp>

namespace runwayctl
{
  enum class RunwayState
  {
    Free,
    Landing,
    TakingOff,
    Clearing
  };

  class Runway
  {
    private:
      RunwayState state_ = RunwayState::Free;
      Flight flight_;
      int ticksLeft_ = 0;

    public:
      void assign(const Flight& flight);
      void tick();
      RunwayState state() const;
      bool isFree() const;
      const Flight* currentFlight() const;
      int ticksLeft() const;
  };
} // namespace runwayct;

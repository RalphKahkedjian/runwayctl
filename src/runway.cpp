#include <runwayctl/runway.hpp>
#include <stdexcept>

namespace
{
  constexpr int kLandingTicks = 3;
  constexpr int kTakeoffTicks = 2;
  constexpr int kClearingTicks = 1;
}

namespace runwayctl 
{
void Runway::assign(const Flight& flight)
{
  if (state_ != RunwayState::Free) {
    throw std::logic_error("Runway is not free.");
  }

  flight_ = flight;

  if (flight.requestType == RequestType::Landing) {
    state_ = RunwayState::Landing;
    ticksLeft_ = kLandingTicks;
  }
  else {
    state_ = RunwayState::TakingOff;
    ticksLeft_ = kTakeoffTicks;
  }
}

void Runway::tick() {
  switch(state_) {
    case RunwayState::Landing:
    case RunwayState::TakingOff:
      --ticksLeft_;
      if (ticksLeft_ == 0) {
        state_ = RunwayState::Clearing;
        ticksLeft_ = kClearingTicks;
      }
      break;
    case RunwayState::Clearing:
      --ticksLeft_;
      if (ticksLeft_ == 0) {
        state_ = RunwayState::Free;
      }
      break;
    case RunwayState::Free:
      break;
  }
}
      
RunwayState Runway::state() const
{
  return state_;
}
      
bool Runway::isFree() const {
  return state_ == RunwayState::Free;
}
      
const Flight* Runway::currentFlight() const
{
  if (state_ == RunwayState::Free) {
    return nullptr;
  }

  return &flight_;
}
      
int Runway::ticksLeft() const 
{
  return ticksLeft_;
}
} // namespace runwayctl
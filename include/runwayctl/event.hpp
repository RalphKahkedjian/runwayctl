#pragma once

#include <string>

namespace runwayctl
{
  enum class EventKind
  {
    StartLanding,
    StartTakeOff
  };

  struct Event 
  {
    int tick;
    std::string callSign;
    EventKind kind;
  };
} // namespace runwayctl
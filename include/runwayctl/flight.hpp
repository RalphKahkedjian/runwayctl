#pragma once

#include <string>

namespace runwayctl
{
  enum class RequestType
  {
    Landing,
    Takeoff
  };

  enum class Priority
  {
    Emergency,
    LowFuel,
    Normal
  };

  struct Flight
  {
    std::string callSign;
    RequestType requestType;
    Priority priority;
    int requestTick = 0;
    int sequence = 0;
  };
} // namespace runwayctl
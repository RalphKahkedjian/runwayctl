#include <runwayctl/tower.hpp>

#include <iostream>
#include <string>

namespace {

runwayctl::Flight makeFlight(const std::string& callSign, runwayctl::RequestType type,
                             runwayctl::Priority priority) {
  runwayctl::Flight flight;
  flight.callSign = callSign;
  flight.requestType = type;
  flight.priority = priority;
  return flight;
}

const char* describe(runwayctl::EventKind kind) {
  return kind == runwayctl::EventKind::StartLanding ? "starts landing" : "starts take-off";
}

}  // namespace

int main() {
  using namespace runwayctl;

  constexpr int kTicks = 15;
  Tower tower;

  tower.request(makeFlight("MEA215", RequestType::Landing, Priority::Normal));
  tower.request(makeFlight("TK826", RequestType::Takeoff, Priority::Normal));

  for (int i = 0; i < kTicks; ++i) {
    if (tower.now() == 2) {
      tower.request(makeFlight("RJ110", RequestType::Landing, Priority::Emergency));
      std::cout << "tick 2: RJ110 requests an emergency landing\n";
    }

    for (const Event& event : tower.tick()) {
      std::cout << "tick " << event.tick << ": " << event.callSign << ' ' << describe(event.kind)
                << '\n';
    }
  }

  std::cout << "after " << tower.now() << " ticks, " << tower.waiting() << " planes are waiting\n";
  return 0;
}
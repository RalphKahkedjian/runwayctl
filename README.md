# RunwayCtl

A small C++14 simulation of an airport control tower for one runway. Planes ask to land or take off, and the tower decides, tick by tick, who uses the runway next. Emergencies go first.

Built for fun and practice: a state machine, a bucket priority queue, GoogleTest with CTest, and a Jenkins pipeline.

```text
$ ./build/app/runwayctl
tick 1: MEA215 starts landing
tick 2: RJ110 requests an emergency landing
tick 5: RJ110 starts landing
tick 9: TK826 starts take-off
after 15 ticks, 0 planes are waiting
```

TK826 asked before RJ110, but RJ110 is an emergency, so it gets the runway first.

## How it works

```text
   Flight      plain data: callsign, landing or take-off, priority, when it asked
     │  tower.request(flight)
     ▼
   Tower       owns the clock and the waiting planes, decides who goes next
     │  runway.assign(flight)
     ▼
   Runway      state machine: Free → Landing / TakingOff → Clearing → Free
```

Time is simulated: nothing happens until `tick()` is called, and each call is one step. This makes every rule exact and instant to test.

### The runway (a state machine)

| From | Event | To | Duration |
| --- | --- | --- | --- |
| Free | a landing plane is assigned | Landing | 3 ticks |
| Free | a take-off plane is assigned | TakingOff | 2 ticks |
| Landing / TakingOff | its ticks run out | Clearing | 1 tick |
| Clearing | its tick runs out | Free | |
| anything but Free | another plane is assigned | error | throws `std::logic_error` |

### The tower (a bucket priority queue)

Each tick, the tower advances its clock, advances the runway, and if the runway is free, sends the next plane.

"Next" means the most urgent priority first (Emergency, then LowFuel, then Normal), and the earliest request within the same priority. There are only three priority levels, so the waiting planes are kept in **one FIFO queue per priority**:

```text
queues_[0]  Emergency   [ RJ110 ]
queues_[1]  LowFuel     [ ]
queues_[2]  Normal      [ TK826 ]
```

- `request()` stamps the flight with the current tick and a sequence number, then pushes it to the back of its priority's queue: **O(1)**.
- Choosing the next plane takes the front of the first non-empty queue: **O(1)**.

No sorting is needed, because each queue holds one priority only and planes join at the back, so every front is the oldest request of its level. A `std::priority_queue` would cost O(log n) per operation for the same result.

`Tower::tick()` returns the events of that tick instead of printing them, so tests check the events directly and only `main.cpp` prints.

## Build and test

Requirements: CMake 3.22+, a C++14 compiler, Ninja (optional) and Git. GoogleTest is downloaded with FetchContent.

```bash
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/app/runwayctl
```

## Tests

GoogleTest, registered with CTest through `gtest_discover_tests`:

| Test | Checks |
| --- | --- |
| `Flight.HasDefaultTicks` | a new flight starts with tick 0 and sequence 0 |
| `Runway.LandingTakesThreePlusOne` | a landing lasts 3 ticks, then Clearing for 1, then Free |
| `Runway.AssignWhileBusyThrows` | assigning a second plane throws, and the first plane stays |

## Continuous integration with Jenkins

The `Jenkinsfile` defines a declarative pipeline with three stages, Configure, Build and Test. CTest writes its results as JUnit XML (`--output-junit`), and the pipeline publishes them, so Jenkins shows each test by name and keeps a history of results.

To run it locally, `ci/jenkins.Dockerfile` builds a Jenkins image with g++, CMake, Ninja and Git:

```bash
docker build -t jenkins-cpp -f ci/jenkins.Dockerfile ci
docker run -d --name jenkins -p 8080:8080 -v jenkins_home:/var/jenkins_home jenkins-cpp
```

Then open http://localhost:8080, create a Pipeline job that reads the `Jenkinsfile` from this repository (branch `main`), and click Build Now.

## Project structure

```text
runwayctl/
├── CMakeLists.txt          C++14, enable_testing(), subdirectories
├── Jenkinsfile             CI pipeline: configure, build, test, JUnit report
├── ci/jenkins.Dockerfile   Jenkins image with the C++ tools
├── include/runwayctl/      flight.hpp, event.hpp, runway.hpp, tower.hpp
├── src/                    runway.cpp, tower.cpp (library runwayctl::core)
├── app/                    main.cpp (the simulation)
└── tests/                  GoogleTest tests
```

## Notes

- C++14 only: no `std::optional`, so the runway's current plane is a pointer (`nullptr` when free).
- Not implemented: raising the priority of a plane that has waited too long. With the bucket queue this would mean moving it from the Normal queue to the LowFuel queue, at the position found by binary search (`std::lower_bound`) on its request time.

## License

MIT

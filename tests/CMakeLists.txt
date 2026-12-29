include(FetchContent)

FetchContent_Declare(googletest
  GIT_REPOSITORY  https://github.com/google/googletest
  GIT_TAG         v1.18.0
  GIT_SHALLOW     TRUE
)

FetchContent_MakeAvailable(googletest)

add_executable(runwayctl_tests test_flight.cpp test_runway.cpp)

target_link_libraries(runwayctl_tests PRIVATE runwayctl::core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(runwayctl_tests)
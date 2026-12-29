add_library(runwayctl_core STATIC flight.cpp runway.cpp)

add_library(runwayctl::core ALIAS runwayctl_core)

target_include_directories(runwayctl_core PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_compile_features(runwayctl_core PUBLIC cxx_std_14)
target_compile_options(runwayctl_core PRIVATE -Wall -Wextra -Wpedantic)
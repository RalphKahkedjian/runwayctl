add_executable(runwayctl main.cpp)

target_link_libraries(runwayctl PRIVATE runwayctl::core)
target_compile_options(runwayctl PRIVATE -Wall -Wextra -Wpedantic)
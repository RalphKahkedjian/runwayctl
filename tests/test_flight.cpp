#include <gtest/gtest.h>

#include <runwayctl/flight.hpp>

TEST(Flight, HasDefaultTicks)
{
  runwayctl::Flight flight;
  EXPECT_EQ(flight.requestTick, 0);
  EXPECT_EQ(flight.sequence, 0);
}
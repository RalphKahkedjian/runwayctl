#include <gtest/gtest.h>

#include <runwayctl/runway.hpp>
#include <runwayctl/flight.hpp>

#include <stdexcept>

using namespace runwayctl;

TEST(Runway, LandingTakesThreePlusOne)
{
  runwayctl::Runway runway;
  runwayctl::Flight f;
  
  f.callSign = "MEA215";
  f.requestType = RequestType::Landing;

  runway.assign(f);

  EXPECT_EQ(runway.state(), RunwayState::Landing);
  EXPECT_EQ(runway.ticksLeft(), 3);
  ASSERT_NE(runway.currentFlight(), nullptr);
  EXPECT_EQ(runway.currentFlight()->callSign, "MEA215");

  runway.tick();
  runway.tick();
  runway.tick();

  EXPECT_EQ(runway.state(), RunwayState::Clearing);

  runway.tick();
  EXPECT_TRUE(runway.isFree());
  EXPECT_EQ(runway.currentFlight(), nullptr);
}

TEST(Runway, AssignWhileBusyThrows)
{
  runwayctl::Runway runway;

  runwayctl::Flight f1;
  runwayctl::Flight f2;

  f1.callSign = "MEA215";
  f2.callSign = "TK826";

  f1.requestType = RequestType::Landing;
  f2.requestType = RequestType::Takeoff;

  runway.assign(f1);

  EXPECT_THROW(runway.assign(f2), std::logic_error);
  ASSERT_NE(runway.currentFlight(), nullptr);
  EXPECT_EQ(runway.currentFlight()->callSign, "MEA215");
}
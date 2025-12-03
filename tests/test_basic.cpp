#include <gtest/gtest.h>

#include "Car.h"
#include "Driver.h"
#include "Race.h"
#include "Strategy.h"
#include "Track.h"

namespace {
Track testTrack() {
    return Track{ "TestTrack", 90.0, 0.8, 0.6, 0.4, 0.7 };
}
}

TEST(CarTest, CompositePerformance) {
    Car car("TEST", 0.8, 0.7, 0.6);
    const double score = car.compositePerformanceScore();
    EXPECT_GT(score, 0.0);
    EXPECT_LE(score, 1.0);
}

TEST(RaceTest, SimulateWeekendProducesOrder) {
    Race race(testTrack(), 6, 12345);

    Strategy strategy({3}, {Tyre::Compound::Medium});
    race.addParticipant(Car("CAR-A", 0.9, 0.85, 0.8), Driver("Driver A", 0.88), strategy,
                        SimpleTyre(Tyre::Compound::Soft, 0.012));
    race.addParticipant(Car("CAR-B", 0.85, 0.80, 0.78), Driver("Driver B", 0.83), strategy,
                        SimpleTyre(Tyre::Compound::Soft, 0.012));

    race.simulateWeekend();

    const auto& practiceBoard = race.timingBoard(Race::Session::Practice);
    const auto& qualifyingBoard = race.timingBoard(Race::Session::Qualifying);
    const auto& raceBoard = race.timingBoard(Race::Session::Race);

    EXPECT_EQ(practiceBoard.order().size(), 2);
    EXPECT_EQ(qualifyingBoard.order().size(), 2);
    ASSERT_EQ(raceBoard.order().size(), 2);

    EXPECT_GT(practiceBoard.sessionBestLap(), 0.0);
    EXPECT_GT(qualifyingBoard.sessionBestLap(), 0.0);
    EXPECT_GT(raceBoard.sessionBestLap(), 0.0);

    EXPECT_NE(raceBoard.totalTimeFor(0), raceBoard.totalTimeFor(1));
}

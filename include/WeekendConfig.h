#pragma once

#include <filesystem>
#include <vector>

#include "Car.h"
#include "Driver.h"
#include "Strategy.h"
#include "Track.h"
#include "Tyre.h"

struct ParticipantSpec {
    Car car;
    Driver driver;
    Strategy strategy;
    SimpleTyre startingTyre;
};

struct WeekendSetup {
    Track track;
    int totalRaceLaps;
    std::vector<ParticipantSpec> participants;
};

WeekendSetup loadWeekendConfig(const std::filesystem::path& path);

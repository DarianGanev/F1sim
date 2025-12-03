#pragma once

#include <array>

#include "Tyre.h"

struct Lap {
    int raceId;
    int lapNumber;
    int carId;
    double lapTimeSec;
    std::array<double, 3> sectorTimesSec{};
    Tyre::Compound tyreCompoundAtStart;
    double fuelLoadAtStartKg;
    bool pitStopOccurred;
};

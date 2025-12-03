#pragma once

#include "Tyre.h"

struct PitStop {
    enum class Reason { Scheduled, TyreWear, Damage, Penalty };

    int raceId;
    int lapNumber;
    int carId;
    double durationSec;
    Tyre::Compound tyreIn;
    Tyre::Compound tyreOut;
    Reason reason;
    bool forced;
};

#pragma once

#include <string>

struct Track {
    std::string name;
    double baseLapTimeSec;
    double straightFactor;
    double highCornerFactor;
    double lowCornerFactor;
    double tyreStressFactor;
};

#include "Tyre.h"

#include <string_view>

namespace {
constexpr double clamp(double value, double min, double max) {
    return value < min ? min : (value > max ? max : value);
}

constexpr double baseTemperature(Tyre::Compound compound) {
    using Compound = Tyre::Compound;
    switch (compound) {
    case Compound::Soft:
        return 95.0;
    case Compound::Medium:
        return 90.0;
    case Compound::Hard:
        return 85.0;
    case Compound::Intermediate:
        return 80.0;
    case Compound::Wet:
        return 75.0;
    }
    return 90.0;
}
}

std::string Tyre::compoundToString(Tyre::Compound c) {
    using Compound = Tyre::Compound;
    switch (c) {
    case Compound::Soft:
        return "Soft";
    case Compound::Medium:
        return "Medium";
    case Compound::Hard:
        return "Hard";
    case Compound::Intermediate:
        return "Intermediate";
    case Compound::Wet:
        return "Wet";
    }
    return "Unknown";
}

SimpleTyre::SimpleTyre(Tyre::Compound compound, double degradationPerLap)
    : compound_(compound)
    , degradationPerLap_(std::max(0.0, degradationPerLap))
    , wear_(0.0)
    , temperature_(baseTemperature(compound))
{
}

Tyre::Compound SimpleTyre::compound() const noexcept { return compound_; }

double SimpleTyre::wear() const noexcept { return wear_; }

double SimpleTyre::temperature() const noexcept { return temperature_; }

void SimpleTyre::onLap(double trackStressFactor, double aggressionFactor) {
    const double stress = std::max(0.0, trackStressFactor);
    const double aggression = clamp(aggressionFactor, 0.0, 2.0);

    wear_ = clamp(wear_ + degradationPerLap_ * (1.0 + stress) * (1.0 + aggression * 0.25), 0.0, 1.0);
    temperature_ = clamp(temperature_ + 5.0 * aggression - 3.0 * wear_, 60.0, 130.0);
}

double SimpleTyre::gripModifier() const noexcept {
    const double wearPenalty = wear_ * 0.15;
    const double tempPenalty = std::abs(temperature_ - baseTemperature(compound_)) * 0.0025;
    return 1.0 - wearPenalty - tempPenalty;
}

double SimpleTyre::degradationPerLap() const noexcept {
    return degradationPerLap_;
}

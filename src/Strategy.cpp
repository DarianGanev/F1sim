#include "Strategy.h"

Strategy::Strategy(std::vector<int> plannedPitLaps, std::vector<Tyre::Compound> plannedCompounds,
                   PaceMode paceMode, bool reactToSafetyCar)
    : plannedPitLaps_(std::move(plannedPitLaps))
    , plannedCompounds_(std::move(plannedCompounds))
    , paceMode_(paceMode)
    , reactToSafetyCar_(reactToSafetyCar)
{
}

const std::vector<int>& Strategy::plannedPitLaps() const noexcept {
    return plannedPitLaps_;
}

const std::vector<Tyre::Compound>& Strategy::plannedCompounds() const noexcept {
    return plannedCompounds_;
}

Strategy::PaceMode Strategy::paceMode() const noexcept {
    return paceMode_;
}

bool Strategy::reactToSafetyCar() const noexcept {
    return reactToSafetyCar_;
}

#pragma once

#include <vector>

#include "Tyre.h"

class Strategy {
public:
    enum class PaceMode { Normal, Aggressive, Conservation };

    Strategy(std::vector<int> plannedPitLaps, std::vector<Tyre::Compound> plannedCompounds,
             PaceMode paceMode = PaceMode::Normal, bool reactToSafetyCar = true);

    const std::vector<int>& plannedPitLaps() const noexcept;
    const std::vector<Tyre::Compound>& plannedCompounds() const noexcept;
    PaceMode paceMode() const noexcept;
    bool reactToSafetyCar() const noexcept;

private:
    std::vector<int> plannedPitLaps_;
    std::vector<Tyre::Compound> plannedCompounds_;
    PaceMode paceMode_;
    bool reactToSafetyCar_;
};

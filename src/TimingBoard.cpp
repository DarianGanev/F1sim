#include "TimingBoard.h"

#include <algorithm>

TimingBoard::TimingBoard(Mode mode)
    : mode_(mode) {}

void TimingBoard::recordLap(int carId, double lapTimeSec) {
    lapTimes_[carId].push_back(lapTimeSec);
    sessionBestLap_ = std::min(sessionBestLap_, lapTimeSec);
    recomputeOrder();
}

void TimingBoard::recordPitStop(int carId, double durationSec) {
    pitTimeAccumulated_[carId] += durationSec;
    recomputeOrder();
}

void TimingBoard::clear() {
    lapTimes_.clear();
    pitTimeAccumulated_.clear();
    order_.clear();
    sessionBestLap_ = std::numeric_limits<double>::infinity();
}

const std::vector<int>& TimingBoard::order() const noexcept {
    return order_;
}

double TimingBoard::totalTimeFor(int carId) const {
    auto lapsIt = lapTimes_.find(carId);
    if (lapsIt == lapTimes_.end()) {
        return 0.0;
    }

    double total = 0.0;
    for (double lap : lapsIt->second) {
        total += lap;
    }

    auto pitIt = pitTimeAccumulated_.find(carId);
    if (pitIt != pitTimeAccumulated_.end()) {
        total += pitIt->second;
    }
    return total;
}

double TimingBoard::bestLapFor(int carId) const {
    auto lapsIt = lapTimes_.find(carId);
    if (lapsIt == lapTimes_.end() || lapsIt->second.empty()) {
        return 0.0;
    }
    return *std::min_element(lapsIt->second.begin(), lapsIt->second.end());
}

double TimingBoard::sessionBestLap() const {
    if (sessionBestLap_ == std::numeric_limits<double>::infinity()) {
        return 0.0;
    }
    return sessionBestLap_;
}

void TimingBoard::recomputeOrder() {
    order_.clear();
    order_.reserve(lapTimes_.size());

    for (const auto& [carId, _] : lapTimes_) {
        order_.push_back(carId);
    }

    std::sort(order_.begin(), order_.end(), [this](int lhs, int rhs) {
        if (mode_ == Mode::BestLap) {
            const double lhsBest = bestLapFor(lhs);
            const double rhsBest = bestLapFor(rhs);

            if (lhsBest == 0.0 && rhsBest == 0.0) {
                return lhs < rhs;
            }
            if (lhsBest == 0.0) {
                return false;
            }
            if (rhsBest == 0.0) {
                return true;
            }
            if (lhsBest == rhsBest) {
                return lhs < rhs;
            }
            return lhsBest < rhsBest;
        }

        const double lhsTotal = totalTimeFor(lhs);
        const double rhsTotal = totalTimeFor(rhs);
        if (lhsTotal == rhsTotal) {
            return lhs < rhs;
        }
        return lhsTotal < rhsTotal;
    });
}

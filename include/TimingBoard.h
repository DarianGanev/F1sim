#pragma once

#include <limits>
#include <unordered_map>
#include <vector>

class TimingBoard {
public:
    enum class Mode { TotalTime, BestLap };

    explicit TimingBoard(Mode mode = Mode::TotalTime);

    void recordLap(int carId, double lapTimeSec);
    void recordPitStop(int carId, double durationSec);
    void clear();

    const std::vector<int>& order() const noexcept;
    double totalTimeFor(int carId) const;
    double bestLapFor(int carId) const;
    double sessionBestLap() const;

private:
    void recomputeOrder();

    Mode mode_;
    std::unordered_map<int, std::vector<double>> lapTimes_;
    std::unordered_map<int, double> pitTimeAccumulated_;
    std::vector<int> order_;
    double sessionBestLap_{std::numeric_limits<double>::infinity()};
};

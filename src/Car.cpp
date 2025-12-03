#include "Car.h"

#include <algorithm>

namespace {
constexpr double clamp(double value, double min, double max) {
    return value < min ? min : (value > max ? max : value);
}
}

Car::Car(std::string id, double straightPerformance, double highCornerPerformance,
         double lowCornerPerformance)
    : id_(std::move(id))
    , straightPerformance_(clamp(straightPerformance, 0.0, 1.0))
    , highCornerPerformance_(clamp(highCornerPerformance, 0.0, 1.0))
    , lowCornerPerformance_(clamp(lowCornerPerformance, 0.0, 1.0))
{
}

const std::string& Car::id() const noexcept { return id_; }

double Car::straightPerformance() const noexcept { return straightPerformance_; }

double Car::highCornerPerformance() const noexcept { return highCornerPerformance_; }

double Car::lowCornerPerformance() const noexcept { return lowCornerPerformance_; }

double Car::compositePerformanceScore() const noexcept {
    constexpr double kStraightWeight = 0.4;
    constexpr double kHighCornerWeight = 0.35;
    constexpr double kLowCornerWeight = 0.25;

    return straightPerformance_ * kStraightWeight +
           highCornerPerformance_ * kHighCornerWeight +
           lowCornerPerformance_ * kLowCornerWeight;
}

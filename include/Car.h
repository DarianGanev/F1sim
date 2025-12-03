#pragma once

#include <string>

class Car {
public:
    Car(std::string id, double straightPerformance, double highCornerPerformance,
        double lowCornerPerformance);

    const std::string& id() const noexcept;
    double straightPerformance() const noexcept;
    double highCornerPerformance() const noexcept;
    double lowCornerPerformance() const noexcept;

    double compositePerformanceScore() const noexcept;

private:
    std::string id_;
    double straightPerformance_{};
    double highCornerPerformance_{};
    double lowCornerPerformance_{};
};

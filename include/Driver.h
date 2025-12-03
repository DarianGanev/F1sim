#pragma once

#include <string>

class Driver {
public:
    Driver(std::string name, double skillRating, std::string favoriteTrack = "");

    const std::string& name() const noexcept;
    double skillRating() const noexcept;
    const std::string& favoriteTrack() const noexcept;

private:
    std::string name_;
    double skillRating_{}; // 0.0 .. 1.0
    std::string favoriteTrack_;
};

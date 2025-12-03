#include "Driver.h"

#include <algorithm>

namespace {
constexpr double clamp(double value, double min, double max) {
    return value < min ? min : (value > max ? max : value);
}
}

Driver::Driver(std::string name, double skillRating, std::string favoriteTrack)
    : name_(std::move(name))
    , skillRating_(clamp(skillRating, 0.0, 1.0))
    , favoriteTrack_(std::move(favoriteTrack))
{
}

const std::string& Driver::name() const noexcept { return name_; }

double Driver::skillRating() const noexcept { return skillRating_; }

const std::string& Driver::favoriteTrack() const noexcept { return favoriteTrack_; }

#include "Race.h"

#include <algorithm>
#include <chrono>
#include <numeric>
#include <cmath>

namespace {
constexpr double clamp(double value, double min, double max) {
    return value < min ? min : (value > max ? max : value);
}

double weatherPenaltyMultiplier(const std::string& weather) {
    if (weather == "LightRain") {
        return 1.015;
    }
    if (weather == "HeavyRain") {
        return 1.035;
    }
    return 1.0;
}

double aggressionFor(Strategy::PaceMode paceMode) {
    switch (paceMode) {
    case Strategy::PaceMode::Normal:
        return 1.0;
    case Strategy::PaceMode::Aggressive:
        return 1.2;
    case Strategy::PaceMode::Conservation:
        return 0.85;
    }
    return 1.0;
}
}

Race::Race(Track track, int totalLaps, unsigned int seed)
    : track_(std::move(track))
    , totalLaps_(std::max(1, totalLaps))
    , seed_(seed)
    , sessionBoards_{
          TimingBoard(TimingBoard::Mode::BestLap),
          TimingBoard(TimingBoard::Mode::BestLap),
          TimingBoard(TimingBoard::Mode::TotalTime)}
{}

int Race::addParticipant(Car car, Driver driver, Strategy strategy, SimpleTyre tyre) {
    const int id = static_cast<int>(participants_.size());
    participants_.push_back(Participant{ id, std::move(car), std::move(driver), std::move(strategy), std::move(tyre) });
    return id;
}

void Race::runPractice() {
    auto& practiceBoard = board(Session::Practice);
    auto& practiceLaps = lapLog(Session::Practice);
    pitLog(Session::Practice).clear();
    practiceBoard.clear();
    practiceLaps.clear();
    std::mt19937 rng(seed_ + 1);
    for (auto& participant : participants_) {
        for (int lap = 0; lap < std::max(3, totalLaps_ / 5); ++lap) {
            const double aggression = aggressionFor(participant.strategy.paceMode());
            const double lapTime = computeLapTime(participant, aggression, rng);
            practiceBoard.recordLap(participant.id, lapTime);
            Lap record{ 0,
                         lap + 1,
                         participant.id,
                         lapTime,
                         generateSectorTimes(lapTime, rng),
                         participant.tyre.compound(),
                         0.0,
                         false };
            practiceLaps.push_back(record);
        }
    }
}

void Race::runQualifying() {
    auto& qualifyingBoard = board(Session::Qualifying);
    auto& qualifyingLaps = lapLog(Session::Qualifying);
    qualifyingBoard.clear();
    qualifyingLaps.clear();
    pitLog(Session::Qualifying).clear();
    std::mt19937 rng(seed_ + 2);
    const int runsPerParticipant = 2;
    for (auto& participant : participants_) {
    const double aggression = aggressionFor(Strategy::PaceMode::Aggressive);
        double best = std::numeric_limits<double>::infinity();
        for (int attempt = 0; attempt < runsPerParticipant; ++attempt) {
            const double lapTime = computeLapTime(participant, aggression, rng);
            Lap record{ 0,
                         attempt + 1,
                         participant.id,
                         lapTime,
                         generateSectorTimes(lapTime, rng),
                         participant.tyre.compound(),
                         0.0,
                         false };
            qualifyingLaps.push_back(record);
            best = std::min(best, lapTime);
        }
        qualifyingBoard.recordLap(participant.id, best);
    }
}

void Race::runRace() {
    auto& raceBoard = board(Session::Race);
    auto& raceLaps = lapLog(Session::Race);
    raceBoard.clear();
    raceLaps.clear();
    pitLog(Session::Race).clear();
    std::mt19937 rng(seed_ + 3);
    for (auto& participant : participants_) {
        const double baseDeg = participant.tyre.degradationPerLap();
        participant.tyre = SimpleTyre(participant.tyre.compound(), baseDeg);
        participant.nextPlannedPitIndex = 0;
    }

    for (int lap = 1; lap <= totalLaps_; ++lap) {
        for (auto& participant : participants_) {
            const double aggression = aggressionFor(participant.strategy.paceMode());
            const double lapTime = computeLapTime(participant, aggression, rng);
            raceBoard.recordLap(participant.id, lapTime);

            Lap record{ 0,
                         lap,
                         participant.id,
                         lapTime,
                         generateSectorTimes(lapTime, rng),
                         participant.tyre.compound(),
                         (totalLaps_ - lap + 1) * 1.6,
                         false };

            participant.tyre.onLap(track_.tyreStressFactor, aggression);

            const auto& pitPlan = participant.strategy.plannedPitLaps();
            const auto& plannedCompounds = participant.strategy.plannedCompounds();

            bool pitOccurred = false;

            if (participant.nextPlannedPitIndex < pitPlan.size() &&
                pitPlan[participant.nextPlannedPitIndex] == lap) {
                Tyre::Compound nextCompound = participant.nextPlannedPitIndex < plannedCompounds.size()
                                                  ? plannedCompounds[participant.nextPlannedPitIndex]
                                                  : participant.tyre.compound();
                performPitStop(participant, Session::Race, lap, PitStop::Reason::Scheduled, nextCompound, false, rng);
                ++participant.nextPlannedPitIndex;
                pitOccurred = true;
            } else if (participant.tyre.wear() >= 0.65) {
                performPitStop(participant, Session::Race, lap, PitStop::Reason::TyreWear, Tyre::Compound::Hard, true, rng);
                while (participant.nextPlannedPitIndex < pitPlan.size() &&
                       pitPlan[participant.nextPlannedPitIndex] <= lap) {
                    ++participant.nextPlannedPitIndex;
                }
                pitOccurred = true;
            }

            record.pitStopOccurred = pitOccurred;
            raceLaps.push_back(record);
        }
    }
}

void Race::simulateWeekend() {
    runPractice();
    runQualifying();
    runRace();
}

const TimingBoard& Race::timingBoard(Session session) const {
    return board(session);
}

double Race::computeLapTime(const Participant& participant, double aggression, std::mt19937& rng) const {
    std::uniform_real_distribution<double> noise(-0.35, 0.35);
    constexpr double kStraightWeight = 0.30;
    constexpr double kHighCornerWeight = 0.25;
    constexpr double kLowCornerWeight = 0.15;
    constexpr double kSkillWeight = 0.25;
    constexpr double kTyrePenalty = 7.0;

    const double randomNoise = noise(rng);
    const double tyreWearPenalty = participant.tyre.wear() * kTyrePenalty;

    double lap = track_.baseLapTimeSec;
    lap -= participant.car.straightPerformance() * track_.straightFactor * kStraightWeight;
    lap -= participant.car.highCornerPerformance() * track_.highCornerFactor * kHighCornerWeight;
    lap -= participant.car.lowCornerPerformance() * track_.lowCornerFactor * kLowCornerWeight;
    lap -= participant.driver.skillRating() * kSkillWeight;
    lap -= (participant.tyre.gripModifier() - 1.0) * 2.0;
    if (participant.driver.favoriteTrack() == track_.name) {
        lap -= 0.25;
    }
    lap += tyreWearPenalty;
    lap += track_.tyreStressFactor * participant.tyre.wear() * 0.8;
    lap *= weatherPenaltyMultiplier("Dry");
    const double aggressionClamped = clamp(aggression, 0.7, 1.4);
    const double paceMultiplier = clamp(1.0 - (aggressionClamped - 1.0) * 0.18, 0.85, 1.15);
    lap *= paceMultiplier;
    lap += randomNoise;

    return std::max(10.0, lap);
}

double Race::defaultDegradation(Tyre::Compound compound) const {
    const double stress = track_.tyreStressFactor;
    switch (compound) {
    case Tyre::Compound::Soft:
        return 0.0125 + stress * 0.0025;
    case Tyre::Compound::Medium:
        return 0.010 + stress * 0.0020;
    case Tyre::Compound::Hard:
        return 0.008 + stress * 0.0018;
    case Tyre::Compound::Intermediate:
        return 0.011 + stress * 0.0022;
    case Tyre::Compound::Wet:
        return 0.012 + stress * 0.0024;
    }
    return 0.012;
}

SimpleTyre Race::makeTyre(Tyre::Compound compound) const {
    return SimpleTyre(compound, defaultDegradation(compound));
}

std::array<double, 3> Race::generateSectorTimes(double lapTime, std::mt19937& rng) const {
    std::uniform_real_distribution<double> delta(-0.15, 0.15);
    double sector1 = lapTime / 3.0 + delta(rng);
    double sector2 = lapTime / 3.0 + delta(rng);
    double sector3 = lapTime - sector1 - sector2;

    // Ensure sectors remain positive
    if (sector3 <= 0.0) {
        sector3 = std::max(0.5, lapTime - sector1 - sector2);
    }
    if (sector2 <= 0.0) {
        sector2 = 0.5;
        sector3 = lapTime - sector1 - sector2;
    }
    return { sector1, sector2, sector3 };
}

void Race::performPitStop(Participant& participant, Session session, int lapNumber, PitStop::Reason reason,
                          Tyre::Compound nextCompound, bool forced, std::mt19937& rng) {
    const Tyre::Compound previousCompound = participant.tyre.compound();
    std::uniform_real_distribution<double> durationNoise(-0.6, 0.6);
    const double duration = 19.5 + durationNoise(rng);

    board(session).recordPitStop(participant.id, duration);
    pitLog(session).push_back(PitStop{ 0, lapNumber, participant.id, duration, nextCompound, previousCompound, reason, forced });
    participant.tyre = makeTyre(nextCompound);
}

const std::vector<Lap>& Race::laps(Session session) const {
    return lapLog(session);
}

const std::vector<PitStop>& Race::pitStops(Session session) const {
    return pitLog(session);
}

const Race::Participant& Race::participant(int id) const {
    return participants_.at(static_cast<std::size_t>(id));
}

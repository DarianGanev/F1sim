#pragma once

#include <array>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "Car.h"
#include "Driver.h"
#include "Strategy.h"
#include "Lap.h"
#include "PitStop.h"
#include "TimingBoard.h"
#include "Track.h"
#include "Tyre.h"

class Race {
public:
    enum class Session { Practice = 0, Qualifying = 1, Race = 2 };

    struct Participant {
        int id;
        Car car;
        Driver driver;
        Strategy strategy;
        SimpleTyre tyre;
        std::size_t nextPlannedPitIndex{0};
    };

    Race(Track track, int totalLaps, unsigned int seed = std::random_device{}());

    int addParticipant(Car car, Driver driver, Strategy strategy, SimpleTyre tyre);

    void runPractice();
    void runQualifying();
    void runRace();
    void simulateWeekend();

    const TimingBoard& timingBoard(Session session) const;
    const std::vector<Lap>& laps(Session session) const;
    const std::vector<PitStop>& pitStops(Session session) const;
    const Participant& participant(int id) const;

private:
    static constexpr std::size_t sessionIndex(Session session) {
        return static_cast<std::size_t>(session);
    }

    TimingBoard& board(Session session) { return sessionBoards_[sessionIndex(session)]; }
    const TimingBoard& board(Session session) const { return sessionBoards_[sessionIndex(session)]; }

    std::vector<Lap>& lapLog(Session session) { return sessionLapLog_[sessionIndex(session)]; }
    const std::vector<Lap>& lapLog(Session session) const { return sessionLapLog_[sessionIndex(session)]; }

    std::vector<PitStop>& pitLog(Session session) { return sessionPitStops_[sessionIndex(session)]; }
    const std::vector<PitStop>& pitLog(Session session) const { return sessionPitStops_[sessionIndex(session)]; }

    double computeLapTime(const Participant& participant, double aggression, std::mt19937& rng) const;
    double defaultDegradation(Tyre::Compound compound) const;
    SimpleTyre makeTyre(Tyre::Compound compound) const;
    std::array<double, 3> generateSectorTimes(double lapTime, std::mt19937& rng) const;
    void performPitStop(Participant& participant, Session session, int lapNumber, PitStop::Reason reason,
                        Tyre::Compound nextCompound, bool forced, std::mt19937& rng);

    Track track_;
    int totalLaps_;
    unsigned int seed_;
    std::vector<Participant> participants_;
    std::array<TimingBoard, 3> sessionBoards_;
    std::array<std::vector<Lap>, 3> sessionLapLog_;
    std::array<std::vector<PitStop>, 3> sessionPitStops_;
};

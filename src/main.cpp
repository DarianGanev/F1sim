#include <algorithm>
#include <cmath>
#include <filesystem>
#include <limits>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "Race.h"
#include "WeekendConfig.h"
#include "Tyre.h"

struct ParticipantOverview {
    std::string driverName;
    double driverSkill;
    std::string favouriteTrack;
    std::string carId;
    double straightPerformance;
    double highCornerPerformance;
    double lowCornerPerformance;
    Strategy::PaceMode paceMode;
    Tyre::Compound openingTyre;
};

namespace ui {
using Row = std::vector<std::string>;

std::string paceModeToString(Strategy::PaceMode mode) {
    switch (mode) {
    case Strategy::PaceMode::Aggressive:
        return "Aggressive";
    case Strategy::PaceMode::Conservation:
        return "Conservation";
    case Strategy::PaceMode::Normal:
    default:
        return "Normal";
    }
}

std::string reasonToString(PitStop::Reason reason) {
    switch (reason) {
    case PitStop::Reason::Scheduled:
        return "Scheduled";
    case PitStop::Reason::TyreWear:
        return "Tyre wear";
    case PitStop::Reason::Damage:
        return "Damage";
    case PitStop::Reason::Penalty:
        return "Penalty";
    }
    return "Unknown";
}

std::string formatLapTime(double seconds) {
    if (!std::isfinite(seconds) || seconds <= 0.0) {
        return "--";
    }

    int minutes = static_cast<int>(seconds / 60.0);
    double remaining = seconds - minutes * 60.0;
    int wholeSeconds = static_cast<int>(std::floor(remaining));
    double fractional = remaining - static_cast<double>(wholeSeconds);
    int millis = static_cast<int>(std::round(fractional * 1000.0));

    if (millis == 1000) {
        millis = 0;
        ++wholeSeconds;
        if (wholeSeconds == 60) {
            wholeSeconds = 0;
            ++minutes;
        }
    }

    std::ostringstream oss;
    oss << std::setfill('0');
    if (minutes > 0) {
        oss << minutes << ':' << std::setw(2) << wholeSeconds << '.' << std::setw(3) << millis;
    } else {
        oss << std::setw(2) << wholeSeconds << '.' << std::setw(3) << millis;
    }
    return oss.str();
}

std::string formatSecondsFixed(double seconds, int precision = 3) {
    if (!std::isfinite(seconds)) {
        return "--";
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << seconds;
    return oss.str();
}

std::string formatGap(double gap) {
    if (!std::isfinite(gap) || std::abs(gap) < 0.0005) {
        return "--";
    }
    std::ostringstream oss;
    if (std::abs(gap) < 60.0) {
        oss << '+' << std::fixed << std::setprecision(3) << gap;
    } else {
        oss << '+' << formatLapTime(gap);
    }
    return oss.str();
}

void printSectionTitle(const std::string& title) {
    const std::string line(title.size() + 8, '=');
    std::cout << '\n' << line << '\n' << "== " << title << " ==\n" << line << '\n';
}

void renderTable(const std::vector<std::string>& headers, const std::vector<Row>& rows) {
    if (headers.empty()) {
        return;
    }

    std::vector<std::size_t> widths(headers.size());
    for (std::size_t i = 0; i < headers.size(); ++i) {
        widths[i] = headers[i].size();
    }
    for (const auto& row : rows) {
        for (std::size_t i = 0; i < headers.size() && i < row.size(); ++i) {
            widths[i] = std::max(widths[i], row[i].size());
        }
    }

    auto printSeparator = [&](char left, char mid, char right) {
        std::cout << left;
        for (std::size_t i = 0; i < widths.size(); ++i) {
            std::cout << std::string(widths[i] + 2, '-');
            if (i + 1 < widths.size()) {
                std::cout << mid;
            }
        }
        std::cout << right << '\n';
    };

    printSeparator('+', '+', '+');
    std::cout << '|';
    for (std::size_t i = 0; i < headers.size(); ++i) {
        std::cout << ' ' << std::left << std::setw(static_cast<int>(widths[i])) << headers[i] << ' ' << '|';
    }
    std::cout << '\n';
    printSeparator('+', '+', '+');

    for (const auto& row : rows) {
        std::cout << '|';
        for (std::size_t i = 0; i < headers.size(); ++i) {
            const std::string cell = i < row.size() ? row[i] : std::string{};
            std::cout << ' ' << std::left << std::setw(static_cast<int>(widths[i])) << cell << ' ' << '|';
        }
        std::cout << '\n';
    }
    printSeparator('+', '+', '+');
}

void renderWeekendHeader(const WeekendSetup& setup, const std::vector<ParticipantOverview>& roster,
                         const std::filesystem::path& configPath, unsigned int seed) {
    printSectionTitle("Weekend Overview");

    std::cout << "Config file : " << std::filesystem::absolute(configPath).string() << '\n';
    std::cout << "RNG Seed    : " << seed << '\n';
    std::cout << "Track       : " << setup.track.name << " | Laps: " << setup.totalRaceLaps
              << " | Base lap: " << formatLapTime(setup.track.baseLapTimeSec) << '\n';
    std::cout << "Track bias  : straights " << std::fixed << std::setprecision(2) << setup.track.straightFactor
              << ", high-speed " << setup.track.highCornerFactor << ", low-speed " << setup.track.lowCornerFactor
              << ", tyre stress " << setup.track.tyreStressFactor << "\n\n";

    if (roster.empty()) {
        std::cout << "No participants registered.\n";
        return;
    }

    std::vector<std::string> headers{ "Driver", "Car", "Pace", "Opening Tyre", "Skill", "Fav Track", "Car Traits" };
    std::vector<Row> rows;
    rows.reserve(roster.size());

    for (const auto& entry : roster) {
        Row row;
        row.push_back(entry.driverName);
        row.push_back(entry.carId);
        row.push_back(paceModeToString(entry.paceMode));
        row.push_back(Tyre::compoundToString(entry.openingTyre));

        std::ostringstream skill;
        skill << std::fixed << std::setprecision(2) << entry.driverSkill;
        row.push_back(skill.str());

    row.push_back(entry.favouriteTrack.empty() ? "--" : entry.favouriteTrack);

        std::ostringstream traits;
        traits << std::fixed << std::setprecision(2) << entry.straightPerformance << '/' << entry.highCornerPerformance
               << '/' << entry.lowCornerPerformance;
        row.push_back(traits.str());

        rows.push_back(std::move(row));
    }

    renderTable(headers, rows);
}

void renderSingleLapSession(const Race& race, Race::Session session, const std::string& title) {
    printSectionTitle(title + " Session");
    const auto& board = race.timingBoard(session);
    if (board.order().empty()) {
        std::cout << "No laps recorded.\n";
        return;
    }

    std::unordered_map<int, int> lapCounts;
    for (const auto& lap : race.laps(session)) {
        ++lapCounts[lap.carId];
    }

    const double sessionBest = board.sessionBestLap();
    std::vector<std::string> headers{ "Pos", "Driver", "Car", "Best Lap", "+/-", "Runs" };
    std::vector<Row> rows;
    rows.reserve(board.order().size());

    int position = 1;
    for (int carId : board.order()) {
        const auto& participant = race.participant(carId);
        const double bestLap = board.bestLapFor(carId);

        Row row;
        row.push_back(std::to_string(position++));
        row.push_back(participant.driver.name());
        row.push_back(participant.car.id());
        row.push_back(formatLapTime(bestLap));
        row.push_back(formatGap(bestLap - sessionBest));
        row.push_back(std::to_string(lapCounts[carId]));
        rows.push_back(std::move(row));
    }

    renderTable(headers, rows);
    std::cout << "Fastest lap: " << formatLapTime(sessionBest) << "\n";
}

void renderRaceClassification(const Race& race) {
    printSectionTitle("Grand Prix Classification");
    const auto& board = race.timingBoard(Race::Session::Race);
    if (board.order().empty()) {
        std::cout << "No race data recorded.\n";
        return;
    }

    std::unordered_map<int, std::pair<int, double>> pitSummary;
    for (const auto& stop : race.pitStops(Race::Session::Race)) {
        auto& entry = pitSummary[stop.carId];
        entry.first += 1;
        entry.second += stop.durationSec;
    }

    const double leaderTotal = board.totalTimeFor(board.order().front());
    const double sessionBest = board.sessionBestLap();

    std::vector<std::string> headers{ "Pos", "Driver", "Car", "Total", "Gap", "Best Lap", "+/- Best", "Stops" };
    std::vector<Row> rows;
    rows.reserve(board.order().size());

    int position = 1;
    for (int carId : board.order()) {
        const auto& participant = race.participant(carId);
        const double total = board.totalTimeFor(carId);
        const double best = board.bestLapFor(carId);

        Row row;
        row.push_back(std::to_string(position++));
        row.push_back(participant.driver.name());
        row.push_back(participant.car.id());
        row.push_back(formatLapTime(total));
        row.push_back(formatGap(total - leaderTotal));
        row.push_back(formatLapTime(best));
        row.push_back(formatGap(best - sessionBest));

        const auto pitIt = pitSummary.find(carId);
        if (pitIt != pitSummary.end()) {
            std::ostringstream pitCell;
            pitCell << pitIt->second.first << " (" << formatSecondsFixed(pitIt->second.second, 2) << "s)";
            row.push_back(pitCell.str());
        } else {
            row.push_back("0");
        }

        rows.push_back(std::move(row));
    }

    renderTable(headers, rows);
    std::cout << "Fastest lap: " << formatLapTime(sessionBest) << "\n";
}

void renderRacePaceReport(const Race& race) {
    printSectionTitle("Race Pace Insights");

    const auto& lapLog = race.laps(Race::Session::Race);
    if (lapLog.empty()) {
        std::cout << "No race laps to analyse.\n";
        return;
    }

    struct PaceStats {
        int laps = 0;
        double best = std::numeric_limits<double>::infinity();
        double worst = 0.0;
        double mean = 0.0;
        double m2 = 0.0;
    };

    std::unordered_map<int, PaceStats> stats;

    for (const auto& lap : lapLog) {
        auto& stat = stats[lap.carId];
        ++stat.laps;
        stat.best = std::min(stat.best, lap.lapTimeSec);
        stat.worst = std::max(stat.worst, lap.lapTimeSec);

        const double delta = lap.lapTimeSec - stat.mean;
        stat.mean += delta / static_cast<double>(stat.laps);
        const double delta2 = lap.lapTimeSec - stat.mean;
        stat.m2 += delta * delta2;
    }

    std::vector<std::string> headers{ "Driver", "Laps", "Avg Pace", "Best", "Worst", "StdDev" };
    std::vector<Row> rows;

    for (int carId : race.timingBoard(Race::Session::Race).order()) {
        const auto statIt = stats.find(carId);
        if (statIt == stats.end()) {
            continue;
        }

        const auto& participant = race.participant(carId);
        const auto& stat = statIt->second;

        const double stdev = stat.laps > 1 ? std::sqrt(stat.m2 / static_cast<double>(stat.laps - 1)) : 0.0;

        Row row;
        row.push_back(participant.driver.name());
        row.push_back(std::to_string(stat.laps));
        row.push_back(formatLapTime(stat.mean));
        row.push_back(formatLapTime(stat.best));
        row.push_back(formatLapTime(stat.worst));
        row.push_back(formatSecondsFixed(stdev, 3) + "s");
        rows.push_back(std::move(row));
    }

    renderTable(headers, rows);
}

void renderPitStopReport(const Race& race) {
    printSectionTitle("Pit Stop Summary");
    const auto& pits = race.pitStops(Race::Session::Race);
    if (pits.empty()) {
        std::cout << "No pit stops recorded.\n";
        return;
    }

    std::vector<std::string> headers{ "Lap", "Driver", "Car", "From", "To", "Reason", "Duration", "Note" };
    std::vector<Row> rows;
    rows.reserve(pits.size());

    for (const auto& stop : pits) {
        const auto& participant = race.participant(stop.carId);
        Row row;
        row.push_back(std::to_string(stop.lapNumber));
        row.push_back(participant.driver.name());
        row.push_back(participant.car.id());
        row.push_back(Tyre::compoundToString(stop.tyreOut));
        row.push_back(Tyre::compoundToString(stop.tyreIn));
        row.push_back(reasonToString(stop.reason));
        row.push_back(formatSecondsFixed(stop.durationSec, 2) + "s");

        std::string note;
        if (stop.reason == PitStop::Reason::TyreWear) {
            note = "wear";
        } else if (stop.reason == PitStop::Reason::Penalty) {
            note = "penalty";
        } else if (stop.reason == PitStop::Reason::Damage) {
            note = "repair";
        }
        if (stop.forced) {
            if (!note.empty()) {
                note += ", ";
            }
            note += "forced";
        }
    row.push_back(note.empty() ? "--" : note);

        rows.push_back(std::move(row));
    }

    renderTable(headers, rows);
}

void renderStintReport(const Race& race) {
    printSectionTitle("Stint Breakdown");

    const auto& lapLog = race.laps(Race::Session::Race);
    if (lapLog.empty()) {
        std::cout << "No race laps recorded.\n";
        return;
    }

    std::map<int, std::vector<Lap>> lapsPerCar;
    for (const auto& lap : lapLog) {
        lapsPerCar[lap.carId].push_back(lap);
    }
    for (auto& [_, laps] : lapsPerCar) {
        std::sort(laps.begin(), laps.end(), [](const Lap& lhs, const Lap& rhs) { return lhs.lapNumber < rhs.lapNumber; });
    }

    std::unordered_map<int, std::vector<PitStop>> pitByCar;
    for (const auto& stop : race.pitStops(Race::Session::Race)) {
        pitByCar[stop.carId].push_back(stop);
    }
    for (auto& [_, stops] : pitByCar) {
        std::sort(stops.begin(), stops.end(), [](const PitStop& lhs, const PitStop& rhs) { return lhs.lapNumber < rhs.lapNumber; });
    }

    std::vector<std::string> headers{ "Driver", "Stints" };
    std::vector<Row> rows;

    for (int carId : race.timingBoard(Race::Session::Race).order()) {
        const auto lapsIt = lapsPerCar.find(carId);
        if (lapsIt == lapsPerCar.end() || lapsIt->second.empty()) {
            continue;
        }

        const auto& participant = race.participant(carId);
        const auto& carLaps = lapsIt->second;

        const auto pitIt = pitByCar.find(carId);
        const std::vector<PitStop> emptyStops;
        const auto& stops = pitIt != pitByCar.end() ? pitIt->second : emptyStops;

        std::size_t stopIndex = 0;
        int stintStart = carLaps.front().lapNumber;
        Tyre::Compound currentCompound = carLaps.front().tyreCompoundAtStart;
        double stintTime = 0.0;
        int stintLapCount = 0;
        std::vector<std::string> segments;

        for (const auto& lap : carLaps) {
            ++stintLapCount;
            stintTime += lap.lapTimeSec;

            bool close = false;
            Tyre::Compound nextCompound = currentCompound;
            while (stopIndex < stops.size() && stops[stopIndex].lapNumber == lap.lapNumber) {
                close = true;
                nextCompound = stops[stopIndex].tyreIn;
                ++stopIndex;
            }

            if (close) {
                const int stintEnd = lap.lapNumber;
                const double average = stintTime / static_cast<double>(stintLapCount);
                std::ostringstream seg;
                seg << 'L' << stintStart << '-' << stintEnd << ' ' << Tyre::compoundToString(currentCompound)
                    << " (" << formatLapTime(average) << ')';
                segments.push_back(seg.str());

                currentCompound = nextCompound;
                stintStart = lap.lapNumber + 1;
                stintTime = 0.0;
                stintLapCount = 0;
            }
        }

        if (stintLapCount > 0) {
            const int stintEnd = carLaps.back().lapNumber;
            const double average = stintTime / static_cast<double>(stintLapCount);
            std::ostringstream seg;
            seg << 'L' << stintStart << '-' << stintEnd << ' ' << Tyre::compoundToString(currentCompound)
                << " (" << formatLapTime(average) << ')';
            segments.push_back(seg.str());
        }

        Row row;
        row.push_back(participant.driver.name());
        if (segments.empty()) {
            row.push_back("--");
        } else {
            std::ostringstream combined;
            for (std::size_t i = 0; i < segments.size(); ++i) {
                if (i > 0) {
                    combined << " | ";
                }
                combined << segments[i];
            }
            row.push_back(combined.str());
        }

        rows.push_back(std::move(row));
    }

    renderTable(headers, rows);
}

} // namespace ui

int main(int argc, char** argv) {
    std::filesystem::path configPath = "data/weekend_default.json";
    unsigned int seed = 42;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if ((arg == "-c" || arg == "--config") && i + 1 < argc) {
            configPath = argv[++i];
        } else if ((arg == "-s" || arg == "--seed") && i + 1 < argc) {
            seed = static_cast<unsigned int>(std::stoul(argv[++i]));
        } else if (arg == "-h" || arg == "--help") {
            std::cout << "Usage: f1sim_app [-c config.json] [-s seed]\n";
            return 0;
        }
    }

    if (!std::filesystem::exists(configPath)) {
        const std::filesystem::path exePath = std::filesystem::absolute(argv[0]);
        const auto exeDir = exePath.parent_path();
        const auto parentDir = exeDir.parent_path();
        const auto grandParentDir = parentDir.parent_path();

        const std::vector<std::filesystem::path> candidates = {
            exeDir / configPath,
            parentDir / configPath,
            grandParentDir / configPath
        };
        for (const auto& candidate : candidates) {
            if (!candidate.empty() && std::filesystem::exists(candidate)) {
                configPath = candidate;
                break;
            }
        }
    }

    try {
        WeekendSetup setup = loadWeekendConfig(configPath);

        std::vector<ParticipantOverview> roster;
        roster.reserve(setup.participants.size());
        for (const auto& spec : setup.participants) {
            roster.push_back(ParticipantOverview{
                spec.driver.name(),
                spec.driver.skillRating(),
                spec.driver.favoriteTrack(),
                spec.car.id(),
                spec.car.straightPerformance(),
                spec.car.highCornerPerformance(),
                spec.car.lowCornerPerformance(),
                spec.strategy.paceMode(),
                spec.startingTyre.compound()
            });
        }

        ui::renderWeekendHeader(setup, roster, configPath, seed);

        Race race(setup.track, setup.totalRaceLaps, seed);
        for (auto& spec : setup.participants) {
            race.addParticipant(std::move(spec.car), std::move(spec.driver), std::move(spec.strategy),
                                std::move(spec.startingTyre));
        }

        race.simulateWeekend();

        ui::renderSingleLapSession(race, Race::Session::Practice, "Practice");
        ui::renderSingleLapSession(race, Race::Session::Qualifying, "Qualifying");
        ui::renderRaceClassification(race);
        ui::renderRacePaceReport(race);
        ui::renderPitStopReport(race);
        ui::renderStintReport(race);
    } catch (const std::exception& ex) {
        std::cerr << "Simulation failed: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}

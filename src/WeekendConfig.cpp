#include "WeekendConfig.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>

#include <nlohmann/json.hpp>

namespace {
using nlohmann::json;

std::string readFile(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) {
        std::ostringstream oss;
        oss << "Failed to open config file: " << path.string();
        throw std::runtime_error(oss.str());
    }
    return std::string(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
}

Strategy::PaceMode parsePace(std::string value) {
    for (char& c : value) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    if (value == "AGGRESSIVE") {
        return Strategy::PaceMode::Aggressive;
    }
    if (value == "CONSERVATION" || value == "CONSERVATIVE") {
        return Strategy::PaceMode::Conservation;
    }
    return Strategy::PaceMode::Normal;
}

Tyre::Compound parseCompound(std::string value) {
    for (char& c : value) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    if (value == "SOFT") {
        return Tyre::Compound::Soft;
    }
    if (value == "MEDIUM") {
        return Tyre::Compound::Medium;
    }
    if (value == "HARD") {
        return Tyre::Compound::Hard;
    }
    if (value == "INTERMEDIATE" || value == "INT") {
        return Tyre::Compound::Intermediate;
    }
    if (value == "WET") {
        return Tyre::Compound::Wet;
    }
    throw std::runtime_error("Unknown tyre compound: " + value);
}

double defaultDegradation(Tyre::Compound compound) {
    using Compound = Tyre::Compound;
    switch (compound) {
    case Compound::Soft:
        return 0.013;
    case Compound::Medium:
        return 0.010;
    case Compound::Hard:
        return 0.008;
    case Compound::Intermediate:
        return 0.011;
    case Compound::Wet:
        return 0.012;
    }
    return 0.012;
}

SimpleTyre buildTyre(const json& tyreJson) {
    const auto compound = tyreJson.contains("compound")
                              ? parseCompound(tyreJson.at("compound").get<std::string>())
                              : Tyre::Compound::Soft;
    const double degradation = tyreJson.contains("degradationPerLap")
                                   ? tyreJson.at("degradationPerLap").get<double>()
                                   : defaultDegradation(compound);
    return SimpleTyre(compound, degradation);
}

Strategy buildStrategy(const json& strategyJson) {
    std::vector<int> plannedPitLaps;
    std::vector<Tyre::Compound> plannedCompounds;

    if (strategyJson.contains("plannedPitLaps")) {
        plannedPitLaps = strategyJson.at("plannedPitLaps").get<std::vector<int>>();
    }
    if (strategyJson.contains("plannedCompounds")) {
        const auto compounds = strategyJson.at("plannedCompounds").get<std::vector<std::string>>();
        plannedCompounds.reserve(compounds.size());
        for (const auto& comp : compounds) {
            plannedCompounds.push_back(parseCompound(comp));
        }
    }
    if (plannedCompounds.size() < plannedPitLaps.size()) {
        plannedCompounds.resize(plannedPitLaps.size(), Tyre::Compound::Medium);
    }

    const auto paceMode = strategyJson.contains("paceMode")
                              ? parsePace(strategyJson.at("paceMode").get<std::string>())
                              : Strategy::PaceMode::Normal;
    const bool react = strategyJson.value("reactToSafetyCar", true);

    return Strategy(std::move(plannedPitLaps), std::move(plannedCompounds), paceMode, react);
}

ParticipantSpec buildParticipant(const json& participantJson) {
    const auto carJson = participantJson.at("car");
    const auto driverJson = participantJson.at("driver");
    const auto strategyJson = participantJson.value("strategy", json::object());
    const auto tyreJson = participantJson.value("tyre", json::object());

    Car car(participantJson.value("id", carJson.at("id").get<std::string>()),
            carJson.at("straight").get<double>(),
            carJson.at("highCorner").get<double>(),
            carJson.at("lowCorner").get<double>());

    Driver driver(driverJson.at("name").get<std::string>(),
                  driverJson.at("skill").get<double>(),
                  driverJson.value("favoriteTrack", std::string{}));

    Strategy strategy = buildStrategy(strategyJson);
    SimpleTyre tyre = buildTyre(tyreJson);

    return ParticipantSpec{ std::move(car), std::move(driver), std::move(strategy), std::move(tyre) };
}

Track buildTrack(const json& trackJson) {
    Track track{};
    track.name = trackJson.at("name").get<std::string>();
    track.baseLapTimeSec = trackJson.at("baseLapTimeSec").get<double>();
    track.straightFactor = trackJson.value("straightFactor", 1.0);
    track.highCornerFactor = trackJson.value("highCornerFactor", 0.5);
    track.lowCornerFactor = trackJson.value("lowCornerFactor", 0.5);
    track.tyreStressFactor = trackJson.value("tyreStressFactor", 1.0);
    return track;
}

} // namespace

WeekendSetup loadWeekendConfig(const std::filesystem::path& path) {
    const auto content = readFile(path);
    const json root = json::parse(content);

    WeekendSetup setup{};
    setup.track = buildTrack(root.at("track"));
    setup.totalRaceLaps = root.at("race").value("laps", 10);

    if (root.contains("participants")) {
        for (const auto& participantJson : root.at("participants")) {
            setup.participants.push_back(buildParticipant(participantJson));
        }
    }

    if (setup.participants.empty()) {
        throw std::runtime_error("Weekend config must define at least one participant.");
    }
    return setup;
}

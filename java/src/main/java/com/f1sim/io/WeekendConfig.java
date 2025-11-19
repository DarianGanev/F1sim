package com.f1sim.io;

import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.f1sim.model.Car;
import com.f1sim.model.Driver;
import com.f1sim.model.ParticipantSpec;
import com.f1sim.model.Strategy;
import com.f1sim.model.Track;
import com.f1sim.model.Tyre;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Iterator;
import java.util.List;

public class WeekendConfig {
    public static class WeekendSetup {
        private final Track track;
        private final int totalRaceLaps;
        private final List<ParticipantSpec> participants;

        public WeekendSetup(Track track, int totalRaceLaps, List<ParticipantSpec> participants) {
            this.track = track;
            this.totalRaceLaps = totalRaceLaps;
            this.participants = participants;
        }

        public Track getTrack() { return track; }
        public int getTotalRaceLaps() { return totalRaceLaps; }
        public List<ParticipantSpec> getParticipants() { return participants; }
    }

    private static Strategy.PaceMode parsePace(String v) {
        if (v == null) return Strategy.PaceMode.NORMAL;
        switch (v.toUpperCase()) {
            case "AGGRESSIVE": return Strategy.PaceMode.AGGRESSIVE;
            case "CONSERVATION":
            case "CONSERVATIVE": return Strategy.PaceMode.CONSERVATION;
            default: return Strategy.PaceMode.NORMAL;
        }
    }

    private static Tyre.Compound parseCompound(String v) {
        if (v == null) return Tyre.Compound.SOFT;
        switch (v.toUpperCase()) {
            case "SOFT": return Tyre.Compound.SOFT;
            case "MEDIUM": return Tyre.Compound.MEDIUM;
            case "HARD": return Tyre.Compound.HARD;
            case "INTERMEDIATE":
            case "INT": return Tyre.Compound.INTERMEDIATE;
            case "WET": return Tyre.Compound.WET;
            default: throw new IllegalArgumentException("Unknown compound: " + v);
        }
    }

    public static WeekendSetup load(Path path) throws IOException {
        ObjectMapper mapper = new ObjectMapper();
        JsonNode root = mapper.readTree(Files.newBufferedReader(path));

        JsonNode trackNode = root.get("track");
        Track track = new Track(
                trackNode.path("name").asText("Unnamed"),
                trackNode.path("baseLapTimeSec").asDouble(90.0),
                trackNode.path("straightFactor").asDouble(1.0),
                trackNode.path("highCornerFactor").asDouble(0.5),
                trackNode.path("lowCornerFactor").asDouble(0.5),
                trackNode.path("tyreStressFactor").asDouble(1.0)
        );

        int laps = root.path("race").path("laps").asInt(10);

        List<ParticipantSpec> participants = new ArrayList<>();
        JsonNode arr = root.path("participants");
        if (arr.isArray()) {
            Iterator<JsonNode> it = arr.elements();
            while (it.hasNext()) {
                JsonNode p = it.next();
                JsonNode carNode = p.path("car");
                JsonNode driverNode = p.path("driver");
                JsonNode strategyNode = p.path("strategy");
                JsonNode tyreNode = p.path("tyre");

                Car car = new Car(
                        p.path("id").asText(carNode.path("id").asText("")),
                        carNode.path("straight").asDouble(0.9),
                        carNode.path("highCorner").asDouble(0.9),
                        carNode.path("lowCorner").asDouble(0.9)
                );

                Driver driver = new Driver(
                        driverNode.path("name").asText(""),
                        driverNode.path("skill").asDouble(0.8),
                        driverNode.path("favoriteTrack").asText("")
                );

                List<Integer> plannedLaps = new ArrayList<>();
                List<Tyre.Compound> plannedCompounds = new ArrayList<>();
                if (strategyNode.isObject()) {
                    JsonNode planned = strategyNode.path("plannedPitLaps");
                    if (planned.isArray()) {
                        for (JsonNode n : planned) plannedLaps.add(n.asInt());
                    }
                    JsonNode comps = strategyNode.path("plannedCompounds");
                    if (comps.isArray()) {
                        for (JsonNode c : comps) plannedCompounds.add(parseCompound(c.asText()));
                    }
                }
                Strategy strategy = new Strategy(plannedLaps, plannedCompounds, parsePace(strategyNode.path("paceMode").asText(null)), strategyNode.path("reactToSafetyCar").asBoolean(true));

                Tyre tyre = new Tyre(parseCompound(tyreNode.path("compound").asText(null)), tyreNode.path("degradationPerLap").asDouble(0.012));

                participants.add(new ParticipantSpec(car, driver, strategy, tyre));
            }
        }

        if (participants.isEmpty()) {
            throw new IOException("Config contains no participants");
        }

        return new WeekendSetup(track, laps, participants);
    }
}

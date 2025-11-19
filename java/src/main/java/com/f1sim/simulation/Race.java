package com.f1sim.simulation;

import com.f1sim.model.ParticipantSpec;
import com.f1sim.model.Track;
import com.f1sim.model.Tyre;
import com.f1sim.report.TimingBoard;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

/**
 * Lightweight race simulator: computes lap times from Track/Car/Driver/Tyre/Strategy
 * and records them into a TimingBoard. This is intentionally simple and tuned
 * to be readable and testable.
 */
public class Race {
    private final List<ParticipantSpec> participants = new ArrayList<>();
    private Track track;
    private int totalLaps = 10;
    // RNG is configurable so we can run deterministic tests or randomized runs.
    private Random rng;

    /** Default constructor uses a fixed seed for reproducibility. */
    public Race() {
        this(42L);
    }

    /** Construct with a specific seed. */
    public Race(long seed) {
        this.rng = new Random(seed);
    }

    /** Construct with an explicit Random instance. */
    public Race(Random rng) {
        this.rng = (rng == null) ? new Random(42L) : rng;
    }

    /** Replace the RNG (useful for tests or switching to a time-based seed). */
    public void setRng(Random rng) {
        this.rng = (rng == null) ? new Random(42L) : rng;
    }

    /** Replace RNG by seed. */
    public void setSeed(long seed) {
        this.rng = new Random(seed);
    }

    public void setTrack(Track track) { this.track = track; }
    public void setTotalLaps(int laps) { this.totalLaps = Math.max(1, laps); }

    public void addParticipant(ParticipantSpec p) { participants.add(p); }

    /**
     * Compute a single lap time (seconds) for a participant on the current track.
     * Formula is a weighted combination of base lap + car/driver modifiers + tyre grip + randomness.
     */
    public double computeLapTime(ParticipantSpec p, double aggressionFactor) {
        if (track == null) throw new IllegalStateException("Track not set");

        double base = track.getBaseLapTimeSec();

        // car composite: higher is better (faster) -> subtract from base
        double carScore = p.getCar().compositeScore();

        // driver skill: higher skill lowers lap time
        double driverSkill = p.getDriver().getSkill();

        // tyre grip modifier (1.0 is neutral, <1 slows)
        double grip = p.getStartingTyre().gripModifier();

        // pace mode affects speed: aggressive -> faster but increases tyre wear
        double paceBonus = switch (p.getStrategy().getPaceMode()) {
            case AGGRESSIVE -> -0.6;
            case CONSERVATION -> +0.4;
            default -> 0.0;
        };

        // combine effects (these weights are tunable)
        double time = base
                - (carScore * 2.5)
                - (driverSkill * 1.5)
                + paceBonus
                - (grip - 1.0) * 5.0;

        // aggression factor (temporary push) reduces time slightly
        time += -0.2 * Math.max(0.0, Math.min(2.0, aggressionFactor));

    // small random noise (+/- 0.5s)
        time += rng.nextGaussian() * 0.25;

        // floor
        if (time < base * 0.6) time = base * 0.6;
        return time;
    }

    /**
     * Simple pit decision: if tyre wear exceeds threshold or planned pit at this lap, perform pit.
     */
    private boolean shouldPit(ParticipantSpec p, int currentLap, Tyre simTyre) {
        if (p.getStrategy().getPlannedPitLaps().contains(currentLap)) return true;
        // forced pit if tyre wear high
        return simTyre.getWear() > 0.6;
    }

    /**
     * Run a straightforward race simulation (no safety car, no incidents). Records lap times and pit durations.
     */
    /**
     * Run a generic session. Returns a fresh TimingBoard filled for the session.
     * If allowPits is false then pit stops are not performed (qualifying/practice).
     */
    private TimingBoard runSession(int laps, boolean allowPits) {
        if (track == null) throw new IllegalStateException("Track not set");
        TimingBoard board = new TimingBoard();

        // create per-participant simulation tyres so sessions don't mutate original specs
        List<Tyre> simTyres = new ArrayList<>();
        for (ParticipantSpec p : participants) {
            Tyre t = new Tyre(p.getStartingTyre().getCompound(), p.getStartingTyre().getDegradationPerLap());
            simTyres.add(t);
        }

        for (int lap = 1; lap <= laps; lap++) {
            for (int i = 0; i < participants.size(); ++i) {
                ParticipantSpec p = participants.get(i);
                Tyre simTyre = simTyres.get(i);

                double aggression = (p.getStrategy().getPaceMode() == com.f1sim.model.Strategy.PaceMode.AGGRESSIVE) ? 0.5 : 0.0;
                double lapTime = computeLapTime(p, aggression);

                // apply tyre wear
                simTyre.onLap(track.getTyreStressFactor(), aggression);

                board.recordLap(p.getCar().getId(), lapTime);

                if (allowPits && shouldPit(p, lap, simTyre)) {
                    double pitDuration = 20.0 + rng.nextDouble() * 3.0; // 20-23s
                    board.recordPitStop(p.getCar().getId(), pitDuration);
                    // reset tyre after pit (simulate fresh set)
                    simTyres.set(i, new Tyre(simTyre.getCompound(), simTyre.getDegradationPerLap()));
                }
            }
        }

        return board;
    }

    public TimingBoard simulatePractice(int laps) { return runSession(laps, false); }

    public TimingBoard simulateQualifying(int laps) { return runSession(laps, false); }

    public TimingBoard simulateRace() { return runSession(this.totalLaps, true); }
}

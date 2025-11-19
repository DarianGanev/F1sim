package com.f1sim.model;

public class PitStop {
    public enum Reason { SCHEDULED, TYRE_WEAR, DAMAGE, PENALTY }

    public final int raceId;
    public final int lapNumber;
    public final String carId;
    public final double durationSec;
    public final Tyre.Compound tyreIn;
    public final Tyre.Compound tyreOut;
    public final Reason reason;
    public final boolean forced;

    public PitStop(int raceId, int lapNumber, String carId, double durationSec, Tyre.Compound tyreIn, Tyre.Compound tyreOut, Reason reason, boolean forced) {
        this.raceId = raceId;
        this.lapNumber = lapNumber;
        this.carId = carId;
        this.durationSec = durationSec;
        this.tyreIn = tyreIn;
        this.tyreOut = tyreOut;
        this.reason = reason;
        this.forced = forced;
    }
}

package com.f1sim.model;

public class Lap {
    public final int raceId;
    public final int lapNumber;
    public final String carId;
    public final double lapTimeSec;
    public final double[] sectorTimes = new double[3];
    public final Tyre.Compound tyreCompoundAtStart;
    public final double fuelLoadAtStartKg;
    public final boolean pitStopOccurred;

    public Lap(int raceId, int lapNumber, String carId, double lapTimeSec, double[] sectorTimes, Tyre.Compound tyreCompoundAtStart, double fuelLoadAtStartKg, boolean pitStopOccurred) {
        this.raceId = raceId;
        this.lapNumber = lapNumber;
        this.carId = carId;
        this.lapTimeSec = lapTimeSec;
        if (sectorTimes != null) {
            System.arraycopy(sectorTimes, 0, this.sectorTimes, 0, Math.min(sectorTimes.length, 3));
        }
        this.tyreCompoundAtStart = tyreCompoundAtStart;
        this.fuelLoadAtStartKg = fuelLoadAtStartKg;
        this.pitStopOccurred = pitStopOccurred;
    }
}

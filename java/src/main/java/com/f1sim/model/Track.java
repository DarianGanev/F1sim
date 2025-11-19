package com.f1sim.model;

public class Track {
    private final String name;
    private final double baseLapTimeSec;
    private final double straightFactor;
    private final double highCornerFactor;
    private final double lowCornerFactor;
    private final double tyreStressFactor;

    public Track(String name, double baseLapTimeSec, double straightFactor, double highCornerFactor, double lowCornerFactor, double tyreStressFactor) {
        this.name = name;
        this.baseLapTimeSec = baseLapTimeSec;
        this.straightFactor = straightFactor;
        this.highCornerFactor = highCornerFactor;
        this.lowCornerFactor = lowCornerFactor;
        this.tyreStressFactor = tyreStressFactor;
    }

    public String getName() { return name; }
    public double getBaseLapTimeSec() { return baseLapTimeSec; }
    public double getStraightFactor() { return straightFactor; }
    public double getHighCornerFactor() { return highCornerFactor; }
    public double getLowCornerFactor() { return lowCornerFactor; }
    public double getTyreStressFactor() { return tyreStressFactor; }
}

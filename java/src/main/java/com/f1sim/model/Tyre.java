package com.f1sim.model;

public class Tyre {
    public enum Compound { SOFT, MEDIUM, HARD, INTERMEDIATE, WET }

    private final Compound compound;
    private final double degradationPerLap;
    private double wear = 0.0;
    private double temperature;

    public Tyre(Compound compound, double degradationPerLap) {
        this.compound = compound;
        this.degradationPerLap = Math.max(0.0, degradationPerLap);
        this.temperature = baseTemperature(compound);
    }

    private static double baseTemperature(Compound c) {
        switch (c) {
            case SOFT: return 95.0;
            case MEDIUM: return 90.0;
            case HARD: return 85.0;
            case INTERMEDIATE: return 80.0;
            case WET: return 75.0;
            default: return 90.0;
        }
    }

    public Compound getCompound() { return compound; }
    public double getWear() { return wear; }
    public double getTemperature() { return temperature; }
    public double getDegradationPerLap() { return degradationPerLap; }

    public void onLap(double trackStressFactor, double aggression) {
        double stress = Math.max(0.0, trackStressFactor);
        double ag = Math.max(0.0, Math.min(2.0, aggression));
        wear = Math.min(1.0, wear + degradationPerLap * (1.0 + stress) * (1.0 + ag * 0.25));
        temperature = Math.max(60.0, Math.min(130.0, temperature + 5.0 * ag - 3.0 * wear));
    }

    public double gripModifier() {
        double wearPenalty = wear * 0.15;
        double tempPenalty = Math.abs(temperature - baseTemperature(compound)) * 0.0025;
        return 1.0 - wearPenalty - tempPenalty;
    }
}

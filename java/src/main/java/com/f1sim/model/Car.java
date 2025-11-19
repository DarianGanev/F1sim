package com.f1sim.model;

public class Car {
    private final String id;
    private final double straightPerformance;
    private final double highCornerPerformance;
    private final double lowCornerPerformance;

    public Car(String id, double straight, double highCorner, double lowCorner) {
        this.id = id;
        this.straightPerformance = straight;
        this.highCornerPerformance = highCorner;
        this.lowCornerPerformance = lowCorner;
    }

    public String getId() { return id; }
    public double getStraightPerformance() { return straightPerformance; }
    public double getHighCornerPerformance() { return highCornerPerformance; }
    public double getLowCornerPerformance() { return lowCornerPerformance; }

    public double compositeScore() {
        return straightPerformance * 0.3 + highCornerPerformance * 0.35 + lowCornerPerformance * 0.35;
    }
}

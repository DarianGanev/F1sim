package com.f1sim.model;

public class ParticipantSpec {
    private final Car car;
    private final Driver driver;
    private final Strategy strategy;
    private final Tyre startingTyre;

    public ParticipantSpec(Car car, Driver driver, Strategy strategy, Tyre startingTyre) {
        this.car = car;
        this.driver = driver;
        this.strategy = strategy;
        this.startingTyre = startingTyre;
    }

    public Car getCar() { return car; }
    public Driver getDriver() { return driver; }
    public Strategy getStrategy() { return strategy; }
    public Tyre getStartingTyre() { return startingTyre; }
}

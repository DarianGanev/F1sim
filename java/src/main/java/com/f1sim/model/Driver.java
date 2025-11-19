package com.f1sim.model;

public class Driver {
    private final String name;
    private final double skill;
    private final String favoriteTrack;

    public Driver(String name, double skill, String favoriteTrack) {
        this.name = name;
        this.skill = skill;
        this.favoriteTrack = favoriteTrack == null ? "" : favoriteTrack;
    }

    public String getName() { return name; }
    public double getSkill() { return skill; }
    public String getFavoriteTrack() { return favoriteTrack; }
}

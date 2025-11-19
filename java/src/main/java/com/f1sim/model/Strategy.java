package com.f1sim.model;

import java.util.Collections;
import java.util.List;

public class Strategy {
    public enum PaceMode { NORMAL, AGGRESSIVE, CONSERVATION }

    private final List<Integer> plannedPitLaps;
    private final List<Tyre.Compound> plannedCompounds;
    private final PaceMode paceMode;
    private final boolean reactToSafetyCar;

    public Strategy(List<Integer> plannedPitLaps, List<Tyre.Compound> plannedCompounds, PaceMode paceMode, boolean reactToSafetyCar) {
        this.plannedPitLaps = plannedPitLaps == null ? Collections.emptyList() : plannedPitLaps;
        this.plannedCompounds = plannedCompounds == null ? Collections.emptyList() : plannedCompounds;
        this.paceMode = paceMode;
        this.reactToSafetyCar = reactToSafetyCar;
    }

    public List<Integer> getPlannedPitLaps() { return plannedPitLaps; }
    public List<Tyre.Compound> getPlannedCompounds() { return plannedCompounds; }
    public PaceMode getPaceMode() { return paceMode; }
    public boolean isReactToSafetyCar() { return reactToSafetyCar; }
}

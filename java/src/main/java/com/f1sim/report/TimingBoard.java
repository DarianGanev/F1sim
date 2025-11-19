package com.f1sim.report;

import java.util.ArrayList;
import java.util.Collections;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class TimingBoard {
    private final Map<String, List<Double>> lapTimes = new HashMap<>();
    private final Map<String, Double> pitAccum = new HashMap<>();
    private final List<String> order = new ArrayList<>();
    private double sessionBest = Double.POSITIVE_INFINITY;

    public synchronized void recordLap(String carId, double lapTime) {
        lapTimes.computeIfAbsent(carId, k -> new ArrayList<>()).add(lapTime);
        sessionBest = Math.min(sessionBest, lapTime);
        recomputeOrder();
    }

    public synchronized void recordPitStop(String carId, double duration) {
        pitAccum.put(carId, pitAccum.getOrDefault(carId, 0.0) + duration);
        recomputeOrder();
    }

    public synchronized void clear() {
        lapTimes.clear();
        pitAccum.clear();
        order.clear();
        sessionBest = Double.POSITIVE_INFINITY;
    }

    public synchronized List<String> getOrder() {
        return Collections.unmodifiableList(order);
    }

    public synchronized double totalTimeFor(String carId) {
        List<Double> laps = lapTimes.get(carId);
        if (laps == null) return 0.0;
        double total = 0.0;
        for (double l : laps) total += l;
        total += pitAccum.getOrDefault(carId, 0.0);
        return total;
    }

    public synchronized double bestLapFor(String carId) {
        List<Double> laps = lapTimes.get(carId);
        if (laps == null || laps.isEmpty()) return 0.0;
        double best = Double.POSITIVE_INFINITY;
        for (double l : laps) best = Math.min(best, l);
        return best;
    }

    public synchronized double sessionBestLap() {
        if (sessionBest == Double.POSITIVE_INFINITY) return 0.0;
        return sessionBest;
    }

    private void recomputeOrder() {
        order.clear();
        order.addAll(lapTimes.keySet());
        order.sort((a, b) -> {
            double ta = totalTimeFor(a);
            double tb = totalTimeFor(b);
            if (ta == tb) return a.compareTo(b);
            return Double.compare(ta, tb);
        });
    }
}

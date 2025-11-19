package com.f1sim.report;

import org.junit.jupiter.api.Test;

import static org.junit.jupiter.api.Assertions.*;

public class TimingBoardTest {

    @Test
    public void bestLapAndTotalTime() {
        TimingBoard tb = new TimingBoard();
        tb.recordLap("CAR1", 90.0);
        tb.recordLap("CAR1", 88.5);
        tb.recordLap("CAR2", 89.7);
        tb.recordPitStop("CAR1", 20.0);

        assertEquals(88.5, tb.bestLapFor("CAR1"), 1e-6);
        assertTrue(tb.totalTimeFor("CAR1") > tb.totalTimeFor("CAR2"));
        assertEquals(2, tb.getOrder().size());
    }
}

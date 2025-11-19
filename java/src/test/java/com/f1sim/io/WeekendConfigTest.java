package com.f1sim.io;

import org.junit.jupiter.api.Test;

import java.nio.file.Path;

import static org.junit.jupiter.api.Assertions.*;

public class WeekendConfigTest {

    @Test
    public void parseDefaultWeekend() throws Exception {
        Path p = Path.of("..", "data", "weekend_default.json");
        WeekendConfig.WeekendSetup setup = WeekendConfig.load(p);
        assertNotNull(setup);
        assertNotNull(setup.getTrack());
        assertTrue(setup.getTotalRaceLaps() > 0);
        assertFalse(setup.getParticipants().isEmpty(), "Expected participants in default config");
    }
}

package com.f1sim.simulation;

import com.f1sim.io.WeekendConfig;
import org.junit.jupiter.api.Test;

import java.nio.file.Path;

import static org.junit.jupiter.api.Assertions.*;

public class RaceTest {

    @Test
    public void qualifyingProducesOrder() throws Exception {
        WeekendConfig.WeekendSetup setup = WeekendConfig.load(Path.of("..", "data", "weekend_default.json"));
        Race r = new Race();
        r.setTrack(setup.getTrack());
        for (var p : setup.getParticipants()) r.addParticipant(p);

        var q = r.simulateQualifying(2);
        assertTrue(q.getOrder().size() > 0);
        for (String car : q.getOrder()) {
            assertTrue(q.bestLapFor(car) > 0.0);
        }
    }
}

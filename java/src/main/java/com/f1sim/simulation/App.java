package com.f1sim.simulation;

public class App {
    public static void main(String[] args) {
        System.out.println("F1 Simulator (Java) - MVP runner");

        try {
            // Parse arguments: support flags and a positional config path.
            // Supported flags: --seed=<n>  (use explicit seed)
            //                  --random    (use time-based seed)
            java.nio.file.Path cfg = java.nio.file.Path.of("..", "data", "weekend_default.json");
            Long seed = null;
            boolean randomize = false;
            if (args != null) {
                for (String a : args) {
                    if (a.startsWith("--seed=")) {
                        try {
                            seed = Long.parseLong(a.substring("--seed=".length()));
                        } catch (NumberFormatException nfe) {
                            System.err.println("Invalid seed value: " + a);
                        }
                    } else if (a.equals("--random")) {
                        randomize = true;
                    } else if (!a.startsWith("--")) {
                        // first non-flag arg is treated as config path
                        cfg = java.nio.file.Path.of(a);
                    }
                }
            }

            if (!java.nio.file.Files.exists(cfg)) {
                System.err.println("Config file not found: " + cfg.toAbsolutePath());
                System.err.println("Provide a path to a weekend JSON or place one at ../data/weekend_default.json");
                return;
            }

            com.f1sim.io.WeekendConfig.WeekendSetup setup = com.f1sim.io.WeekendConfig.load(cfg);

            // decide seed
            long usedSeed;
            if (randomize) {
                usedSeed = System.nanoTime();
            } else if (seed != null) {
                usedSeed = seed;
            } else {
                usedSeed = 42L; // default deterministic seed (keeps tests reproducible)
            }

            Race race = new Race(usedSeed);
            System.out.println("Using RNG seed: " + usedSeed + (randomize ? " (randomized)" : ""));

            race.setTrack(setup.getTrack());
            race.setTotalLaps(setup.getTotalRaceLaps());

            // add participants
            for (com.f1sim.model.ParticipantSpec p : setup.getParticipants()) race.addParticipant(p);

            // create lookup for driver names
            java.util.Map<String, String> driverByCar = new java.util.HashMap<>();
            for (com.f1sim.model.ParticipantSpec p : setup.getParticipants()) driverByCar.put(p.getCar().getId(), p.getDriver().getName());

            System.out.println("== Practice ==");
            var practiceBoard = race.simulatePractice(5);
            printBoard(practiceBoard, "Practice", driverByCar);

            System.out.println("== Qualifying ==");
            var qualBoard = race.simulateQualifying(3);
            printBoard(qualBoard, "Qualifying (best lap)", driverByCar);

            System.out.println("== Race ==");
            var raceBoard = race.simulateRace();
            printBoard(raceBoard, "Race (total time)", driverByCar);

        } catch (Exception ex) {
            ex.printStackTrace();
        }
    }

    private static void printBoard(com.f1sim.report.TimingBoard board, String title, java.util.Map<String, String> driverByCar) {
        System.out.println("-- " + title + " --");
        System.out.printf("%-4s %-10s %-16s %-10s %-10s\n", "Pos", "Car", "Driver", "Total(s)", "Best(s)");
        int pos = 1;
        for (String carId : board.getOrder()) {
            String driver = driverByCar.getOrDefault(carId, "");
            System.out.printf("%-4d %-10s %-16s %-10.3f %-10.3f\n", pos++, carId, driver, board.totalTimeFor(carId), board.bestLapFor(carId));
        }
        System.out.println();
    }
}

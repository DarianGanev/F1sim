F1 Simulator (Java) - MVP
=========================

This Java module is a minimal console-based F1 weekend simulator (MVP).

Features
- Practice → Qualifying → Race sequence (console output)
- Core model classes: `Car`, `Driver`, `Track`, `Tyre`, `Strategy`, `ParticipantSpec`
- Session simulation producing lap times and pit stops
- `TimingBoard` for ordering, best lap and total time calculations
- JSON configuration loader (` WeekendConfig`) using Jackson
- Unit tests with JUnit 5 (see `java/src/test/java`)

Build & run
1. From the project root, change into the java folder:

```powershell
Set-Location java
```

2. Run with the Gradle wrapper (created in the repo):

```powershell
Set-Location java
.\gradlew.bat run
```

3. Run tests:

```powershell
.\gradlew.bat test
```

Run with a custom weekend JSON
--------------------------------
You can pass a custom weekend JSON as the first argument to the app. From the repo root:

```powershell
Set-Location java
.\gradlew.bat run --args="..\data\weekend_default.json"
```

If you get an error about the project directory (e.g. complaining about a nested `java\java` path), it means the current working directory was incorrect when you invoked the wrapper. Always `Set-Location java` first, or run the wrapper using its absolute path from the repo root:

```powershell
..\java\gradlew.bat run --args="..\data\weekend_default.json"
```

Files provided
- `data/weekend_default.json` — ready-to-run weekend config (tracks + participants + strategy)
- `data/tracks/monza.json` — individual track sample
- `data/drivers.json` — sample drivers list
- `data/participants_sample.json` — sample participants list (can be used to edit/construct a weekend file)


Default configuration
- The app loads `../data/weekend_default.json` by default. Edit that file to change participants, track, and race laps.

Next steps (suggested)
- Add qualifying format (Q1/Q2/Q3) and sprint rules if needed
- Improve tyre and strategy modeling
- Add more unit tests and code coverage
Java module for F1 simulator

To build (from `java/`):

    ./gradlew build

To run:

    ./gradlew run

This module is a Java-first scaffold. It contains basic model classes and a skeleton Race simulator.

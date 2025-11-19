# F1 Race Weekend Simulator (MVP scaffold)

## Overview

This repository contains the initial scaffolding for a C++17 console application that simulates a Formula 1 race weekend. The main goal is to practice object‑oriented design in C++ (classes, inheritance, virtual functions, RAII, smart pointers, templates) while adopting modern tooling such as CMake, Google Test, and sanitizers.

## Project Layout

```
.
├── CMakeLists.txt           # top-level build configuration
├── include/                 # public headers
├── src/                     # core implementation and executable
├── tests/                   # Google Test suite
└── data/                    # track / configuration data (to be populated)
```

## Getting Started

### Prerequisites
- C++17 capable compiler (MSVC 2022, clang 14+, or GCC 11+)
- CMake 3.20+
- Git (recommended)

### Configure & Build

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

### Run Tests

```powershell
ctest --test-dir build --output-on-failure
```

### Run the Simulator

```powershell
./build/src/f1sim_app.exe
```

The simulator loads `data/weekend_default.json` by default. Supply a custom configuration or random seed with:

```powershell
./build/src/f1sim_app.exe -c data/monaco.json -s 12345
```

(Adjust executable paths for your generator/OS.)

## Next Steps
- Flesh out the MVP functionality: practice, qualifying, race, pit logic, JSON persistence.
- Add deterministic data files under `data/`.
- Expand unit tests to cover lap-time calculation, pit behaviour, and leaderboard ordering.
- Wire up GitHub Actions CI once the repository is published.

## License
TBD (choose a license before publishing).

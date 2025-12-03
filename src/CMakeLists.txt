set(F1SIM_SOURCES
    Car.cpp
    Driver.cpp
    Tyre.cpp
    Strategy.cpp
    TimingBoard.cpp
    Race.cpp
    WeekendConfig.cpp
)

add_library(f1sim_core ${F1SIM_SOURCES})
target_include_directories(f1sim_core
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

target_compile_features(f1sim_core PUBLIC cxx_std_17)

target_link_libraries(f1sim_core
    PUBLIC
        nlohmann_json::nlohmann_json
)

add_executable(f1sim_app main.cpp)
target_link_libraries(f1sim_app PRIVATE f1sim_core)

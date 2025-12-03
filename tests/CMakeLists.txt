include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(f1sim_tests
    test_basic.cpp
)

target_link_libraries(f1sim_tests
    PRIVATE
        f1sim_core
        GTest::gtest_main
)

target_compile_features(f1sim_tests PRIVATE cxx_std_17)

add_test(NAME f1sim_tests COMMAND f1sim_tests)

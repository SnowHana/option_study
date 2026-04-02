cmake_minimum_required(VERSION 3.15)
project(option_study)

# Use C++17 for modern features (like std::optional or filesystem)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------
# 1. Fetch GoogleTest (Automated Download)
# ---------------------------------------------------------
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# For Mac/Windows compatibility
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ---------------------------------------------------------
# 2. Define the Core Library (The "Quant Engine")
# ---------------------------------------------------------
# This groups your math logic so it can be shared between 
# your main app and your unit tests.
add_library(quant_engine 
    src/european.cpp 
    src/montecarlo.cpp 
    src/fdm.cpp
)

# Tell the library where to find its own header files
target_include_directories(quant_engine PUBLIC include)

# ---------------------------------------------------------
# 3. Main Application (The CLI tool)
# ---------------------------------------------------------
add_executable(option main.cpp)
target_link_libraries(option PRIVATE quant_engine)

# ---------------------------------------------------------
# 4. Unit Test Executable (GoogleTest)
# ---------------------------------------------------------
# List all your test files here as you create them.
# Note: Do NOT include main.cpp here, as GTest provides its own main.
add_executable(unit_tests 
    tests/test_main.cpp
    tests/test_fdm.cpp
    tests/test_mc.cpp
)

# Link the tests to your math library AND the GoogleTest framework
target_link_libraries(unit_tests 
    PRIVATE 
    quant_engine 
    GTest::gtest_main
)

# Enable the 'ctest' command (optional but recommended)
enable_testing()
add_test(NAME AllTests COMMAND unit_tests)
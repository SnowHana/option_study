cmake_minimum_required(VERSION 3.15)
project(option_study)

set(CMAKE_CXX_STANDARD 17)

# 1. Fetch GoogleTest from GitHub
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# For Windows/Mac compatibility
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# 2. Define your Library (to avoid re-listing .cpp files)
add_library(quant_engine 
    src/european.cpp 
    src/montecarlo.cpp 
    src/fdm.cpp
)
target_include_directories(quant_engine PUBLIC include)

# 3. Create the GoogleTest Executable
add_executable(unit_tests tests/test_main.cpp)
target_link_libraries(unit_tests 
    quant_engine 
    GTest::gtest_main
)
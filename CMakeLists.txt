cmake_minimum_required(VERSION 3.15)
project(option_study)

# Main App
add_executable(option main.cpp src/european.cpp src/montecarlo.cpp)
target_include_directories(option PRIVATE include)

# Simple Test App
add_executable(tester tests.cpp src/european.cpp src/montecarlo.cpp)
target_include_directories(tester PRIVATE include)
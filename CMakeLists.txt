cmake_minimum_required(VERSION 3.15)
project(option_study)

add_executable(option main.cpp src/european.cpp)
target_include_directories(option PRIVATE include)
cmake_minimum_required(VERSION 3.22)
project(ryuu VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(DPP REQUIRED)

add_executable(ryuu src/main.cpp)
target_link_libraries(ryuu PRIVATE dpp)

cmake_minimum_required(VERSION 3.10)
project(graphics)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 REQUIRED)

add_library(
    linalg
    matrix.cpp
    rotation.cpp
)

add_library(
    wireframe
    wireframe.cpp
    projection.cpp
)

add_executable(
    test
    test.cpp)

target_link_libraries(
    test
    linalg
    SDL2::SDL2
)
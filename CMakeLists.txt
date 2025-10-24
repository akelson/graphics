cmake_minimum_required(VERSION 3.10)
project(graphics)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 REQUIRED)

add_library(
    linalg
    linalg/rotation.cpp
    linalg/projection.cpp
)

target_include_directories(
    linalg
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}     
)

add_library(
    geometry
    geometry/wireframe.cpp
)

target_link_libraries(
    geometry
    linalg
)

add_library(
    rasterization
    rasterization/rasterizable.cpp
)

target_link_libraries(
    rasterization
    geometry
)

add_subdirectory(test)

add_executable(
    sdl2_demo
    sdl2_demo.cpp)

target_link_libraries(
    sdl2_demo
    rasterization
    SDL2::SDL2
)
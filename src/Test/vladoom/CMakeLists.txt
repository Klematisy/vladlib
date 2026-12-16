cmake_minimum_required(VERSION 3.28)
project(vladoom)

set(CMAKE_CXX_STANDARD 20)

add_library(vladoom STATIC
    level_construct.cpp
    vladoom_common.cpp
    enemy.cpp
    mco.cpp
)

target_link_libraries(vladoom vladlib)
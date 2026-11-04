cmake_minimum_required(VERSION 3.28)
project(DrawUtils)

add_library(DrawUtils STATIC
    draw.cpp
    batch.cpp
    camera.cpp
    entity.cpp
    shader.cpp
    frame_buffer.cpp
    texture_atlas.cpp
    texture_manager.cpp

    draw.h
    batch.h
    camera.h
    entity.h
    shader.h
    frame_buffer.h
    texture_atlas.h
    texture_manager.h
)

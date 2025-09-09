cmake_minimum_required(VERSION 3.31)
project(maze)

set(CMAKE_CXX_STANDARD 20)

add_executable(maze main.cpp
        maze.h
        maze.cpp)

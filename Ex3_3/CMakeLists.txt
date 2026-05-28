cmake_minimum_required(VERSION 4.2)
project(Ex3_3 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(Ex3_3
        djikstra.c
        djikstra.h
        main.c)

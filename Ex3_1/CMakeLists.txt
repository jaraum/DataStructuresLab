cmake_minimum_required(VERSION 4.2)
project(Ex3_1 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(Ex3_1
        mgraph.c
        mgraph.h
        queue.c
        queue.h
        main.c)

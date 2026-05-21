cmake_minimum_required(VERSION 3.15)
project(Ex3_2 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -gdwarf-4")

include_directories(.)

add_executable(Ex3_2
        main.c
        lgraph.c
        queue.c
        lgraph.h
)


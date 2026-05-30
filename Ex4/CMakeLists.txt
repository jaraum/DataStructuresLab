cmake_minimum_required(VERSION 3.28)
project(Ex4 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(Ex4
        main.c
        src/sort.c
        src/data_gen.c
        src/benchmark.c)

target_include_directories(Ex4 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(Ex4 PRIVATE
        PROJECT_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

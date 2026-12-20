cmake_minimum_required(VERSION 3.16)
project(solver LANGUAGES C)

add_library(solver
    solver.c
)

target_include_directories(solver PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

cmake_minimum_required(VERSION 3.16)
project(util LANGUAGES C)

add_library(util
    util.c
)

target_include_directories(util PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

if(BUILD_TESTING)
    add_subdirectory(test)
endif()

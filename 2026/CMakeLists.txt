cmake_minimum_required(VERSION 3.16)
project(aoc LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

include(CTest)

# All executables land in build/bin/ regardless of which day they come from
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_subdirectory($ENV{HOME}/workspace/Libraries/sc ${CMAKE_BINARY_DIR}/libs/sc)
add_subdirectory($ENV{HOME}/workspace/Libraries/unity ${CMAKE_BINARY_DIR}/libs/unity)
add_subdirectory(../common/util ${CMAKE_BINARY_DIR}/libs/util)
add_subdirectory(../common/solver ${CMAKE_BINARY_DIR}/libs/solver)

# Builds one executable from <part>.c in the calling directory.
# usage: add_part(<day> <part> [shared sources...])
function(add_part day part)
    set(tgt ${day}_${part})
    set(test_tgt test_${day}_${part})

    add_executable(${tgt} ${part}.c day_helpers.c ${ARGN})
    target_link_libraries(${tgt} PRIVATE sc solver util)
    target_compile_options(${tgt} PRIVATE 
        -Werror
        -Wpedantic
        -Wall
        -Wextra
        -Wno-unused)
    set_target_properties(${tgt} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_NAME ${part}
    )

    # Unit Tests for each day (run manually by user, not by cmake)
    add_executable(${test_tgt} test.c day_helpers.c)
    target_link_libraries(${test_tgt} PRIVATE unity util sc)

    set_target_properties(${test_tgt} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_NAME test
    )
endfunction()

function(add_day day)
    add_part(${day} part1 ${ARGN})
    add_part(${day} part2 ${ARGN})
endfunction()

# All of day1, day2 etc
file(GLOB days day*)
foreach(dir IN LISTS days)
    add_subdirectory(${dir})
endforeach()

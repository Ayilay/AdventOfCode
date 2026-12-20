add_part(day2 part1 this.c)
add_part(day2 part2 this.c)

# Unit Tests
add_executable(test test.c this.c)
target_link_libraries(test PRIVATE unity util)

set_target_properties(test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

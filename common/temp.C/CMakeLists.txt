# If necessary, add more source files after 'part1'
add_part(day1 part1 day_helpers.c)

# Unit Tests
add_executable(test test.c day_helpers.c)
target_link_libraries(test PRIVATE unity util)

set_target_properties(test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

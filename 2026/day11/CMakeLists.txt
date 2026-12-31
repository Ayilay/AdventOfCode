add_compile_options(-fsanitize=signed-integer-overflow)
add_link_options(-fsanitize=signed-integer-overflow)

# If necessary, add more source files after 'part1'
add_part(part1 day_helpers.c)

#pragma once

#include <stdbool.h>

#include "util.h"
#include "sc_map.h"
#include "sc_array.h"

#define kTREE '#'

void insert_tree( struct sc_map_32* trees, Point32 tree );
bool has_tree( struct sc_map_32* trees, Point32 tree );

void print_tree( Point32 tree );
void print_trees( struct sc_map_32* trees );
void print_trees_array( struct sc_array_32* trees );

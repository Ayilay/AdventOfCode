#include "day_helpers.h"
#include "util.h"

#include "sc_map.h"
#include "sc_array.h"

void insert_tree( struct sc_map_32* trees, Point32 tree )
{
    sc_map_put_32( 
            trees, 
            tree.p32,
            0 );
}

bool has_tree( struct sc_map_32* trees, Point32 tree )
{
    sc_map_get_32( trees, tree.p32 );
    return sc_map_found( trees );
}

void print_tree( Point32 tree )
{
    printf( "Tree @ (%3d, %3d)\n",
            tree.rc.r,
            tree.rc.c );
}

void print_trees_array( struct sc_array_32* trees )
{
    Point32 tree;

    sc_array_foreach(trees, tree.p32) {
        print_tree(tree);
    }
}

void print_trees( struct sc_map_32* trees )
{
    Point32 tree;
    sc_map_foreach_key( trees, tree.p32 ) {
        print_tree(tree);
    }
}

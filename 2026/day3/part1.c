#include "solver.h"
#include "util.h"
#include "day_helpers.h"

#include "sc_map.h"
#include "sc_array.h"

//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

int gBounds;

struct sc_map_32 trees;
struct sc_map_32v trees_by_row;

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
    sc_map_init_32( &trees, 0, 0 );
    sc_map_init_32v( &trees_by_row, 0, 0 );
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );

    static int row = 0;
    gBounds = strlen(line);

    // Keep track of all trees by row, so that we can quickly search through
    // combinations within the row. Initialize on first occurence
    struct sc_array_32* row_array = NULL;

    for( int c = 0; c < gBounds; c++ )
    {
        if( line[c] != kTREE ) {
            continue;
        }

        Point32 tree = (Point32) {.rc.r = row, .rc.c = c };
        insert_tree( &trees, tree );

        if( row_array == NULL ) {
            row_array = malloc( sizeof(struct sc_array_32) );
            sc_array_init( row_array );
            sc_map_put_32v( &trees_by_row, row, row_array );
        }

        sc_array_add( row_array, tree.p32 );
    }

    row++;
}

bool is_square( struct sc_map_32* trees, Point32 t1, Point32 t2 )
{
    int delta = t2.rc.c - t1.rc.c;
    if( delta < 0 ) delta = -delta;

    Point32 t3 = (Point32) { .rc.r = t1.rc.r + delta, .rc.c = t1.rc.c };
    Point32 t4 = (Point32) { .rc.r = t1.rc.r + delta, .rc.c = t2.rc.c };

    sc_map_get_32( trees, t3.p32 );
    if( !sc_map_found( trees ) )
        return false;

    sc_map_get_32( trees, t4.p32 );
    if( !sc_map_found( trees ) )
        return false;

    return true;
}

void SOLVER_PrintSolution( void )
{
    uint32_t row;
    struct sc_array_32 *list;
    int nsquares = 0;

    sc_map_foreach( &trees_by_row, row, list ){
        Point32 t1, t2;
        sc_array_foreach_comb( list, t1.p32, t2.p32 ) {
            if( is_square( &trees, t1, t2 ) ) {
                nsquares ++;
            }
        }
    }

    printf( "\n%d\n", nsquares );
}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

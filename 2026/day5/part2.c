#include "solver.h"
#include "util.h"
#include "day_helpers.h"
#include "sc_array.h"
#include "sc_map.h"

//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

struct sc_array_ptr buttons;
struct sc_map_int numbers;
struct sc_map_int numbers_in;

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
    sc_array_init( &buttons );
    sc_map_init_int( &numbers, 0, 0 );
    sc_map_init_int( &numbers_in, 0, 0 );
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );

    parse_buttons( line, &buttons );
}

void SOLVER_PrintSolution( void )
{
    // Start with number 0 always
    sc_map_put_int( &numbers_in, 0, 0 );

    int num;
    Button *button;

    // If the quantity of new numbers doesn't increase,
    // then we've found them all
    ui oldBagSize = 0;

    // Arbitrary upper bound; loop should exit sooner
    for( int i = 0; i < 10000; i++ )
    {
        // For each number in 'numbers_in', press all the buttons in sequence
        // and store the resulting number
        sc_map_foreach_key( &numbers_in, num ) {
            sc_array_foreach( &buttons, button ) {
                int newValue = press_button( num, button );
                if( ndigs(newValue) <= 4 ){
                    sc_map_put_int( &numbers, newValue, 0 );
                }
            }
        }

        // Copy all new numbers into the 'numbers_in'
        sc_map_foreach_key( &numbers, num ) {
            sc_map_put_int( &numbers_in, num, 0 );
        }

        if( sc_map_size_int(&numbers) == oldBagSize ){
            break;
        }

        printf( "iter %d\n", i );
        oldBagSize = sc_map_size_int(&numbers);
    }

    ull sum = 0;
    sc_map_foreach_key( &numbers, num ) {
        //printf( "Got %d\n", num );
        sum += num;
    }
    printf( "Total: %lld\n", sum );

}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

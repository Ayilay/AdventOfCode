#include "solver.h"
#include "util.h"

#include "day_helpers.h"

//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

ull total = 0;

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );

    for( size_t min = 1; min <= strlen(line); min++ ) {
        if( seq_possible( line, line, min ) ) {
            total += min;
            printf( "%3ld is min for seq %s\n", min, line );
            return;
        }
    }

    printf( "fatal: Min not found for %s\n", line );
    abort();
}

void SOLVER_PrintSolution( void )
{
    printf("%llu\n", total);
}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

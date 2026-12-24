#include "solver.h"
#include "util.h"

#include "day_helpers.h"

//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

// Should be plenty...
char full_line[100000];

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );

    strcat( full_line, line );
}

void SOLVER_PrintSolution( void )
{
    for( size_t min = 1; min <= strlen(full_line); min++ ) {
        if( seq_possible( full_line, full_line, min ) ) {
            printf( "%3ld\n", min);
            return;
        }
    }

    printf( "fatal: Min not found for %s\n", full_line );
    abort();
}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

#include "solver.h"
#include "util.h"

#include "day_helpers.h"

//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

//--------------------------------------------------------------------------------
//  App Logic
//--------------------------------------------------------------------------------

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );
    char* waypoint = line;
    char current = 'r';

    int dist = 0;
    while( *waypoint ){
        dist += dist_to_next(current, *waypoint);

        current = *waypoint;
        waypoint++;
    }

    printf("%d\n", dist);
}

void SOLVER_PrintSolution( void )
{
}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

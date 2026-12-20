#include "solver.h"
#include "util.h"

#include "day_helpers.h"

//--------------------------------------------------------------------------------
//  Private State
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

    int dist = max_dist(line);
    printf("%d\n", dist);
}

void SOLVER_PrintSolution( void )
{
}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

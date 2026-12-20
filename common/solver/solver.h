#pragma once

#ifndef NVERBOSE
#define VERBOSE( ... )  printf( __VA_ARGS__ )
#else
#define VERBOSE( ... ) // NOTHING
#endif

#ifndef NINFO
#define INFO( ... )  printf( __VA_ARGS__ )
#else
#define INFO( ... ) // NOTHING
#endif

// Must be defined by app; called by SOLVER_body
void SOLVER_Init( void );
void SOLVER_ProcessLine( char* );
void SOLVER_PrintSolution( void );

// Must be called by app, pass in args from main
int SOLVER_body( int, char** );

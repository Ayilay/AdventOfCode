#include "solver.h"
#include "util.h"
#include "sc_str.h"

#include "day_helpers.h"

//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

typedef struct {
    char* buffer;
    ui len;

    // Problem params
    char* seed;
    ui start;
    ui pwlen;
} Context;

Context gCtx;

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
    memset( &gCtx, 0, sizeof(gCtx) );
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );
    static int whichLine = 0;

    switch( whichLine ) {
        case 0:
            line = strchr(line, ' ');
            line++;
            gCtx.seed = strdup(line);
            break;
        case 1:
            line = strchr(line, ' ');
            line++;
            line = strchr(line, ' ');
            line++;
            gCtx.start = atoi(line);
            break;
        case 2:
            line = strchr(line, ' ');
            line++;
            line = strchr(line, ' ');
            line++;
            gCtx.pwlen = atoi(line);
            break;
        default:
            abort();
            break;
    }

    whichLine++;
}

void processN( Context *ctx, ui N )
{
    assert( N > 0 );

    for( ui i = 0; i < N; i++ )
    {
        char c = ctx->buffer[ N + i - 1 ];
        ctx->buffer[ ctx->len + N - i - 1 ] = c;
    }

    ctx->len += N;
}

void SOLVER_PrintSolution( void )
{
    // Crude heuristic size
    gCtx.buffer = malloc(gCtx.start*2 + gCtx.len);

    strcpy( gCtx.buffer, gCtx.seed );
    gCtx.len = strlen(gCtx.seed);

    ui N = 1;
    while( gCtx.len < (gCtx.start + gCtx.pwlen )) {
        //printf( "Step %d\n", N );
        processN( &gCtx, N );

        char* password = sc_str_create_len( gCtx.buffer, gCtx.len );
        printf( "%s\n", password );
        sc_str_destroy( &password );

        N++;
    }

    char* password = sc_str_create_len( &gCtx.buffer[gCtx.start-1], gCtx.pwlen );
    printf( "password:\n" );
    printf( "%s\n", password );
}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

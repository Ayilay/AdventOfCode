#include "solver.h"
#include "util.h"

#include "sc_map.h"

//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

struct sc_map_int freqs;

typedef struct {
    int freq;
    int val;
} Elem;

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
    sc_map_init_int(&freqs, 0, 0);
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );

    int item = atol(line);
    int freq = sc_map_get_int(&freqs, item);

    if( !sc_map_found(&freqs) )
    {
        freq = 1;
    }
    else 
    {
        freq ++;
    }

    sc_map_put_int(&freqs, item, freq);
}

// Part 1
int elem_compar( const void* a, const void* b )
{
    assert(a);
    assert(b);

    return ((Elem*)a)->freq < ((Elem*)b)->freq;

}

// Part 2
int elem_compar_least( const void* a, const void* b )
{
    assert(a);
    assert(b);

    return ((Elem*)a)->freq > ((Elem*)b)->freq;

}

void SOLVER_PrintSolution( void )
{
    int key, value;

    int nmemb = sc_map_size_int(&freqs);
    int smemb = sizeof(Elem);
    Elem* elements = calloc(nmemb, smemb);
    assert(elements);
    assert(nmemb >= 3);

    int index = 0;
    sc_map_foreach(&freqs, key, value) {
        printf("val = %d, freq = %d\n", key, value);
        elements[index++] = (Elem) {.freq=value, .val=key};
    }

    ull accum = 1;
    printf("\n");
    qsort(elements, nmemb, smemb, elem_compar_least);
    for( int i = 0; i < 3; i++ ){
        Elem elem = elements[i];
        printf("freq = %d, val = %d\n", elem.freq, elem.val);
        accum *= elem.val;
    }

    printf("\n");
    printf("%llu\n", accum);

    free(elements);
}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

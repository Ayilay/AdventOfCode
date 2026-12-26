#pragma once

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include <assert.h>
#include <stdlib.h>

typedef unsigned long long ull;
typedef   signed long long sll;
typedef unsigned int ui;

// Sufficient for 16K row*column grids
typedef union {
    struct {
        uint16_t r;
        uint16_t c;
    } rc;

    uint32_t p32;
} Point32;

void rmnewl( char* s );
int  ndigs( ull n );
int  digit( ull n, ull which );
ull  gcd( ull u, ull v );
ull  lcm( ull u, ull v );
int  ctz( ull n);
ull  intpow10( ull n );

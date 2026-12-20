#pragma once

#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <assert.h>
#include <stdlib.h>

typedef unsigned long long ull;
typedef   signed long long sll;
typedef unsigned int ui;

void rmnewl( char* s );
int  ndigs( ull n );
ull  gcd( ull u, ull v );
ull  lcm( ull u, ull v );
int  ctz( ull n);


#pragma once

#include "sc_array.h"

typedef enum {
    kAppend,
    kMultiply,
    kDivide,
    kReplace,
    kOctal,
    kBackspace,
} ButtonType;

typedef struct {
    ButtonType eType;
    int d1;
    int d2;
} Button;

void parse_buttons( char* line, struct sc_array_ptr* arr );
void parse_button( const char* button, Button* b );
void print_button( Button* button );
int press_button( int orig, Button* button );

int replace( int value, int a, int b );
int toOctal( int value );

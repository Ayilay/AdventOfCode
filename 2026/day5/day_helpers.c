#include <assert.h>

#include "day_helpers.h"
#include "util.h"
#include "sc_array.h"

void parse_buttons( char* line, struct sc_array_ptr* arr )
{
    Button* butt;

    char* tok = strtok( line, " " );
    while( tok ) {
        butt = malloc( sizeof(*butt) );
        parse_button( tok, butt );
        sc_array_add( arr, butt );

        tok = strtok( NULL, " " );
    }
}

void parse_button( const char* button, Button* b )
{
    assert( b );
    assert( *button == '[' );
    button ++;

    switch( *button ) {
        case 'o':
            b->eType = kOctal;
            break;
        case 'b':
            b->eType = kBackspace;
            break;
        case '*':
            b->eType = kMultiply;
            b->d1 = button[1]-'0';
            break;
        case '/':
            b->eType = kDivide;
            b->d1 = button[1]-'0';
            break;
        default:
            if( strlen(button) == 2 ){
                b->eType = kAppend;
                b->d1 = button[0]-'0';
            } else {
                assert(strlen(button)>=3);
                b->eType = kReplace;
                b->d1 = button[0]-'0';
                b->d2 = button[3]-'0';
            }
            break;
    }
}

void print_button( Button* button )
{
    switch( button->eType )
    {
        case kAppend:
            printf( "[%d]\n", button->d1 );
            break;
        case kMultiply:
            printf( "[*%d]\n", button->d1 );
            break;
        case kDivide:
            printf( "[/%d]\n", button->d1 );
            break;
        case kReplace:
            printf( "[%d->%d]\n", button->d1, button->d2 );
            break;
        case kOctal:
            printf( "[oct]\n" );
            break;
        case kBackspace:
            printf( "[bksp]\n" );
            break;
    }
}

static int append( int a, int b )
{
    assert( a < 10 );
    assert( b < 10 );

    return (a*10) + b;
}

int replace( int value, int old, int new )
{
    int nDigits = ndigs(value);
    for( int i = 0; i < nDigits; i++ )
    {
        if( digit(value, i) != old )
            continue;

        value -= old * intpow10(i);
        value += new * intpow10(i);
    }

    return value;
}

int toOctal( int value )
{
    int octal = 0;
    int place = 1;

    while (value > 0) {
        octal += (value % 8) * place;
        value /= 8;
        place *= 10;
    }

    return octal;
}

int press_button( int orig, Button* button )
{
    assert(button);

    switch( button->eType )
    {
        case kAppend:
            return (orig*10) + button->d1;
            break;

        case kMultiply:
            return orig * button->d1;

        case kDivide:
            return orig / button->d1;

        case kReplace:
            return replace( orig, button->d1, button->d2 );

        case kOctal:
            return toOctal( orig );

        case kBackspace:
            return orig / 10;
    }

    abort();
    return -1;
}

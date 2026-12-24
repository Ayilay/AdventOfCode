#include <string.h>

#include "day_helpers.h"
#include "util.h"

bool streq_wild( const char* s1, const char* s2, ui len )
{
    // Loop until len exhausted or either string terminator is reached
    while( *s1 && *s2 && len > 0 )
    {
        if( *s1 == '?' || *s2 == '?' )
            goto end;
        if( *s1 != *s2 )
            return false;

        end:
        s1++;
        s2++;
        len--;
    }

    return true;
}

// Compare s1 and s2 char-by-char. If any non-wild characters in s1
// overlap on wild characteres on s2 at the same index, replace it in s2
// with the concrete character from s1
bool streq_wild_modify( const char* s1, char* s2, ui len )
{
    // Loop until len exhausted or either string terminator is reached
    while( *s1 && *s2 && len > 0 )
    {
        if( *s1 == '?' && *s2 == '?' )
            goto end;

        if( *s2 == '?' ) {
            *s2 = *s1;
            goto end;
        }

        if( *s1 == '?' )
            goto end;

        if( *s1 != *s2 )
            return false;

        end:
        s1++;
        s2++;
        len--;
    }

    return true;
}

// Pre: line MUST be null terminated
// Pre: substr MIGHT not be null-terminated, use 'len'
bool seq_possible( const char* line, char* substr, int len )
{
    bool matched = true;

    // Modifiable buffer; wildcards in substr will be replaced with
    // concrete characters while it's compared over 'line'
    char* substr_buf = strdup( substr );

    int totlen = strlen(line);
    while( totlen > 0 ){
        if( !streq_wild_modify( line, substr_buf, len ) ){
            matched = false;
            break;
        }

        line += len;
        totlen -= len;
    }

    free( substr_buf );
    return matched;
}

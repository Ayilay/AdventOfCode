#include "day_helpers.h"
#include "util.h"
#include "string.h"
#include "stdbool.h"
#include "assert.h"

#define kMaxWaypoint  256 // ASCII-max

const char kOptions[] = "roygbv";

int ord(char this)
{
    switch(this) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;

        default: assert(0);
    }
    return 0;
}

int dist_to_next(char this, char next)
{
    int dist = ord(next) - ord(this);
    if( dist <= 0 )
        dist += 6;

    return dist;
}

// Precondition: freqs has at least one waypoint
char next_max(int freqs[], char current)
{
    int max = 0;
    char max_c = 0;

    for( ull i = 0; i < strlen(kOptions); i++) {
        if( freqs[(int) kOptions[i]] == 0 )
            continue;

        int dist = dist_to_next(current, kOptions[i]);
        if( dist > max ){
            max = dist;
            max_c = kOptions[i];
        }
    }

    return max_c;
}

bool more_waypoints(int freqs[])
{
    for( ull i = 0; i < strlen(kOptions); i++) {
        if( freqs[(int) kOptions[i]] != 0 )
            return true;
    }

    return false;
}

int max_dist(const char* waypoints)
{
    int freqs[kMaxWaypoint] = { 0 };

    while( *waypoints ){
        freqs[(int) *waypoints]++;
        waypoints++;
    }

    int dist = 0;
    char current = 'r';
    char next;
    while( more_waypoints(freqs) ){
        next = next_max(freqs, current);
        dist += dist_to_next(current, next);
        freqs[(int) next] --;
        current = next;
    }

    return dist;
}


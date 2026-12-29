#pragma once

#include <stdbool.h>
#include "sc_map.h"

typedef enum {
    kTypeAbsolute,  // A is at x,y
    kTypeRelative,  // B is +17,-161 from A
    kTypeBetween,   // D is between E and B
} PointType;

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    char* name;
    PointType eType;
    bool  known;    // True if coord of this point is fully resolved
    Coord coord;    // Always valid if known == true

    // For relative/between points. No longer needed after this point coord
    // is known
    char* p1;
    char* p2;
} Point;

Coord to_coord( const char* strcoord );
bool coord_eq( Coord* p1, Coord* p2 );
bool is_coord( const char* strcoord );

void resolve_between( struct sc_map_sv* points, Point* point );
void resolve_from( struct sc_map_sv* points, Point* point );
Coord extact_coord( struct sc_map_sv* points, const char* coordstr );

void print_point( Point* point );
void print_point_if_known( Point* point );

#include "day_helpers.h"
#include "util.h"

Coord to_coord( const char* strcoord_orig )
{
    assert(strcoord_orig);
    char* strcoord = strdup(strcoord_orig);

    Coord c;

    char* tok = strtok( strcoord, "," );
    assert(tok);
    c.x = atoi(tok);

    tok = strtok( NULL, "," );
    assert(tok);
    c.y = atoi(tok);

    free(strcoord);

    return c;
}

bool coord_eq( Coord* p1, Coord* p2 )
{
    return memcmp(p1, p2, sizeof(Point) );
}

bool is_coord( const char* strcoord )
{
    assert(strcoord);

    const char* p = strpbrk( strcoord, "+-0123456789" );
    return (p != NULL) && (p[0] == strcoord[0]);
}

Coord extract_coord( struct sc_map_sv* points, const char* coordstr )
{
    if( is_coord(coordstr) )
        return to_coord(coordstr);

    Point* p = sc_map_get_sv( points, coordstr );
    assert( sc_map_found(points) );
    assert( p->known );

    return p->coord;
}

// Pre: point->p1 and p2 must be fully resolved
void resolve_between( struct sc_map_sv* points, Point* point )
{
    assert(point);

    Coord c1 = extract_coord(points, point->p1);
    Coord c2 = extract_coord(points, point->p2);

    point->coord.x = (c1.x + c2.x) / 2;
    point->coord.y = (c1.y + c2.y) / 2;
    point->known = true;
}

// Pre: point->p1 must be fully resolved
void resolve_from( struct sc_map_sv* points, Point* point )
{
    assert(point);

    Coord delta = extract_coord(points, point->p1);
    Coord anchor = extract_coord(points, point->p2);

    point->coord.x = delta.x + anchor.x;
    point->coord.y = delta.y + anchor.y;
    point->known = true;
}

void print_point( Point* point )
{
    if( point->known ){
        printf("%s @ %d,%d\n", point->name, point->coord.x, point->coord.y );
    }
    else {
        switch( point->eType ){
            case kTypeRelative:
                printf( "%s is %s from %s\n", point->name, point->p1, point->p2 );
                break;
            case kTypeBetween:
                printf( "%s is between %s and %s\n", point->name, point->p1, point->p2 );
                break;
            default:
                abort();
                break;
        }
    }
}


void print_point_if_known( Point* point )
{
    if( point->known ){
        printf("%d,%d\n", point->coord.x, point->coord.y );
    }
}

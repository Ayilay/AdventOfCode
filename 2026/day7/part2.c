#define NINFO
#include "solver.h"
#include "util.h"

#include "day_helpers.h"
#include "sc_map.h"
#include "sc_queue.h"


//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

struct sc_map_sv points;

static bool is_bogus( const char* name )
{
    assert(name);

    // By this point, ALL known points are in the bag
    // Any that are not are bogus
    Point* p = sc_map_get_sv( &points, name );
    return !sc_map_found(&points);
}

static bool is_known( const char* name )
{
    assert(name);
    if( is_coord(name) )
        return true;

    Point* p = sc_map_get_sv( &points, name );
    if( !sc_map_found(&points) )
        return false;
    
    return p->known;
}

/*
 * If a point's coords are not known, check if its dependent points are known. If they are,
 * then resolve this point and update its coords.
 *
 * Do not recurse. Only check if immediate children are known, but do not attempt to
 * resolve them if they are not.
 */
static bool is_fully_resolved( Point* point )
{
    assert(point);

    if( point->known )
        return true;

    // Do *not* recurse. Only resolve point if the immediate deps are known
    switch(point->eType) {
        case kTypeBetween:
            if (is_known(point->p1) && is_known(point->p2)){
                resolve_between(&points, point);
                return true;
            }
            break;
        case kTypeRelative:
            if (is_known(point->p1) && is_known(point->p2)){
                resolve_from(&points, point);
                return true;
            }
            break;

        default:
            abort();
            break;
    }

    return false;
}

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
    // Keep the hashtable large and sparse
    sc_map_init_sv( &points, 2048, 50 );
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );

    Point* point = malloc(sizeof(Point));
    char* tok = strtok( line, " " );
    assert(tok);
    point->name = strdup( tok );

    tok = strtok( NULL, " " );
    assert(tok);
    if( 0 == strcmp( tok, "is-between" ) ){
        point->eType = kTypeBetween;

        tok = strtok( NULL, " " );
        assert(tok);
        point->p1 = strdup(tok);

        tok = strtok( NULL, " " );
        assert(tok);
        assert(0 == strcmp(tok, "and"));

        tok = strtok( NULL, " " );
        assert(tok);
        point->p2 = strdup(tok);
    }
    else if( 0 == strcmp( tok, "is-at" ) ){
        point->eType = kTypeAbsolute;

        // Coord of 'is-at' points is always known
        tok = strtok( NULL, " " );
        assert(tok);
        assert(is_coord(tok));
        point->coord = to_coord(tok);
        point->known = true;
    }
    else if( 0 == strcmp( tok, "is" ) ){
        point->eType = kTypeRelative;

        tok = strtok( NULL, " " );
        assert(tok);
        point->p1 = strdup(tok);

        tok = strtok( NULL, " " );
        assert(tok);
        assert(0 == strcmp(tok, "from"));

        tok = strtok( NULL, " " );
        assert(tok);
        point->p2 = strdup(tok);
    }
    else {
        printf( "point %s: unexpected token after point name: %s\n",
               point->name,
               tok );
        abort();
    }

    // Some points can be fully resolved from now
    is_fully_resolved( point );

    sc_map_put_sv( &points, point->name, point );
}

static void remove_bogus_points()
{
    // Should be enough
    for( int i = 0; i < 500; i++ ) {
        Point* point;
        sc_map_foreach_value(&points, point) {
            bool bogus_removed = false;
            if( point->p1 && !is_coord(point->p1) && is_bogus( point->p1 )) {
                sc_map_del_sv(&points, point->p1);
                bogus_removed = true;
            }
            if( point->p2 && !is_coord(point->p2) && is_bogus( point->p2 )) {
                sc_map_del_sv(&points, point->p2);
                bogus_removed = true;
            }

            if( bogus_removed )
                sc_map_del_sv(&points, point->name);
        }
    }
}


void SOLVER_PrintSolution( void )
{
    remove_bogus_points();

    struct sc_queue_ptr pointq;
    sc_queue_init( &pointq );

    Point* point;

    // Part2: We want ALL points, not just shovel-related ones
    sc_map_foreach_value(&points, point) {
        sc_queue_add_last( &pointq, point );
    }

    int iter = 0;

    while( sc_queue_size(&pointq) > 0 ){
        INFO( "queue size %ld\n", sc_queue_size(&pointq) );
        point = sc_queue_del_first(&pointq);

        INFO( "Trying %s\n", point->name );

        if( is_fully_resolved(point) ) {
            INFO( "%s is known, continuing\n", point->name );
            continue;
        }

        if( !is_coord(point->p1) && !is_known(point->p1) ) {
            if( is_bogus(point->p1) ){
                INFO("skipping %s with bogus dep %s\n",
                        point->name, point->p1 );
                continue;
            }
            INFO( "enqueing p1 %s\n", point->p1 );
            sc_queue_add_first( &pointq, sc_map_get_sv(&points, point->p1) );
        }
        if( !is_coord(point->p2)  && !is_known(point->p2) ) {
            if( is_bogus(point->p2) ){
                INFO("skipping %s with bogus dep %s\n",
                        point->name, point->p2 );
                continue;
            }
            INFO( "enqueing p2 %s\n", point->p2 );
            sc_queue_add_first( &pointq, sc_map_get_sv(&points, point->p2) );
        }

        // Add the current unknown point to the end of the queue to revisit in the future
        sc_queue_add_last( &pointq, point );
        INFO( "re-enqueing %s\n", point->name );

        if( iter++ == 10000 ){
            //printf("maxiter exhausted, aborting\n");
            //abort();
            break;
        }
    }

    sc_map_foreach_value(&points, point) {
        print_point_if_known(point);
    }

}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

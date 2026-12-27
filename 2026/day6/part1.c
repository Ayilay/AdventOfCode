#include "solver.h"
#include "util.h"
#include "sc_map.h"
#include "sc_queue.h"
#include "day_helpers.h"


//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

struct sc_map_intv nodes;

static Node* init_node( int num )
{
    Node* node = malloc( sizeof(*node) );
    memset( node, 0, sizeof(*node) );
    node->val = num;
    return node;
}

void add_neigh( Node* node, int neigh )
{
    assert( node );
    node->neigh[node->nneigh++] = neigh;
    assert( node->nneigh <= 4 );
}

void add_to_neigh( Node* node, int neigh )
{
    assert( node );
    Node* neigh_node = sc_map_get_intv( &nodes, neigh );
    if( !sc_map_found(&nodes) ){
        neigh_node = init_node( neigh );
        sc_map_put_intv( &nodes, neigh, neigh_node );
    }

    add_neigh( neigh_node, node->val );
}

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
    sc_map_init_intv(&nodes, 0, 0);
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );

    char* numstr = strtok(line, "-");
    int num = atoi(numstr);
    Node* node = sc_map_get_intv( &nodes, num );

    if( !sc_map_found(&nodes) ){
        node = init_node( num );
        sc_map_put_intv( &nodes, num, node );
    }

    numstr = strtok(NULL, ",");
    while(numstr) {
        num = atoi(numstr);
        add_neigh( node, num );
        add_to_neigh( node, num );

        numstr = strtok(NULL, ",");
    }
}

static void print_node( Node* node )
{
    assert(node);
    printf( "%4d [l %2d] connected to ", node->val, node->level );
    for( int i = 0; i < node->nneigh; i++ ){
        printf( "%d", node->neigh[i] );
        if( i+1 != node->nneigh )
            printf(", ");
    }
    printf("\n");
}

static int node_num_neigh( int nodeKey )
{
    Node* node = sc_map_get_intv( &nodes, nodeKey );
    assert(sc_map_found(&nodes));

    return node->nneigh;
}

static int node_level( int nodeKey )
{
    Node* node = sc_map_get_intv( &nodes, nodeKey );
    assert(sc_map_found(&nodes));

    return node->level;
}

static int node_visited( int nodeKey )
{
    Node* node = sc_map_get_intv( &nodes, nodeKey );
    assert(sc_map_found(&nodes));

    return node->visited;
}

void SOLVER_PrintSolution( void )
{
    struct sc_queue_ptr nodeq_storage;  // current ring level
    struct sc_queue_ptr nextq_storage;  // next ring level

    // Pointers so we can swap them quickly
    struct sc_queue_ptr *nodeq = &nodeq_storage;
    struct sc_queue_ptr *nextq = &nextq_storage;
    sc_queue_init( nodeq );
    sc_queue_init( nextq );

    Node* node;
    sc_map_foreach_value( &nodes, node ) {
        if( node->nneigh < 4 ) {
            sc_queue_add_last( nodeq, node );
            break;
        }
    }

    int numNodesLeft = sc_map_size_intv( &nodes );
    int currentLevel = 1;

    // Outer ring takes special setup
    printf("BEGIN nodes left: %d\n", numNodesLeft);
    while( sc_queue_size(nodeq) > 0 ) {
        node = sc_queue_del_first(nodeq);

        node->visited = true;
        node->level = currentLevel;
        numNodesLeft --;

        for( int i = 0; i < node->nneigh; i++ ) {
            Node* neigh = sc_map_get_intv(&nodes, node->neigh[i]); 
            if( neigh->visited )
                continue;

            // Perimeter node, visit on this round
            if( neigh->nneigh < 4 ){
                neigh->visited = true;
                neigh->level = currentLevel;
                sc_queue_add_last( nodeq, neigh );
            } else {
                // Internal node, visit on next round
                neigh->level = currentLevel+1;
                sc_queue_add_last( nextq, neigh );
            }
        }
    }

    // Inner rings are iterated-over in identical fashion
    // maxNode will contain the centermost node when we descend to the innermost ring
    Node* maxNode = NULL;
    int iter = 1;
    while( numNodesLeft > 1 ) {
        printf("[iter %d] nodes left: %d\n", iter++, numNodesLeft);
        currentLevel ++;
        void* tempq = nextq;
        nextq = nodeq;
        nodeq = tempq;

        while( sc_queue_size(nodeq) > 0 ) {
            node = sc_queue_del_first(nodeq);
            if( node->visited )
                continue;

            node->visited = true;
            node->level = currentLevel;
            numNodesLeft --;

            for( int i = 0; i < node->nneigh; i++ ) {
                Node* neigh = sc_map_get_intv(&nodes, node->neigh[i]); 
                if( neigh->visited )
                    continue;

                if( neigh->level == currentLevel ){
                    continue;
                } 
                else if( neigh->level == 0) {
                    maxNode = neigh;
                    neigh->level = currentLevel+1;
                    sc_queue_add_last( nextq, neigh );
                }
                else if( neigh->level == currentLevel+1 ){
                    continue;
                }
                else {
                    // unreachable; visited nodes are skipped
                    printf("fault: neigh node of level %d\n", neigh->level);
                    print_node( neigh );
                    abort();
                }
            }
        }
    }

    // sc_map_foreach_value( &nodes, node ) {
    //     print_node( node );
    // }

    assert( maxNode != NULL );
    printf( "center node:\n");
    print_node( maxNode );

}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

#include "solver.h"
#include "util.h"
#include <stdbool.h>

#include "day_helpers.h"

//--------------------------------------------------------------------------------
//  Private State
//--------------------------------------------------------------------------------

#define kMaxInsnCount  400
Instruction instructions[kMaxInsnCount];
int nInstr = 0;

//--------------------------------------------------------------------------------
//  API Functions
//--------------------------------------------------------------------------------

void SOLVER_Init( void )
{
}

void ParseInstruction( char* line, Instruction* insn )
{
    assert( insn );

    int offset;
    offset = strlen("acc = ");
    line += offset;

    char* endptr;
    if( 0 == strncmp(line, "acc +", strlen("acc +") )) {
        insn->insn = kAdd;

        line += strlen("acc + ");

        insn->operand = strtoll(line, &endptr, 10);
        assert(line != endptr);

        line = endptr;
    } else {
        insn->insn = kSub;
        insn->operand = strtoll(line, &endptr, 10);
        assert(line != endptr);

        line = endptr;

        line += strlen(" - acc");
        endptr = line;
    }

    // Line has conditional execution
    if( *endptr ) {
        insn->isCond = true;

        line += strlen(" if acc ");

        insn->condOperator = *line;

        line += strlen("> ");

        insn->condOperand = strtoll(line, &endptr, 10);
        assert(line != endptr);
    }
}

void PrintInstruction( Instruction *insn )
{
    assert( insn );
    if( insn->insn == kAdd ) {
        printf( "[ADD] acc += %lld", insn->operand );
        if( insn->isCond ) {
            printf( " [if acc %c %lld]", insn->condOperator, insn->condOperand );
        }
        printf( "\n" );
    }
    else if( insn->insn == kSub ) {
        printf( "[SUB] acc = %lld - acc", insn->operand );
        if( insn->isCond ) {
            printf( " [if acc %c %lld]", insn->condOperator, insn->condOperand );
        }
        printf( "\n" );
    }
    else {
        abort();
    }
}

bool IsCondTrue( sll accum, Instruction *insn )
{
    switch( insn->condOperator ) {
        case kGreaterThan:
            return accum > insn->condOperand;
        case kLessThan:
            return accum < insn->condOperand;
        default:
            printf( "Unknown cond operator %d (%c)\n", insn->condOperator, insn->condOperator );
            abort();
            return false;
    }

}

sll ApplyOperation( sll accum, Instruction *insn )
{
    sll result;
    switch( insn->insn ) {
        case kAdd:
            result = accum + insn->operand;
            break;
        case kSub:
            result = insn->operand - accum;
            break;
        default:
            printf( "Unknown op type %d (%c)\n", insn->insn, insn->insn );
            abort();
            return 0;
    }

    return result;
}

sll ExeInstruction( sll accum, Instruction *insn )
{
    assert(insn);

    if( ! insn->isCond ) {
        return ApplyOperation( accum, insn );
    }

    if( IsCondTrue( accum, insn ) ) {
        return ApplyOperation( accum, insn );
    } else {
        return accum;
    }
}

void SOLVER_ProcessLine( char* line )
{
    rmnewl( line );

    Instruction instruction;
    memset( &instruction, 0, sizeof(instruction) );

    ParseInstruction( line, &instruction );

    instructions[ nInstr++ ] = instruction;
    assert( nInstr < kMaxInsnCount );
}

void SOLVER_PrintSolution( void )
{
    sll accum = 2026;
    for( int i = 0; i < nInstr; i++ ) {
        accum = ExeInstruction( accum, &instructions[i] );
    }

    printf( "%lld\n", accum );
}

int main( int argc, char* argv[] )
{
    SOLVER_body( argc, argv );
}

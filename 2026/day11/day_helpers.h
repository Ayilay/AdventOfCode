#pragma once

#include "util.h"
#include <stdbool.h>

typedef enum {
    kGreaterThan = '>',
    kLessThan    = '<',
} Operator;

typedef enum {
    kAdd,
    kSub,
} InstructionType;

typedef struct {
    InstructionType insn;
    sll operand;

    bool isCond;
    Operator condOperator;
    sll condOperand;
} Instruction;


#pragma once

#include <stdbool.h>

typedef struct {
    int neigh[4];
    int nneigh;
    int val;
    int level;      // 0: not defined. 1: outermost, 2: next inner etc
    bool visited;
} Node;



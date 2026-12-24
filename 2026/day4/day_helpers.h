#pragma once

#include <stdbool.h>
#include "util.h"

bool streq_wild( const char* s1, const char* s2, ui len );
bool seq_possible( const char* line, char* substr, int len );

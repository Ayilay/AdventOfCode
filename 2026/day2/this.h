#pragma once

#include "stdbool.h"

int ord(char this);
int dist_to_next(char this, char next);
int max_dist(const char* waypoints);

// Technically Private but need for unit test
bool more_waypoints(int freqs[]);
char next_max(int freqs[], char current);

#pragma once

#include "config.h"

typedef struct Tower {
  int discs[MAX_DISC];
  int top;
} tower_t;

extern tower_t towers[NUM_TOWERS];
extern int selected_tower;

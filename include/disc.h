#pragma once

#include "towers.h"

extern int num_discs;

void push_disc(tower_t *tower, int disco);
int pop_disc(tower_t *tower);
int peek_disc(const tower_t *tower);
void move_disc(tower_t *from, tower_t *to);

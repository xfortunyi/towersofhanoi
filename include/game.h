#pragma once
#include "towers.h"
#include <stdbool.h>

extern int movements;

void init_game(int n);
void init_colors();
void draw_screen();
void draw_tower(const tower_t *tower, int tower_idx, int start_x, int start_y);
void draw_disc(int y, int x, int size, int color);
int win_game();
bool is_movement_valid(const tower_t *from, const tower_t *to);

#include "game.h"
#include "towers.h"

int num_discs;

void push_disc(tower_t *tower, int disc) { tower->discs[++tower->top] = disc; }

int pop_disc(tower_t *tower) {
  if (tower->top < 0)
    return -1;
  return tower->discs[tower->top--];
}

int peek_disc(const tower_t *tower) {
  if (tower->top < 0)
    return -1;
  return tower->discs[tower->top];
}

void move_disc(tower_t *from, tower_t *to) {
  int disc = pop_disc(from);
  if (disc == -1) {
    return;
  }
  push_disc(to, disc);
  movements++;
}

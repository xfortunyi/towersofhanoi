#include "game.h"
#include "config.h"
#include "disc.h"
#include "towers.h"
#include <ncurses.h>

int movements = 0;

void init_game(int n) {
  num_discs = n;
  movements = 0;
  selected_tower = -1;

  // Inicializar towers vacías
  for (int i = 0; i < NUM_TOWERS; i++) {
    towers[i].top = -1;
  }

  // Colocar todos los discos en la primera tower
  for (int i = n - 1; i >= 0; i--) {
    towers[0].discs[++towers[0].top] = i + 1;
  }
}

void draw_screen() {
  clear();

  int max_y, max_x;
  getmaxyx(stdscr, max_y, max_x);

  int start_y = max_y - 5;
  int spacing = max_x / 4;

  // Título
  attron(COLOR_PAIR(8) | A_BOLD);
  mvprintw(1, (max_x - 18) / 2, "TOWERS OF HANOI");
  attroff(COLOR_PAIR(8) | A_BOLD);

  mvprintw(3, 2, "Movements: %d", movements);
  mvprintw(4, 2, "Minimum possible: %d", (1 << num_discs) - 1);

  // Instructions
  mvprintw(max_y - 2, 2, "Pulse 1-3 to select tower | Q to exit | R to reset");

  if (selected_tower >= 0) {
    attron(COLOR_PAIR(8));
    mvprintw(6, 2, "Tower %d selected - choose destination",
             selected_tower + 1);
    attroff(COLOR_PAIR(8));
  }

  // Drow towers
  for (int i = 0; i < NUM_TOWERS; i++) {
    draw_tower(&towers[i], i, spacing * (i + 1), start_y);
  }

  if (win_game()) {
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(max_y / 2, (max_x - 20) / 2, "Congrats!");
    mvprintw(max_y / 2 + 1, (max_x - 30) / 2, "Completed in %d movements",
             movements);
    attroff(COLOR_PAIR(2) | A_BOLD);
  }

  refresh();
}

void draw_tower(const tower_t *tower, int tower_idx, int start_x, int start_y) {
  int tower_height = num_discs + 2;

  // Draw "stick"
  attron(COLOR_PAIR(7));
  for (int i = 0; i < tower_height; i++) {
    mvaddch(start_y - i, start_x, '|');
  };

  // Draw "base"
  for (int i = -MAX_DISC; i <= MAX_DISC; i++) {
    mvaddch(start_y + 1, start_x + i, '=');
  };

  attroff(COLOR_PAIR(7));

  // Tower number
  if (selected_tower == tower_idx) {
    attron(COLOR_PAIR(8) | A_BOLD);
    mvprintw(start_y + 2, start_x - 1, "[%d]", tower_idx + 1);
    attroff(COLOR_PAIR(8) | A_BOLD);
  } else {
    mvprintw(start_y + 2, start_x - 1, "[%d]", tower_idx + 1);
  }

  // Draw the discs
  for (int level = 0; level <= tower->top; level++) {
    //    int disc_index = tower->top-level;
    int disc_size = tower->discs[level];
    int color = disc_size % 6 + 1;

    draw_disc(start_y - level, start_x, disc_size, color);
  }
};

void draw_disc(int y, int x, int size, int color) {
  int width = size * 2 + 1;
  attron(COLOR_PAIR(color));
  for (int i = 0; i < width; i++) {
    mvaddch(y, x - size + i, '=');
  };
  attroff(COLOR_PAIR(color));
};

void init_colors() {
  start_color();
  init_pair(1, COLOR_RED, COLOR_BLACK);
  init_pair(2, COLOR_GREEN, COLOR_BLACK);
  init_pair(3, COLOR_YELLOW, COLOR_BLACK);
  init_pair(4, COLOR_BLUE, COLOR_BLACK);
  init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
  init_pair(6, COLOR_CYAN, COLOR_BLACK);
  init_pair(7, COLOR_WHITE, COLOR_BLACK);
  init_pair(8, COLOR_YELLOW, COLOR_BLACK);
};

int win_game() { return towers[2].top == num_discs - 1; }

bool is_movement_valid(const tower_t *from, const tower_t *to) {
  if (!from || !to)
    return false;

  if (from->top < 0)
    return false;

  if (to->top < 0)
    return true;

  return peek_disc(from) < peek_disc(to);
}

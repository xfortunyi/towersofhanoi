#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "disc.h"
#include "game.h"
#include "towers.h"

int main() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  if (has_colors()) {
    init_colors();
  }

  echo();
  mvprintw(10, 10, "How many discs do you want (%d-%d): ", MIN_DISC, MAX_DISC);
  refresh();
  scanw("%d", &num_discs);

  if (num_discs < MIN_DISC)
    num_discs = MIN_DISC;
  if (num_discs > MAX_DISC)
    num_discs = MAX_DISC;

  noecho();

  init_game(num_discs);

  int ch;
  while ((ch = getch()) != 'q' && ch != 'Q') {
    if (ch == 'r' || ch == 'R') {
      init_game(num_discs);
    } else if (ch >= '1' && ch <= '3') {
      int tower = ch - '1';

      if (selected_tower == -1) {
        if (towers[tower].top >= 0) {
          selected_tower = tower;
        }
      } else {
        if (is_movement_valid(&towers[selected_tower], &towers[tower])) {
          move_disc(&towers[selected_tower], &towers[tower]);
        }
        selected_tower = -1;
      }
    } else if (ch == 27) { // ESC
      selected_tower = -1;
    }

    draw_screen();
  }

  endwin();
  return 0;
}

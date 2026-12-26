#include <ncurses.h>

#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

#include <time.h>

int main(void) {
  srand((unsigned int)time(NULL));

  initscr();
  nodelay(stdscr, true);

  if (!has_colors()) {
    endwin();
    return 1;
  }

  start_color();
  use_default_colors();

  init_pair(1, COLOR_RED, -1);
  init_pair(2, COLOR_GREEN, -1);
  init_pair(3, COLOR_YELLOW, -1);
  init_pair(4, COLOR_BLUE, -1);
  init_pair(5, COLOR_MAGENTA, -1);
  init_pair(6, COLOR_CYAN, -1);

  init_pair(7, -1, COLOR_RED);
  init_pair(8, -1, COLOR_GREEN);
  init_pair(9, -1, COLOR_YELLOW);
  init_pair(10, -1, COLOR_BLUE);
  init_pair(11, -1, COLOR_MAGENTA);
  init_pair(12, -1, COLOR_CYAN);

  init_pair(13, COLOR_BLACK, COLOR_RED);
  init_pair(14, COLOR_BLACK, COLOR_GREEN);
  init_pair(15, COLOR_BLACK, COLOR_YELLOW);
  init_pair(16, COLOR_BLACK, COLOR_BLUE);
  init_pair(17, COLOR_BLACK, COLOR_MAGENTA);
  init_pair(18, COLOR_BLACK, COLOR_CYAN);

  while (true) {
    int rl = 1 + rand() % (LINES - 1 + 1);
    int rc = 1 + rand() % (COLS - 1 + 1);
    int color = 1 + rand() % 18;
    char c = 33 + rand() % 126;

    attron(COLOR_PAIR(color));
    mvaddch(rl, rc, c);
    attroff(COLOR_PAIR(color));

    refresh();
    
    usleep(100000);
  }

  endwin();
  return 0;
}

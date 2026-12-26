#include <ncurses.h>

#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

#include <time.h>
#include <signal.h>

void cleanup(int sig) {
  (void)sig;

  endwin();
  exit(EXIT_SUCCESS);
}

void rainbow(void) {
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
}

void red(void) {
  while (true) {
    attron(COLOR_PAIR(1));

    for (int rl = 0; rl < LINES; rl++) {
      for (int rc = 0; rc < COLS; rc += 6) {
        for (int i = 0; i < 4 && rc + i < COLS; i++) {
          char c = 33 + rand() % 94;
          mvaddch(rl, rc + i, c);

          refresh();
        }
      }
    }

    attroff(COLOR_PAIR(1));
    napms(1000);

    usleep(100000);
  }
}

void green_framebuffer(void) {
  while (true) {
    for (int rl = 0; rl < LINES; rl++) {
      for (int rc = 0; rc < COLS; rc++) {
        attron(COLOR_PAIR(14));
        mvaddch(rl, rc, '$');
        attroff(COLOR_PAIR(14));

        refresh();
      }
    }

    sleep(10);
  }
}

void multicolored(void) {
  while (true) {
    int color = 13 + rand() % 6;
    attron(COLOR_PAIR(color));

    for (int rl = 0; rl < LINES; rl++) {
      for (int rc = 0; rc < COLS; rc += 2) {
        for (int i = 0; i < 1 && rc + i < COLS; i++) {
          mvaddch(rl, rc + i, '@');

          refresh();
        }
      }
    }

    attroff(COLOR_PAIR(color));

    napms(1000);
    usleep(100000);
  }
}

int main(void) {
  srand((unsigned int)time(NULL));
  int mode = 1 + rand() % 4;

  initscr();
  nodelay(stdscr, true);

  signal(SIGINT, cleanup);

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

  switch (mode) {
    case 1:
      rainbow();
      break;

    case 2:
      red();
      break;

    case 3:
      green_framebuffer();
      break;

    case 4:
      multicolored();
      break;

    default:
      break;
  }

  endwin();
  return 0;
}

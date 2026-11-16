#include <string.h>
#include <ncurses.h>
#include "interface.h"

struct Window {
  WINDOW *window;
  int height;
  int width;
  int y;
  int x;
};

struct Interface {
  Window library;
  Window playing;
};

void init_interface() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
}

void uninit_interface() {
  endwin();
}

// Testing function
void loop() {
  WINDOW *library = newwin(16, 50, (LINES / 2 - 16), (COLS / 2 - 25));
  WINDOW *playing = newwin(4, 50, (LINES / 2), (COLS / 2 - 25));
  box(library, 0, 0);
  box(playing, 0, 0);
  mvwprintw(library, 1, 43 / 2, "Testing");
  mvwhline(library, 2, 1, '-', 48);
  wrefresh(library);
  int key;
  while ((key = wgetch(library)) != 'q') {
    continue;
  } 
}

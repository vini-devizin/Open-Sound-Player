#include <stdlib.h>
#include <string.h>
#include <ncurses.h>
#include "interface.h"

typedef struct Window Window;

struct Window {
  WINDOW *window;
  int height;
  int width;
  int y;
  int x;
};

struct Interface {
  Window *library;
  Window *playing;
};

void init_screen() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
}

void uninit_screen() {
  endwin();
}

static Window *create_window(int height, int width, int y, int x) {
  Window *window = malloc(sizeof(Window));
  if (window == NULL) {
    return NULL;
  }
  window->window = newwin(height, width, y, x);
  window->height = height;
  window->width = width;
  window->y = y;
  window->x = x;
  return window;
}

Interface *create_interface() {
  Interface *interface = malloc(sizeof(Interface));
  if (interface == NULL) {
    return NULL;
  }
  interface->library = create_window(16, 50, (LINES / 2 - 16), (COLS / 2 - 25));
  interface->playing = create_window(4, 50, (LINES / 2), (COLS / 2 - 25));
  return interface;
}

static void free_window(Window *window) {
  delwin(window->window);
  free(window);
}

void free_interface(Interface *interface) {
  free_window(interface->library);
  free_window(interface->playing);
  free(interface);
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

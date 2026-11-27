#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ncurses.h>
#include "interface.h"

typedef struct Window Window;

struct Window {
  WINDOW *window;
  int height;
  int width;
  int y;
  int x;
  bool border;
};

struct Interface {
  Window *library;
  Window *playing;
  Window *commands;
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
  window->border = false;
  return window;
}

Interface *create_interface() {
  Interface *interface = malloc(sizeof(Interface));
  if (interface == NULL) {
    return NULL;
  }
  interface->library = create_window(16, 50, (LINES / 2 - 16), (COLS / 2 - 25));
  interface->playing = create_window(4, 50, (LINES / 2), (COLS / 2 - 25));
  interface->commands = create_window(3, 50, (LINES / 2 + 4), (COLS / 2 - 25));
  return interface;
}

static void free_window(Window *window) {
  delwin(window->window);
  free(window);
}

void free_interface(Interface *interface) {
  free_window(interface->library);
  free_window(interface->playing);
  free_window(interface->commands);
  free(interface);
}

static void refresh_interface(Interface *interface) {
  wrefresh(interface->library->window);
  wrefresh(interface->playing->window);
  wrefresh(interface->commands->window);
}

static void draw_border(Window *window) {
  if (!window->border) {
    box(window->window, 0, 0);
    window->border = true;
  }
}

static void draw_commands(Window *commands) {
    mvwprintw(commands->window, 1, 2, "[Enter] Select [Space] Pause [q] Quit");
}

void draw_interface(Interface *interface) {
  draw_border(interface->library);
  draw_border(interface->playing);
  draw_border(interface->commands);
  draw_commands(interface->commands);
  refresh_interface(interface);
}

// Testing function
void loop() {
  Interface *interface = create_interface();
  draw_interface(interface);
  int key;
  while ((key = wgetch(interface->library->window)) != 'q') {
    continue;
  }
  free_interface(interface);
}

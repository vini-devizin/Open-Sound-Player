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
  timeout(100);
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
  interface->library = create_window(14, 50, (LINES / 2 - 14), (COLS / 2 - 25));
  interface->playing = create_window(5, 50, (LINES / 2), (COLS / 2 - 25));
  interface->commands = create_window(4, 50, (LINES / 2 + 5), (COLS / 2 - 25));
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

int interface_input() {
  int key = getch();

  switch (key) {
    case ERR:
      return NO_INPUT;
    case '\n': 
      return INPUT_ENTER;
    case ' ':
      return INPUT_SPACE;
    case KEY_UP:
      return INPUT_UP;
    case KEY_DOWN:
      return INPUT_DOWN;
    case 'b':
      return INPUT_B;
    case 'n':
      return INPUT_N;
    case 'l':
      return INPUT_L;
    case 'q':
      return INPUT_Q;
  }
  
  return NO_INPUT;
}

static void move_up(int *selected_music, int *scroll_offset, size_t length) {
  if (*selected_music - 1 > 0) {
    *selected_music -= 1;
    if (*selected_music < *scroll_offset) {
      *scroll_offset -= 1;
    }
  } else {
    *selected_music = length;
    *scroll_offset = length - VISIBLE_ROWS + 1;
  }
}

static void move_down(int *selected_music, int *scroll_offset, size_t length) {
  if (*selected_music + 1 <= (int)length) {
    *selected_music += 1;
    if (*selected_music == *scroll_offset + VISIBLE_ROWS) {
      *scroll_offset += 1;
    }
  } else {
    *selected_music = 1;
    *scroll_offset = 1;
  }
}

void handle_move(int key, int *selected_music, int *scroll_offset, size_t length) {
  if (key == INPUT_UP) {
    move_up(selected_music, scroll_offset, length);
  } else {
    move_down(selected_music, scroll_offset, length);
  }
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

static void clear_line(WINDOW *window, int line) {
  mvwhline(window, line, 1, ' ', 48);
}

static void draw_progress_bar(WINDOW *window, int line, int bar_width, int time, int duration) {
  int progress = (time * 100) / duration;
  int filled = (progress * bar_width) / 100;
  mvwprintw(window, line, 2, "[");
  for (int i = 0; i < bar_width; i++) {
    if (i < filled) {
      mvwprintw(window, line, 3 + i, "#");
    } else {
      mvwprintw(window, line, 3 + i, "-");
    }
  }
  mvwprintw(window, line, bar_width + 2, "]");
}

static void draw_library(Window *library, int selected_music, int scroll_offset, char **musics, size_t length) {
  mvwprintw(library->window, 1, (library->width / 2 - 4), "Library");
  mvwhline(library->window, 2, 1, '-', 48);
  if (length == 0) {  
    mvwprintw(library->window, 3, (library->width / 2 - strlen("No musics found in Musics folder") / 2), "No musics found in Musics folder");
    return;
  }
  for (int i = scroll_offset; i < scroll_offset + VISIBLE_ROWS && i - 1 < (int)length; i++) {
    if (i == selected_music) {
      clear_line(library->window, i - scroll_offset + 3);
      mvwprintw(library->window, i - scroll_offset + 3, 1, " -> %d - %s", i, musics[i - 1]);
    } else {
      clear_line(library->window, i - scroll_offset + 3);
      mvwprintw(library->window, i - scroll_offset + 3, 1, "    %d - %s", i, musics[i - 1]);
    } 
  }
}

static void draw_playing(Window *playing, char **musics, int index, int index_initialized, bool looping, int time, int duration) {
  mvwprintw(playing->window, 1, (playing->width / 2 - 13), "Playing Now - looping: ");
  mvwhline(playing->window, 1, (playing->width / 2 + 10), ' ', 3);
  if (looping) {
    mvwprintw(playing->window, 1, (playing->width / 2 + 10), "On");
  } else {
    mvwprintw(playing->window, 1, (playing->width / 2 + 10), "Off");
  }
  if (index_initialized) {
    clear_line(playing->window, 2);
    mvwprintw(playing->window, 2, (playing->width / 2 - strlen(musics[index - 1]) / 2), "%s", musics[index - 1]);
    clear_line(playing->window, 3);
    draw_progress_bar(playing->window, 3, 25, time, duration);
    mvwprintw(playing->window, 3, (playing->width / 2 + 6), "%02d:%02d/%02d:%02d", time / 60, time % 60, duration / 60, duration % 60);
  }
}

static void draw_commands(Window *commands) {
  mvwprintw(commands->window, 1, 2, "[Enter] Select [Space] Pause [^/v] Navigate");
  mvwprintw(commands->window, 2, 2, "[b] Previous [n] Next [l] Loop [q] Quit");
}

void draw_interface(Interface *interface, int selected_music, int scroll_offset, char **musics, size_t length, int index, int index_initialized, bool looping, int time, int duration) {
  draw_border(interface->library);
  draw_border(interface->playing);
  draw_border(interface->commands);
  draw_library(interface->library, selected_music, scroll_offset, musics, length);
  draw_playing(interface->playing, musics, index, index_initialized, looping, time, duration);
  draw_commands(interface->commands);
  refresh_interface(interface);
}


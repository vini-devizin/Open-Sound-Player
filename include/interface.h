#ifndef INTERFACE_H
#define INTERFACE_H

#include <ncurses.h>

void init_interface();

void uninit_interface();

void draw_interface(WINDOW *window);

void loop();

#endif

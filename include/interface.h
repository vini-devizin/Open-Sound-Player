#ifndef INTERFACE_H
#define INTERFACE_H

typedef struct Interface Interface;

void init_screen();

void uninit_screen();

Interface *create_interface();

void free_interface(Interface *interface);

void draw_interface(Interface *interface);

void loop();

#endif

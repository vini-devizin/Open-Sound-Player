#ifndef INTERFACE_H
#define INTERFACE_H
#define NO_INPUT -1
#define VISIBLE_ROWS 10

typedef struct Interface Interface;

void init_screen();

void uninit_screen();

Interface *create_interface();

void free_interface(Interface *interface);

int interface_input();

void draw_interface(Interface *interface, int selected_music, int scroll_offset, char **musics, size_t count);

#endif

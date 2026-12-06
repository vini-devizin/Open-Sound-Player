#ifndef INTERFACE_H
#define INTERFACE_H
#define NO_INPUT -1
#define INPUT_ENTER 1
#define INPUT_SPACE 2
#define INPUT_UP 3
#define INPUT_DOWN 4
#define INPUT_B 5
#define INPUT_N 6
#define INPUT_L 7
#define INPUT_Q 8
#define VISIBLE_ROWS 10

typedef struct Interface Interface;

void init_screen();

void uninit_screen();

Interface *create_interface();

void free_interface(Interface *interface);

int interface_input();

void draw_interface(Interface *interface, int selected_music, int scroll_offset, char **musics, size_t length, int index, int index_initialized, bool looping, int time, int sound_length);

void handle_move(int key, int *selected_music, int *scroll_offset, size_t length);

#endif

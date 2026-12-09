#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include "player.h"
#include "music_lib.h"
#include "interface.h"

void quit(Interface *interface, Player *player, DIR *dir, char **musics, size_t length) {
  free_player(player);
  closedir(dir);
  for (size_t i = 0; i < length; i++) {
    free(musics[i]);
  }
  free(musics);
  free_interface(interface);
  uninit_screen();
}

int main() {
  init_screen();
  Interface *interface = create_interface(); 
  Player *player = create_player();
  DIR *dir = opendir("Musics");
  size_t count = 0;
  size_t capacity = 4;
  char **musics = malloc(capacity * sizeof(*musics));
  char music[100];
  read_musics(&musics, dir, &capacity, &count);
  qsort(musics, count, sizeof(*musics), alpha_sort);
  int index;
  int index_initialized = 0;
  int selected_music = 1;
  int scroll_offset = 1;

  if (dir == NULL) {
    return 1;
  }

  while (1) {
    int key = interface_input();

    if (count == 0) {
      if (key == INPUT_Q) {
        quit(interface, player, dir, musics, count);
        return 0;
      }
      draw_interface(interface, selected_music, scroll_offset, musics, count, index, index_initialized, is_looping(player), get_sound_current_time(player), get_sound_length(player));
      continue;
    }

    switch (key) {
      case INPUT_ENTER:
        if (handle_start_sound(player, selected_music, count, music, musics)) {
          index = selected_music;
          index_initialized = 1;
        }
        break;
      case INPUT_SPACE:
        pause_sound(player);
        break;
      case INPUT_UP:
        handle_move(key, &selected_music, &scroll_offset, count);
        break;
      case INPUT_DOWN:
        handle_move(key, &selected_music, &scroll_offset, count);
        break;
      case INPUT_B:
        previous_sound(player, &index, index_initialized, count, music, musics);
        break;
      case INPUT_N:
        next_sound(player, &index, index_initialized, count, music, musics);
        break;
      case INPUT_L:
        set_loop(player);
        break;
      case INPUT_Q:
        quit(interface, player, dir, musics, count);
        return 0;
      case NO_INPUT:
        if (sound_end(player)) {
          next_sound(player, &index, index_initialized, count, music, musics);
        }
        break;
    }

    draw_interface(interface, selected_music, scroll_offset, musics, count, index, index_initialized, is_looping(player), get_sound_current_time(player), get_sound_length(player));
  }
}

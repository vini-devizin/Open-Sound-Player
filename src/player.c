#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "player.h"

struct Player {
  ma_engine *engine;
  ma_sound *sound;
  bool sound_initialized;
};

Player *create_player() {
  Player *player = malloc(sizeof *player);

  if (player == NULL) {
    return NULL;
  }

  player->engine = malloc(sizeof *player->engine);
  player->sound = malloc(sizeof *player->sound);
  player->sound_initialized = false;

  if (player->engine == NULL || player->sound == NULL) {
    free(player->engine);
    free(player->sound);
    free(player);
    return NULL;
  }

  if (ma_engine_init(NULL, player->engine) != MA_SUCCESS) {
    free(player);
    return NULL;
  }

  return player;
}

void free_player(Player *player) {
  ma_sound_uninit(player->sound);
  ma_engine_uninit(player->engine);
  free(player->engine);
  free(player->sound);
  free(player);
}

void start_sound(Player *player, int index, char *music, char **musics) {
  snprintf(music, 100, "Musics/%s", musics[index]);

  ma_result result = ma_sound_init_from_file(player->engine, music, 0, NULL, NULL, player->sound);
  if (result != MA_SUCCESS) {
    return;
  }
  player->sound_initialized = true;
  ma_sound_start(player->sound);
}

void next_sound(Player *player, int *index, int index_initialized, size_t length, char *music, char **musics) {
  if (index_initialized) {
    ma_sound_uninit(player->sound);
    if ((size_t)(*index) - 1 >= length - 1) {
      *index = 1;
    } else {
      (*index)++;
    }
    start_sound(player, *index - 1, music, musics);
  }
}

void previous_sound(Player *player, int *index, int index_initialized, size_t length, char *music, char **musics) {
  if (index_initialized) {
    ma_sound_uninit(player->sound);
    if (*index - 2 < 0) {
      *index = (int)length;
    } else {
      (*index)--;
    }
    start_sound(player, *index - 1, music, musics);
  }
}

int handle_start_sound(Player *player, int index, size_t length, char *music, char **musics) {
  if (index < 1 || (size_t)index > length) {
    return 0;
  } else {
    if (player->sound_initialized) {
      ma_sound_uninit(player->sound);
      player->sound_initialized = false;
    }
    start_sound(player, index - 1, music, musics);
  }
  return 1;
}

int sound_end(Player *player) {
  return ma_sound_at_end(player->sound);
}

void pause_sound(Player *player) {
  if (ma_sound_is_playing(player->sound)) {
    ma_sound_stop(player->sound);
  } else {
    ma_sound_start(player->sound);
  }
}

void set_loop(Player *player) {
  if (ma_sound_is_looping(player->sound)) {
    ma_sound_set_looping(player->sound, MA_FALSE);
  } else {
    ma_sound_set_looping(player->sound, MA_TRUE);
  }
}

bool is_looping(Player *player) {
  return ma_sound_is_looping(player->sound);
}

int get_sound_length(Player *player) {
  float length;
  ma_sound_get_length_in_seconds(player->sound, &length);
  return (int)round(length);
}

int get_sound_current_time(Player *player) {
  return (int)round(ma_sound_get_time_in_milliseconds(player->sound) / 1000.0);
}

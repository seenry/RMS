#pragma once

#include <stdint.h>

typedef uint32_t tid_t;

typedef struct {
  uint32_t n_suits;
  uint32_t suit_size;
  uint32_t n_winds;
  uint32_t n_dragons;
  uint32_t n_unique;
  uint32_t tiles_per_type;
  tid_t total;
} tiles_t;

typedef struct {
  tiles_t* tile_set;
  uint32_t dead_wall_size;
  uint32_t hand_size;
  uint8_t n_players;
} cfg_t;

typedef struct {
  cfg_t* config;
  tid_t** hands;
  tid_t* wall;
  uint32_t wall_idx;
} game_t;

typedef struct {
  struct {
    uint32_t n_sets;
    uint32_t n_pairs;
  } std;
  struct {
    uint32_t n_pairs;
  } chitoi;
  struct {
    uint32_t n_honors;
    uint8_t needs_pair;
  } orphans;
} shanten_t;

tiles_t* create_tile_set(
  uint32_t n_suits, uint32_t suit_size, uint32_t n_winds,
  uint32_t n_dragons, uint32_t tiles_per_type);

tid_t* build_wall(tiles_t* tile_set);
void permute_wall(tid_t* wall, uint32_t len);

cfg_t* create_config(
  tiles_t* tile_set, uint32_t dead_wall_size,
  uint32_t hand_size, uint8_t n_players);
game_t* create_game(cfg_t* config);
void destroy_game(game_t* game);

extern const char* standard_tile_names[];
void print_hand(tid_t* hand, uint32_t hand_size, const char** disp_names);
void sort_hand(tid_t* hand, uint32_t hand_size);

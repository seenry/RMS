#include "riichi.h"
#include "helper.h"

#include <stdlib.h>
#include <stdio.h>

#include <assert.h>

tiles_t* create_tile_set(
  uint32_t n_suits, uint32_t suit_size, uint32_t n_winds,
  uint32_t n_honors, uint32_t tiles_per_type) {

  tiles_t* new_set = (tiles_t*) malloc(sizeof(tiles_t));
  IS_VALID(new_set);

  new_set->n_suits = n_suits;
  new_set->suit_size = suit_size;
  new_set->n_winds = n_winds;
  new_set->n_honors = n_honors;
  new_set->tiles_per_type = tiles_per_type;
  new_set->n_unique = n_suits * suit_size + n_winds + n_honors;
  new_set->total = (n_suits * suit_size + n_winds + n_honors) * tiles_per_type;

  return new_set;
}

void permute_wall(tid_t* wall, uint32_t len) {
  if (len <= 1) return;

  for (uint32_t i = len - 1; i > 0; i--) {
    uint32_t j = rand() % (i + 1);
    tid_t temp = wall[i];
    wall[i] = wall[j];
    wall[j] = temp;
  }
}

tid_t* build_wall(tiles_t* tile_set) {
  tid_t* wall = (tid_t*) malloc(sizeof(tid_t) * tile_set->total);
  IS_VALID(wall);

  for (uint32_t i = 0; i < tile_set->n_unique; i++) {
    for (uint32_t j = 0; j < tile_set->tiles_per_type; j++) {
      wall[i * tile_set->tiles_per_type + j] = i;
    }
  }

  permute_wall(wall, tile_set->total);

  return wall;
}

game_t* create_game(cfg_t* config) {
  game_t* game = (game_t*) malloc(sizeof(game_t));
  IS_VALID(game);

  game->config = config;
  game->wall = build_wall(config->tile_set);
  game->hands = (tid_t**) malloc(sizeof(tid_t*) * config->n_players);
  IS_VALID(game->hands);

  for (uint8_t i = 0; i < config->n_players; i++) {
    game->hands[i] = (tid_t*) malloc(sizeof(tid_t) * config->hand_size);
    IS_VALID(game->hands[i]);
    for (uint32_t j = 0; j < config->hand_size; j++) {
      game->hands[i][j] = game->wall[i * config->hand_size + j];
    }
  }
  game->wall_idx = config->n_players * config->hand_size;
  game->wall_idx += config->dead_wall_size;

  return game;
}

void destroy_game(game_t* game) {
  for (uint8_t i = 0; i < game->config->n_players; i++) {
    free(game->hands[i]);
  }
  free(game->hands);
  free(game->wall);
  free(game);
}

void sort_hand(tid_t* hand, uint32_t hand_size) {
  for (uint32_t i = 1; i < hand_size; i++) {
    int j = i;
    tid_t current = hand[i];
    while (j > 0 && hand[j - 1] > current) {
      hand[j] = hand[j - 1];
      j--;
    }
    hand[j] = current;
  }
}

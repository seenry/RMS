#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "riichi.h"

int main() {
  srand(time(NULL));

  tiles_t* std_set = create_tile_set(3, 9, 4, 3, 4);

  printf("Total number of tiles: %d\n", std_set->total);
  printf("Number of suits: %d\n", std_set->n_suits);
  printf("Suit size: %d\n", std_set->suit_size);
  printf("Number of winds: %d\n", std_set->n_winds);
  printf("Number of honors: %d\n", std_set->n_dragons);
  printf("Tiles per type: %d\n", std_set->tiles_per_type);

  cfg_t* config = create_config(std_set, 14, 13, 4);
  game_t* game = create_game(config);

  printf("Game created with %d players, hand size %d, and dead wall size %d\n",
    game->config->n_players, game->config->hand_size, game->config->dead_wall_size);

  for (uint8_t i = 0; i < game->config->n_players; i++) {
    sort_hand(game->hands[i], game->config->hand_size);
  }

  print_hand(game->hands[0], game->config->hand_size, standard_tile_names);

  destroy_game(game);
  free(config);
  free(std_set);

  return 0;
}

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "riichi.h"
#include "shanten.h"

int main() {
  srand(time(NULL));

  tiles_t* std_set = create_tile_set(3, 9, 4, 3, 4);

  printf("Number of suits: %d\n", std_set->n_suits);
  printf("Suit size: %d\n", std_set->suit_size);
  printf("Number of winds: %d\n", std_set->n_winds);
  printf("Number of honors: %d\n", std_set->n_dragons);
  printf("Tiles per type: %d\n", std_set->tiles_per_type);
  printf("Unique tiles: %d\n", std_set->n_unique);
  printf("Total number of tiles: %d\n", std_set->total);

  cfg_t* config = create_config(std_set, 14, 13, 4);
  game_t* game = create_game(config);

  printf("Game created with %d players, hand size %d, and dead wall size %d\n",
    game->config->n_players, game->config->hand_size, game->config->dead_wall_size);

  print_hand(game->hands + 0, standard_tile_names);

  shanten_t* scfg = configure_shanten(4, 1, 7, 13, 1);
  int x = get_shanten(game->hands + 0, game->config->tile_set, scfg);
  printf("p0 is %d away from tenpai\n", x);

  destroy_game(game);
  free(config);
  free(std_set);

  return 0;
}

#include <stdlib.h>
#include <stdio.h>

#include "riichi.h"

int main() {
    tiles_t *std_set = create_tile_set(3, 9, 4, 3, 4);

    printf("Total number of tiles: %d\n", std_set->total);
    printf("Number of suits: %d\n", std_set->n_suits);
    printf("Suit size: %d\n", std_set->suit_size);
    printf("Number of winds: %d\n", std_set->n_winds);
    printf("Number of honors: %d\n", std_set->n_honors);
    printf("Tiles per type: %d\n", std_set->tiles_per_type);

    free(std_set);
    return 0;
}

#include "shanten.h"
#include "helper.h"

shanten_t* configure_shanten(
  uint32_t std_sets, uint32_t std_pairs,
  uint32_t chitoi_pairs,
  uint32_t kks_orphans, uint8_t kks_needs_pair) {
  shanten_t* shanten = (shanten_t*) malloc(sizeof(shanten_t));
  IS_VALID(shanten);

  shanten->std.n_sets = std_sets;
  shanten->std.n_pairs = std_pairs;
  shanten->chitoi = chitoi_pairs;
  shanten->orphans.n = kks_orphans;
  shanten->orphans.needs_pair = kks_needs_pair;

  return shanten;
}

int search(hand_t* hand, tiles_t* tile_set, std_shanten_t* shanten, uint32_t sets, uint32_t pairs) {
  if (sets > shanten->n_sets || pairs > )
}

int get_std_shanten(hand_t* hand, tiles_t* tile_set, std_shanten_t* shanten) {
  // Placeholder: This is a complex calculation that involves backtracking and pattern matching.
  // For now, we will return a fixed value to indicate that this is not implemented.
  (void) hand; (void) tile_set; (void) shanten;
  return 100; // Not implemented

  for (uint32_t i = 0; i < tile_set->n_unique; i++) {
    if (hand->hand[i] >= 2) {
      hand->hand[i] -= 2;
      
    }
  }
}

int get_chi_shanten(hand_t* hand, tiles_t* tile_set, chi_shanten_t* shanten) {
  int pairs = 0;
  for (uint32_t i = 0; i < tile_set->n_unique; i++) {
    if (hand->hand[i] >= 2) {
      pairs++;
    }
  }

  int remaining = (*shanten) - 1 - pairs;
  return remaining;
}

int get_kks_shanten(hand_t* hand, tiles_t* tile_set, kks_shanten_t* shanten) {
  int n_orphan = 0;
  uint8_t has_pair = 0;

  for (uint32_t suit = 0; suit < tile_set->n_suits; suit++) {
    uint32_t first = suit * tile_set->suit_size;
    uint32_t last = first + tile_set->suit_size - 1;
    n_orphan += (hand->hand[first] > 0);
    n_orphan += (hand->hand[last] > 0);
    has_pair |= (hand->hand[first] >= 2) | (hand->hand[last] >= 2);
  }

  uint32_t first_honor_id = tile_set->n_suits * tile_set->suit_size;
  for (uint32_t i = first_honor_id; i < tile_set->n_unique; i++) {
    n_orphan += (hand->hand[i] > 0);
    has_pair |= (hand->hand[i] >= 2);
  }

  int remaining = shanten->n - n_orphan;
  if (shanten->needs_pair && has_pair) {
    remaining -= 1;
  }

  return remaining;
}

int get_shanten(hand_t* hand, tiles_t* tile_set, shanten_t* shanten) {
  int std = get_std_shanten(hand, tile_set, &shanten->std);
  int chi = get_chi_shanten(hand, tile_set, &shanten->chitoi);
  int kks = get_kks_shanten(hand, tile_set, &shanten->orphans);

  // min(std, chi, kks)
  return std < chi && std < kks ? std : (chi < kks ? chi : kks);
}

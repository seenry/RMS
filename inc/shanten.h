#pragma once

#include "riichi.h"

typedef struct {
  uint32_t n_sets;
  uint32_t n_pairs;
} std_shanten_t;

typedef uint32_t chi_shanten_t;

typedef struct {
  uint32_t n;
  uint8_t needs_pair;
} kks_shanten_t;

typedef struct {
  std_shanten_t std;
  chi_shanten_t chitoi;
  kks_shanten_t orphans;
} shanten_t;

shanten_t* configure_shanten(
  uint32_t std_sets, uint32_t std_pairs,
  uint32_t chitoi_pairs,
  uint32_t kks_orphans, uint8_t kks_needs_pair);

int get_shanten(hand_t* hand, tiles_t* tile_set, shanten_t* shanten);

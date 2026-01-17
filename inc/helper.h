#pragma once

#include <stdlib.h>
#include <stdio.h>

#define IS_VALID(ptr) do { \
  if ((ptr) == 0x0) { \
    fprintf(stderr, "(%s:%d) malloc failed :(\n", __FILE__, __LINE__); \
    exit(EXIT_FAILURE); \
  } \
} while (0)

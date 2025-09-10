#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>
#include <stdbool.h>

#include "type_flags.h"
typedef struct {
  enum types type;
  void * array;
  uint32_t length;


} arena;

#endif

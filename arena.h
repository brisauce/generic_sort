#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>
#include <stdbool.h>

#include "type_flags.h"
typedef struct {
  //  Which sort key is being sorted?
  enum types type;
  //  Array data
  void * array;
  uint32_t length;
  //  Debug- which index is the one checkIfSorted has detected is out of place?
  uint32_t problem_index;


} arena;

#endif

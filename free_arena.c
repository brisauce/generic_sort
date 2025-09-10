#include <stdlib.h>

#include "arena.h"

void freeArena (arena * program_arena)
{
  //  free all allocated members
  if (program_arena->array)
    free(program_arena->array);

  //  free arena itself
  free(program_arena);
}

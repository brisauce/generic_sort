#ifndef QUICKSORT_H
#define QUICKSORT_H

#include <stdint.h>

#include "arena.h"

void quickSort(arena * program_arena);
bool checkIfSorted (arena * program_arena);
void dumpArray (arena * program_arena);
void setSwapComp (arena * program_arena);


#endif

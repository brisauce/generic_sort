
//  Can you extend your sorting algorithms to other sort keys? (can you sort other data types)
//  (I have already done this in a previous challenge in this book)
//
//  Can you condense your functions for different sort keys to one which receive generic pointers for data, 
//  size information, and a comparison function?
//
//  Can you extend the performance comparison of your sorting algorithms to the C library function qsort?

#include <stdio.h>
#include <limits.h>
#include <stdint.h>
#include <inttypes.h>

#include "CLI.h"
#include "arena.h"
#include "free_arena.h"
#include "quicksort.h"
#include "generate_array.h"

void print_bits(unsigned int x) {
// Number of bits in an unsigned int
    int bits = sizeof(unsigned int) * CHAR_BIT;

    for (int i = bits - 1; i >= 0; i--) {
        unsigned int mask = 1u << i;
        putchar((x & mask) ? '1' : '0');

        // Optional: spacing every 8 bits for readability
        if (i % 8 == 0 && i != 0) {
            putchar(' ');
        }
    }
    putchar('\n');
}


void print_uint128_chunks(unsigned __int128 x) {
    uint64_t hi = x >> 64;
    uint64_t lo = (uint64_t)x;
    if (hi)
        printf("%" PRIu64 "%016" PRIu64 "\n", hi, lo);
    else
        printf("%" PRIu64 "\n", lo);
}


int main (int argc, char ** argv)
{

  arena * program_arena;
  program_arena = parseCLI(argc, argv);

  program_arena->array = generateArray(program_arena);
  if (!program_arena->array)
  {
    printf("Failed to generate an array successfully.");
    freeArena(program_arena);
    exit(EXIT_FAILURE);
  }
  quickSort(program_arena);
  if (checkIfSorted(program_arena))
  {
    puts("Array was unsuccessfully sorted!");
  }
  else
  {
    puts("Array was successfully sorted!");
  }

  dumpArray(program_arena);

  freeArena(program_arena);
}



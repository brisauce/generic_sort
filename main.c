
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
#include <assert.h>

#include "CLI.h"
#include "arena.h"
#include "free_arena.h"
#include "quicksort.h"
#include "generate_array.h"
#include "compare.h"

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

#define COMP_TEST_DEF(type, comp_func)                    \
void comp_func##CompTest (void)                       \
{                                                     \
  type * array = malloc(2 * sizeof(type));            \
  array[0] = (type) 1;                                \
  array[1] = (type) 2;                                \
  if (comp_##comp_func(array, 1, 0))                  \
  {                                                   \
    puts( #comp_func " \033[32mPASSED\033[0m");                      \
  }                                                   \
  else                                                \
  {                                                   \
    puts( #comp_func " \033[31mFAILED\033[0m <<<");                   \
  }                                                   \
  free(array);                                        \
}
//  signed
COMP_TEST_DEF(int8_t, int8)
COMP_TEST_DEF(int16_t, int16)
COMP_TEST_DEF(int32_t, int32)
COMP_TEST_DEF(int64_t, int64)
// unsigned 
COMP_TEST_DEF(uint8_t, uint8)
COMP_TEST_DEF(uint16_t, uint16)
COMP_TEST_DEF(uint32_t, uint32)
COMP_TEST_DEF(uint64_t, uint64)
// floating point
COMP_TEST_DEF(float, float)
COMP_TEST_DEF(double, double)
COMP_TEST_DEF(long double, long_double)

#undef COMP_TEST_DEF
void testCompFunc (void)
{
  int8CompTest();
  int16CompTest();
  int32CompTest();
  int64CompTest();

  uint8CompTest();
  uint16CompTest();
  uint32CompTest();
  uint64CompTest();

  floatCompTest();
  doubleCompTest();
  long_doubleCompTest();
}

char * enumToString (enum types type)
{
  switch (type)
  {
    case INT8_T: return "INT8";
    case INT16_T: return "INT16";
    case INT32_T: return "INT32";
    case INT64_T: return "INT64";
    case UINT8_T: return "UINT8";
    case UINT16_T: return "UINT16";
    case UINT32_T: return "UINT32";
    case UINT64_T: return "UINT64";
    case FLOAT_T: return "FLOAT";
    case DOUBLE_T: return "DOUBLE";
    case LONG_DOUBLE_T: return "LONG DOUBLE";
    default: return "TYPE NOT IDENTIFIED";
  }
}

void QStest ()
{
  arena * program_arena = calloc(1, sizeof(program_arena));
  program_arena->length = 100u;

  printf("Beginning test of Quicksort program which sorts arbitrary sort keys. The program will use an \
array of length %u and start at sort key %s, then test the following keys in order:\n", 
         program_arena->length,
         enumToString(INT8_T));
  for (enum types type = INT8_T + 1; type <= LONG_DOUBLE_T; type++)
  {
    printf("%s\n", enumToString(type));
  }

  for (enum types type = INT8_T; type <= LONG_DOUBLE_T; type++)
  {
    program_arena->type = type;
    setSwapComp(program_arena);
    program_arena->array = generateArray(program_arena);
    if (!program_arena->array)
    {
      puts("Out of memory! exiting");
      freeArena(program_arena);
      exit(EXIT_FAILURE);
    }


    if (checkIfSorted(program_arena))
    {
      printf("\033[31mFAILED\033[0m to generate a randomized array for %s\n", 
             enumToString(type));
      continue;
    }

    quickSort(program_arena);


    if (checkIfSorted(program_arena))
    {
      printf("%-11s \033[32mPASSED\033[0m sort test!\n", enumToString(type)); 
    }
    else
    {
      printf("%-11s \033[31mFAILED\033[0m sort test!\n", enumToString(type));
      dumpArray(program_arena);
    }


    free(program_arena->array);
  }
  free(program_arena);
}

int main (int argc, char ** argv)
{

  arena * program_arena = parseCLI(argc, argv);
  setSwapComp(program_arena);
  program_arena->array = generateArray(program_arena);
  if (!program_arena->array)
  {
    printf("Failed to generate an array successfully.");
    freeArena(program_arena);
    exit(EXIT_FAILURE);
  }

  if (checkIfSorted(program_arena))
  {
    puts("Generated a sorted array!");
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



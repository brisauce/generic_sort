#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>

#include "type_flags.h"
#include "swap.h"
#include "compare.h"
#include "generate_array.h"
#include "arena.h"
#include "free_arena.h"


//  Since this sort algorithm has to be able to sort arbitrary sort keys, a seperate type-specific 
//  function must be passed to both swap data at given indices in the array and to compare data.
static void (*swap) (void*, uint32_t, uint32_t);

//  The compare function should compare whether the first passed index is greater than the second, 
//  and return true when it is.
bool (*compare) (void*, uint32_t, uint32_t) = NULL;

bool (*isEqual) (void*, uint32_t, uint32_t);
//  This is a quicksort algorithm I wrote in 2023, modified for this project
void quickSortRecursion(void * array, uint32_t leftMostIndex, uint32_t rightMostIndex);

void setSwapComp (arena * program_arena)
{
  switch (program_arena->type)  
  {
    //  unsigned types
    case UINT8_T:
      swap = swap_uint8;
      compare = comp_uint8;
      isEqual = isEqualuint8;
      break;
    case UINT16_T: 
      swap = swap_uint16;
      compare = comp_uint16; 
      isEqual = isEqualuint16;
      break;
    case UINT32_T:
      swap = swap_uint32;
      compare = comp_uint32; 
      isEqual = isEqualuint32;
      break;
    case UINT64_T:
      swap = swap_uint64;
      compare = comp_uint64;
      isEqual = isEqualuint64;
      break;
    //  signed types
    case INT8_T:
      swap = swap_int8;
      compare = comp_int8;
      isEqual = isEqualint8;
      break;
    case INT16_T:
      swap = swap_int16;
      compare = comp_int16;
      isEqual = isEqualint16;
      break;
    case INT32_T:
      swap = swap_int32;
      compare = comp_int32;
      isEqual = isEqualint32;
      break;
    case INT64_T:
      swap = swap_int64;
      compare = comp_int64;
      isEqual = isEqualint64;
      break;
    //  floating point types
    case FLOAT_T:
      swap = swap_float;
      compare = comp_float;
      isEqual = isEqualfloat;
      break;
    case DOUBLE_T:
      swap = swap_double;
      compare = comp_double;
      isEqual = isEqualdouble;
      break;
    case LONG_DOUBLE_T:
      swap = swap_long_double;
      compare = comp_long_double;
      isEqual = isEquallong_double;
      break;
    default:
      printf("[%-20s] ERROR: unsupported or unidentified type parameter passed. Exiting\n", __func__);
      freeArena(program_arena);
      exit(EXIT_FAILURE);
  }
}

void quickSort(arena * program_arena) 
{
  quickSortRecursion(program_arena->array, 0, program_arena->length - 1);
}

void quickSortRecursion(void * array, uint32_t leftMostIndex, uint32_t rightMostIndex)
{

  //  if the array to be sorted is size 1, or rightmostindex is less than leftmost index, return
  if (leftMostIndex == rightMostIndex || rightMostIndex < leftMostIndex)
  {
    return;
  }

  uint32_t pivotIndex = leftMostIndex + (rightMostIndex - leftMostIndex) / 2;

  //  put the left, pivot, and right elements in order 
  if (compare(array, leftMostIndex, pivotIndex))
  {
    swap(array, leftMostIndex, pivotIndex);
  }
  if (compare(array, pivotIndex, rightMostIndex))
  {
    swap(array, pivotIndex, rightMostIndex);
  }
  if (compare(array, leftMostIndex, pivotIndex))
  {
    swap(array, leftMostIndex, pivotIndex);
  }

  //  for the case that the array subsect is smaller than 3 units
  if (rightMostIndex - leftMostIndex <= 2)
  {
    return;
  }

  //  put the pivot at the rightmost index
  swap(array, pivotIndex, rightMostIndex);
  pivotIndex = rightMostIndex;

  uint32_t leftPick = leftMostIndex, rightPick = rightMostIndex;


  while (true)
  {
    //  find an element starting from the left that is bigger than the pivot
    //  find an element starting from the right that is bigger than the pivot

    for (; leftPick < rightMostIndex; leftPick++)
    {
      if (compare(array, leftPick, pivotIndex))
      {
        break;
      }
    }

    for (; rightPick > leftMostIndex; rightPick--)
    {
      if (compare(array, pivotIndex, rightPick))
      {
        break;
      }
    }

    //  if the leftPick is earlier in the array than the rightpick
    //  swap the larger and smaller elements

    if (leftPick < rightPick)
    {
      swap(array, leftPick, rightPick);
    }
    else 
    {
      break;
    }
  }

  //  after the partition, swap the pivot and the leftPick
  //  and set the pivot to the position of leftPick
  
  swap(array, leftPick, pivotIndex);
  pivotIndex = leftPick;
  
  //  recursively run the algorithm until it's all sorted
  quickSortRecursion(array, leftMostIndex, pivotIndex - 1);

  quickSortRecursion(array, pivotIndex + 1, rightMostIndex);
}

bool checkIfSorted (arena * program_arena)
{
  uint32_t one_less = program_arena->length - 1;
  void * array = program_arena->array;
  for (uint32_t i = 0; i < one_less; i++) 
  {
    if(!compare(array, i + 1, i) && !isEqual(array, i, i + 1))
    {
      program_arena->problem_index = i;
      return false;
    }
  }
  return true;
}

#define DUMP_ARRAY_DEF(type, name, format_spec)                                    \
void DA##name(arena * program_arena)                                               \
{                                                                                  \
  char * filename = #name "_dump.txt";                                             \
  FILE * fp = fopen(filename, "w");                                                \
  assert(fp && "File unsuccessfully opened!");                                     \
                                                                                   \
  type * array = program_arena->array;                                             \
  for (uint32_t i = 0; i < program_arena->length; i++)                             \
  {                                                                                \
    fprintf(fp,                                                                    \
            "%s" #format_spec "%s%s",                                              \
            (i == program_arena->problem_index) ? "[" : "",                        \
            array[i],                                                              \
            (i == program_arena->problem_index) ? "]" : "",                        \
            (i == program_arena->length - 1) ? "" : ", ");                         \
  }                                                                                \
  fclose(fp);                                                                      \
  printf("Array dumped to %s\n", filename);                                        \
}                                                                                  \

//  Signed types
DUMP_ARRAY_DEF(int8_t, int8, %d)
DUMP_ARRAY_DEF(int16_t, int16, %d)
DUMP_ARRAY_DEF(int32_t, int32, %d)
DUMP_ARRAY_DEF(int64_t, int64, %ld)

//  unsigned types
DUMP_ARRAY_DEF(uint8_t, uint8, %u)
DUMP_ARRAY_DEF(uint16_t, uint16, %u)
DUMP_ARRAY_DEF(uint32_t, uint32, %u)
DUMP_ARRAY_DEF(uint64_t, uint64, %lu)

//  floating point types
DUMP_ARRAY_DEF(float, float, %.6f)
DUMP_ARRAY_DEF(double, double, %.12lf)

void DALongDouble(arena * program_arena)
{
  char * filename = "Long_double_dump.txt"; 
  FILE * fp = fopen(filename, "w");
  assert(fp && "File unsuccessfully opened!");
  
  long double * array = program_arena->array;
  for (uint32_t i = 0; i < program_arena->length; i++)
  {
    fprintf(fp, "%Lf%s", array[i], (i == program_arena->length - 1) ? "" : ", ");
  }
  fclose(fp);
  printf("Array dumped to %s\n", filename);
}

void dumpArray (arena * program_arena)
{
  switch (program_arena->type)  
  {
    //  unsigned types
    case UINT8_T:
      DAuint8(program_arena);
      break;
    case UINT16_T: 
      DAuint16(program_arena);
      break;
    case UINT32_T:
      DAuint32(program_arena);
      break;
    case UINT64_T:
      DAuint64(program_arena);
      break;
    //  signed types
    case INT8_T:
      DAint8(program_arena);
      break;
    case INT16_T:
      DAint16(program_arena);
      break;
    case INT32_T:
      DAint32(program_arena);
      break;
    case INT64_T:
      DAint64(program_arena);
      break;
    //  floating point types
    case FLOAT_T:
      DAfloat(program_arena);
      break;
    case DOUBLE_T:
      DAdouble(program_arena);
      break;
    case LONG_DOUBLE_T:
      DALongDouble(program_arena);
      break;
    default:
      printf("[%-20s] ERROR: unsupported or unidentified type parameter passed. Exiting\n", __func__);
      freeArena(program_arena);
      exit(EXIT_FAILURE);
  }

}

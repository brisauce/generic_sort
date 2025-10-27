#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <time.h>
#include <stdio.h>
#include <math.h>


#include "type_flags.h"
#include "arena.h"
#include "free_arena.h"
#include "compare.h"
#include "swap.h"

//  A note on the integer modulus:
//  Because a negative number divided by a negative number is positive, and I want to retain 
//  the sign of numbers generated, all negative numbers generated with value less than what the minimum
//  of a particular data type must have the modulus taken of the positive sign equivalent of the 
//  minimum supported value.



//  Signed types:

bool sizeCheck (uint32_t length, uint32_t size)
{
  if (length * size > 1e9)
  {
    printf("Generating an array of size %d is not allowed. Maximum size of an array to be generated\
is 1e9 bytes.\nGiven the inputted type size of %d, an array with a maximum of %d bytes could\
hypothetically be generated.", length * size, size, (uint32_t) 1e9 / size);
    return false;
  }
  return true;
}

int8_t * GAint8(uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(int8_t)))
  {
    return NULL;
  }
  srand(time(NULL));
  int8_t * array = malloc(length * sizeof(uint8_t));
  if (!array)
  {
    return NULL;
  }
  for (uint32_t i = 0; i < length; i++)
  {
    int randnum = rand();
    if (randnum > INT8_MAX)
    {
      randnum %= INT8_MAX;
    }
    else if (randnum < INT8_MIN)
    {
      randnum %= INT8_MAX + 1;
    }
    array[i] = randnum;
  }
  return array;
}

int16_t * GAint16(uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(int16_t)))
  {
    return NULL;
  }

  srand(time(NULL));
  int16_t * array = malloc(length * sizeof(uint16_t));
  if (!array)
  {
    return NULL;
  }

  for (uint32_t i = 0; i < length; i++)
  {
    int randnum = rand();
    if (randnum > INT16_MAX)
    {
      randnum %= INT16_MAX;
    }
    else if (randnum < INT16_MIN)
    {
      randnum %= INT16_MAX + 1;
    }
    array[i] = randnum;
  }
  return array;
}

int32_t * GAint32(uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(int32_t)))
  {
    return NULL;
  }

  srand(time(NULL));
  int32_t * array = malloc(length * sizeof(uint32_t));
  if (!array)
  {
    return NULL;
  }
  for (uint32_t i = 0; i < length; i++)
  {
    array[i] = rand();
  }
  return array;
}

//  To generate a 64-bit integer (and unsigned integer, eventually) what I will do is just generate 
//  two 32-bit integers and bitshift them into the higher order bits of the 64-bit number.

int64_t * GAint64(uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(int64_t)))
  {
    return NULL;
  }

  if ((size_t) length * sizeof(int64_t))
  srand(time(NULL));
  int64_t * array = malloc(length * sizeof(int64_t));
  if (!array)
  {
    return NULL;
  }

  for (uint32_t i = 0; i < length; i++)
  {
    //  Do the bitwise operations on the unsigned versions of the numbers to avoid 
    //  undefined behavior
    uint64_t higher = (uint64_t) rand();
    uint64_t lower = (uint64_t) rand();
    array[i] = (int64_t) (lower | (higher << 32));
  }
  return array;
}



//  Unsigned types:



uint8_t * GAuint8 (uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(uint8_t)))
  {
    return NULL;
  }

  srand(time(NULL));
  uint8_t * array = malloc(length * sizeof(uint8_t)); 
  if (!array)
  {
    return NULL;
  }
  for(uint32_t i = 0; i < length; i++)
  {
    array[i] = (uint8_t) rand();
  }
  return array;
}

uint16_t * GAuint16 (uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(uint16_t)))
  {
    return NULL;
  }

  srand(time(NULL));

  uint16_t * array = malloc(length * sizeof(uint16_t)); 
  if (!array)
  {
    return NULL;
  }

  for(uint32_t i = 0; i < length; i++)
  {
    array[i] = (uint16_t) rand();
  }
  return array;
}

uint32_t * GAuint32 (uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(uint32_t)))
  {
    return NULL;
  }

  srand(time(NULL));
  uint32_t * array = malloc(length * sizeof(uint32_t)); 
  if (!array)
  {
    return NULL;
  }

  for(uint32_t i = 0; i < length; i++)
  {
    array[i] = (uint32_t) rand();
  }
  return array;
}

uint64_t * GAuint64 (uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(uint64_t)))
  {
    return NULL;
  }

  srand(time(NULL));
  uint64_t * array = malloc(length * sizeof(uint64_t)); 
  if (!array)
  {
    return NULL;
  }

  for(uint32_t i = 0; i < length; i++)
  {
    uint64_t upper = (uint64_t) rand();
    uint64_t lower = (uint64_t) rand();
    array[i] = lower | (upper << 32);
  }
  return array;
}


//  Floating point types


float * GAfloat (uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(float)))
  {
    return NULL;
  }

  srand(time(NULL));
  float * array = malloc(length * sizeof(float)); 
  if (!array)
  {
    return NULL;
  }

  for (uint32_t i = 0; i < length; i++)
  {
    float * num_ref;
    do{
      int rand_num = rand();
      num_ref = (float *) &rand_num;
    } while (*num_ref == NAN || *num_ref == INFINITY ||
             *num_ref == -NAN || *num_ref == -INFINITY);
    
    array[i] = *num_ref;
  }
  return array;
}

double * GAdouble (uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(double)))
  {
    return NULL;
  }

  srand(time(NULL));
  double * array = malloc(length * sizeof(double)); 
  if (!array)
  {
    return NULL;
  }

  for (uint32_t i = 0; i < length; i++)
  {
    double * double_ref;
    do {
      uint64_t double_bits = (uint64_t) rand();
      double_bits |= ((uint64_t) rand() << 32);
      double_ref = (double *) &double_bits;
    }while (*double_ref == (double) NAN || *double_ref == (double) INFINITY ||
             *double_ref == (double) -NAN || *double_ref == (double) -INFINITY);
    array[i] = *double_ref;
  }
  return array;
}

long double * GALongDouble (uint32_t length)
{
  if (!sizeCheck(length, (uint32_t) sizeof(long double)))
  {
    return NULL;
  }

  srand(time(NULL));
  long double * array = malloc(length * sizeof(long double)); 
  if (!array)
  {
    return NULL;
  }

  for (uint32_t i = 0; i < length; i++)
  {
    long double * LDref;
    do {
      unsigned __int128 ld = (unsigned __int128) rand();
      ld |= (unsigned __int128) rand() << 32;
      ld |= (unsigned __int128) rand() << 64;
      ld |= (unsigned __int128) rand() << 96;
      LDref = (long double *) &ld;
    } while (*LDref == (long double) NAN || *LDref == (long double) INFINITY ||
             *LDref == (long double) -NAN || *LDref == (long double) -INFINITY);

    array[i] = *LDref;
  }
  return array;
}

void * generateArray (arena * program_arena)
{
  switch (program_arena->type)  
  {
    //  unsigned types
    case UINT8_T:
      return GAuint8(program_arena->length);
    case UINT16_T: 
      return GAuint16(program_arena->length);
    case UINT32_T:
      return GAuint32(program_arena->length);
    case UINT64_T:
      return GAuint64(program_arena->length);
    //  signed types
    case INT8_T:
      return GAint8(program_arena->length);
    case INT16_T:
      return GAint16(program_arena->length);
    case INT32_T:
      return GAint32(program_arena->length);
    case INT64_T:
      return GAint64(program_arena->length);
    //  floating point types
    case FLOAT_T:
      return GAfloat(program_arena->length);
    case DOUBLE_T:
      return GAdouble(program_arena->length);
    case LONG_DOUBLE_T:
      return GALongDouble(program_arena->length);
    default:
    assert(NULL && "type picking failed in generateArray");
  } 
}

#define GTA_DEFINITION(type, name)                 \
type * GTA##name (type length)                     \
{                                                  \
  type * array = malloc(length * sizeof(type));    \
  assert(array);                                   \
  for (type i = 0; i < length; i++)                \
  {                                                \
    array[i] = (type) i;                           \
  }                                                \
  return array;                                    \
}                                                  \

//  signed
GTA_DEFINITION(int8_t, int8)
GTA_DEFINITION(int16_t, int16)
GTA_DEFINITION(int32_t, int32)
GTA_DEFINITION(int64_t, int64)

//  Unsigned
GTA_DEFINITION(uint8_t, uint8)
GTA_DEFINITION(uint16_t, uint16)
GTA_DEFINITION(uint32_t, uint32)
GTA_DEFINITION(uint64_t, uint64)

#undef GTA_DEFINITION

#define GTA_DEFINITION(type, name)                 \
type * GTA##name (uint32_t length)                     \
{                                                  \
  type * array = malloc(length * sizeof(type));    \
  assert(array);                                   \
  for (uint32_t i = 0; i < length; i++)                \
  {                                                \
    array[i] = (type) i;                           \
  }                                                \
  return array;                                    \
}
//  Floating point 
GTA_DEFINITION(float, float)
GTA_DEFINITION(double, double)
GTA_DEFINITION(long double, LongDouble)

extern bool (*compare) (void*, uint32_t, uint32_t);

void * generateTestArray (arena * program_arena)
{
  switch (program_arena->type)  
  {
    //  unsigned types
    case UINT8_T:
      compare = comp_uint8;
      return GTAuint8(program_arena->length);
    case UINT16_T: 
      compare = comp_uint16;
      return GTAuint16(program_arena->length);
    case UINT32_T:
      compare = comp_uint32;
      return GTAuint32(program_arena->length);
    case UINT64_T:
      compare = comp_uint64;
      return GTAuint64(program_arena->length);
    //  signed types
    case INT8_T:
      compare = comp_int8;
      return GTAint8(program_arena->length);
    case INT16_T:
      compare = comp_int16;
      return GTAint16(program_arena->length);
    case INT32_T:
      compare = comp_int32;
      return GTAint32(program_arena->length);
    case INT64_T:
      compare = comp_int64;
      return GTAint64(program_arena->length);
    //  floating point types
    case FLOAT_T:
      compare = comp_float;
      return GTAfloat(program_arena->length);
    case DOUBLE_T:
      compare = comp_double;
      return GTAdouble(program_arena->length);
    case LONG_DOUBLE_T:
      compare = comp_long_double;
      return GTALongDouble(program_arena->length);
    default:
    assert(NULL && "type picking failed in generateTestArray");
  } 
}



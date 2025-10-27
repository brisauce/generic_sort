#ifndef COMPARE_H
#define COMPARE_H
#include <stdbool.h>
#include <stdint.h>
#define DECLARE_COMP_FUNC(type, name)                  \
bool comp_##name(void *arr, uint32_t index1, uint32_t index2);

//  unsigned types
DECLARE_COMP_FUNC(uint8_t, uint8)
DECLARE_COMP_FUNC(uint16_t, uint16)
DECLARE_COMP_FUNC(uint32_t, uint32)
DECLARE_COMP_FUNC(uint64_t, uint64)

//  signed types 
DECLARE_COMP_FUNC(int8_t, int8)
DECLARE_COMP_FUNC(int16_t, int16)
DECLARE_COMP_FUNC(int32_t, int32)
DECLARE_COMP_FUNC(int64_t, int64)

//  Floating point types
DECLARE_COMP_FUNC(float, float)
DECLARE_COMP_FUNC(double, double)
DECLARE_COMP_FUNC(long double, long_double)
#undef DECLARE_COMP_FUNC

#define DECLARE_IS_EQUAL_FUNC(type, name)                  \
bool isEqual##name(void *arr, uint32_t index1, uint32_t index2);

DECLARE_IS_EQUAL_FUNC(uint8_t, uint8)
DECLARE_IS_EQUAL_FUNC(uint16_t, uint16)
DECLARE_IS_EQUAL_FUNC(uint32_t, uint32)
DECLARE_IS_EQUAL_FUNC(uint64_t, uint64)

//  signed types 
DECLARE_IS_EQUAL_FUNC(int8_t, int8)
DECLARE_IS_EQUAL_FUNC(int16_t, int16)
DECLARE_IS_EQUAL_FUNC(int32_t, int32)
DECLARE_IS_EQUAL_FUNC(int64_t, int64)

//  Floating point types
DECLARE_IS_EQUAL_FUNC(float, float)
DECLARE_IS_EQUAL_FUNC(double, double)
DECLARE_IS_EQUAL_FUNC(long double, long_double)

#endif

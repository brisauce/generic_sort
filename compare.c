#include <stdint.h>
#include <stdbool.h>


#define DEFINE_COMP_FUNC(type, name)                  \
bool comp_##name(void *arr, uint32_t index1, uint32_t index2) { \
    type * array = arr;                               \
    return array[index1] > array[index2];\
}

//  unsigned types
DEFINE_COMP_FUNC(uint8_t, uint8)
DEFINE_COMP_FUNC(uint16_t, uint16)
DEFINE_COMP_FUNC(uint32_t, uint32)
DEFINE_COMP_FUNC(uint64_t, uint64)

//  signed types 
DEFINE_COMP_FUNC(int8_t, int8)
DEFINE_COMP_FUNC(int16_t, int16)
DEFINE_COMP_FUNC(int32_t, int32)
DEFINE_COMP_FUNC(int64_t, int64)

//  Floating point types
DEFINE_COMP_FUNC(float, float)
DEFINE_COMP_FUNC(double, double)
DEFINE_COMP_FUNC(long double, long_double)
#undef DEFINE_COMP_FUNC

#define DEFINE_IS_EQUAL_FUNC(type, name)                  \
bool isEqual##name(void *arr, uint32_t index1, uint32_t index2) { \
    type * array = arr;                               \
    return array[index1] == array[index2];\
}

DEFINE_IS_EQUAL_FUNC(uint8_t, uint8)
DEFINE_IS_EQUAL_FUNC(uint16_t, uint16)
DEFINE_IS_EQUAL_FUNC(uint32_t, uint32)
DEFINE_IS_EQUAL_FUNC(uint64_t, uint64)

//  signed types 
DEFINE_IS_EQUAL_FUNC(int8_t, int8)
DEFINE_IS_EQUAL_FUNC(int16_t, int16)
DEFINE_IS_EQUAL_FUNC(int32_t, int32)
DEFINE_IS_EQUAL_FUNC(int64_t, int64)

//  Floating point types
DEFINE_IS_EQUAL_FUNC(float, float)
DEFINE_IS_EQUAL_FUNC(double, double)
DEFINE_IS_EQUAL_FUNC(long double, long_double)


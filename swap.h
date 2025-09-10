#ifndef SWAP_H
#define SWAP_H

#include <stdint.h>

#define DECLARE_SWAP_FUNC(type, name) \
void swap_##name(void *array, uint32_t index1, uint32_t index2);

// Signed integer types
DECLARE_SWAP_FUNC(int8_t, int8)
DECLARE_SWAP_FUNC(int16_t, int16)
DECLARE_SWAP_FUNC(int32_t, int32)
DECLARE_SWAP_FUNC(int64_t, int64)

// Unsigned integer types
DECLARE_SWAP_FUNC(uint8_t, uint8)
DECLARE_SWAP_FUNC(uint16_t, uint16)
DECLARE_SWAP_FUNC(uint32_t, uint32)
DECLARE_SWAP_FUNC(uint64_t, uint64)

// Floating-point types
DECLARE_SWAP_FUNC(float, float)
DECLARE_SWAP_FUNC(double, double)
DECLARE_SWAP_FUNC(long double, long_double)

#endif // SWAP_H

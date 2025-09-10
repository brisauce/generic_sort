#include <stdint.h>

//  chatgpt taught me this macro black magic. This should generate a swap function called
//    swap_type()
//  When
//    DEFINE_SWAP_FUNCTION()
//  is used. For example:
//    DEFINE_SWAP_FUNC(int32_t, int32)
//  Will generate 
//    swap_int32(int32_t * array, uint32, uint32)
//
//  How does it do this?
//
//  There are a couple neat ideas being used here. First, when a type token is put in the parameters of 
//    DEFINE_SWAP_FUNC(type, name)
//  it is copied by the preprocessor into all areas where the word "type" is located in the function defined 
//  in the macro.
//
//  Secondly, and very usefully, one will see in the name of the function defined below that there is 
//  "##" in the function declaration. This will alert the preprocesor that it needs to stop mid-parse of 
//  the token for that word and insert the "name" parameter.
//
//  Similar code will be used in the header file to generate declarations which can be accessed by other files.
//
#define DEFINE_SWAP_FUNC(type, name)                  \
void swap_##name(void *arr, uint32_t index1, uint32_t index2) { \
    type * array = arr;                               \
    type temp = array[index1];                        \
    array[index1] = array[index2];                    \
    array[index2] = temp;                              \
}


// Signed integer types
DEFINE_SWAP_FUNC(int8_t, int8)
DEFINE_SWAP_FUNC(int16_t, int16)
DEFINE_SWAP_FUNC(int32_t, int32)
DEFINE_SWAP_FUNC(int64_t, int64)

// Unsigned integer types
DEFINE_SWAP_FUNC(uint8_t, uint8)
DEFINE_SWAP_FUNC(uint16_t, uint16)
DEFINE_SWAP_FUNC(uint32_t, uint32)
DEFINE_SWAP_FUNC(uint64_t, uint64)

// Floating-point types
DEFINE_SWAP_FUNC(float, float)
DEFINE_SWAP_FUNC(double, double)
DEFINE_SWAP_FUNC(long double, long_double)


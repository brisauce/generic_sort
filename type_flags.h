#ifndef TYPE_FLAGS_H
#define TYPE_FLAGS_H

enum types {
  NO_TYPE = 0, // this is done so a simple check can be done to see if a type is identified
  //  signed integer types
  INT8_T, 
  INT16_T,
  INT32_T,
  INT64_T,

  //  unsigned integer types
  UINT8_T,
  UINT16_T,
  UINT32_T,
  UINT64_T,

  //  floating point types
  FLOAT_T,
  DOUBLE_T,
  LONG_DOUBLE_T 
};
#endif

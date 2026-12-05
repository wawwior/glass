#ifndef GLASS__MATH_H
#define GLASS__MATH_H

#include "types.h"

static inline u32 clamp_u32(u32 x, u32 min, u32 max) {
  return x < min ? min : (x > max ? max : x);
}

#endif

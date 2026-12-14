#pragma once

#if IGNIS_ARCHITECTURE_ARM
#include "arm_neon.h"

typedef float32x4_t F32x4;
#endif

#if IGNIS_ARCHITECTURE_X86
#include "immintrin.h"

typedef __m128 F32x4;
#endif

inline func F32x4 MakeF32x4(F32 x, F32 y, F32 z, F32 w);
inline func F32x4 F32x4FromArray(F32* f);
inline func void  F32x4ToArray(F32* n, F32x4 v);
inline func F32x4 AddF32x4(F32x4 a, F32x4 b);
inline func F32x4 SubF32x4(F32x4 a, F32x4 b);
inline func F32x4 MulF32x4(F32x4 a, F32x4 b);



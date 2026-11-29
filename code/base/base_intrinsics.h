#pragma once

#if IGNIS_ARCHITECTURE_ARM
#include "arm_neon.h"

typedef float32x4_t F32x4;
#endif

func F32x4 F32x4FromArray(F32* f);

func F32x4 AddF32x4(F32x4 a, F32x4 b);

func void SetF32x4(F32* n, F32x4 v);



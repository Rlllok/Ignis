#include "base_intrinsics.h"

#if IGNIS_ARCHITECTURE_ARM
func F32x4
F32x4FromArray(F32* f) {
  return vld1q_f32(f);
}

func F32x4
AddF32x4(F32x4 a, F32x4 b) {
  F32x4 result = {0.0f, 0.0f, 0.0f, 0.0f};
  result = vaddq_f32(a, b);
  return result;
}

func void
SetF32x4(F32* n, F32x4 v) {
  vst1q_f32(n, v);
}
#endif

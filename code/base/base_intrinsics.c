#include "base_intrinsics.h"

#if IGNIS_ARCHITECTURE_ARM
inline func F32x4
MakeF32x4(F32 x, F32 y, F32 z, F32 w) {
  F32 data[4] = {x, y, z, w};
  F32x4 result = vld1q_f32(data);
  return result;
}

inline func F32x4
F32x4FromArray(F32* f) {
  return vld1q_f32(f);
}

inline func F32x4
AddF32x4(F32x4 a, F32x4 b) {
  F32x4 result = {0.0f, 0.0f, 0.0f, 0.0f};
  result = vaddq_f32(a, b);
  return result;
}

inline func F32x4
SubF32x4(F32x4 a, F32x4 b) {
  F32x4 result = {0.0f, 0.0f, 0.0f, 0.0f};
  result = vsubq_f32(a, b);
  return result;
}

inline func F32x4
MulF32x4(F32x4 a, F32x4 b) {
  F32x4 result = {0.0f, 0.0f, 0.0f, 0.0f};
  result = vmulq_f32(a, b);
  return result;
}

inline func void 
F32x4ToArray(F32* n, F32x4 v) {
  vst1q_f32(n, v);
}
#endif // IGNIS_ARCHITECTURE_ARM

#if IGNIS_ARCHITECTURE_X86
inline func F32x4
MakeF32x4(F32 x, F32 y, F32 z, F32 w) {
  F32x4 result = _mm_setr_ps(x, y, z, w);
  return result;
}

inline func F32x4
F32x4FromArray(F32* f) {
  F32x4 result = MakeF32x4(*(f + 0), *(f + 1), *(f + 2), *(f + 3));
  return result;
}

inline func void
F32x4ToArray(F32* n, F32x4 v) {
  _mm_storeu_ps(n, v);
}

inline func F32x4
AddF32x4(F32x4 a, F32x4 b) {
  F32x4 result = _mm_add_ps(a, b);
  return result;
}
#endif // IGNIS_ARCHITECTURE_X86

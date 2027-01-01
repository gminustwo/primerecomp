#include "Kyoto/Particles/SPairSinCos.hpp"

#include "Kyoto/Math/CMath.hpp"

static const float kTwoPi = 6.2831855f;

static inline float WrapAngle(float radians) {
  if (!(__builtin_fabsf(radians) <= CMath::skPi)) {
    radians += float(int(radians * (1.f / kTwoPi))) * -kTwoPi;
    const float wrapped = CMath::FastFSel(-CMath::skPi - radians, radians + kTwoPi, radians);
    radians = CMath::FastFSel(radians - CMath::skPi, radians - kTwoPi, wrapped);
  }
  return radians;
}

// Good from -pi to pi.
static inline float ParabolicSine(float radians) {
  const float y = 1.2732395f * radians - 0.4052847f * radians * __builtin_fabsf(radians);
  return 0.225f * (y * __builtin_fabsf(y) - y) + y;
}

SPairSinCos_Render SPairSinCos_Render::Build(float radians, float scale) {
  const float sine = ParabolicSine(radians) * scale;
  const float cosine = ParabolicSine(WrapAngle(radians + 1.5707964f)) * scale;
  SPairSinCos_Render result = {sine + cosine, sine - cosine};
  return result;
}

SPairSinCos SPairSinCos::Build(float radians, float scale) {
  const float sine = ParabolicSine(radians) * scale;
  const float cosine = ParabolicSine(WrapAngle(radians + 1.5707964f)) * scale;
  SPairSinCos result = {sine, cosine};
  return result;
}

#include "Kyoto/Math/CScale3f.hpp"

static const float kMaxDifference = 1e-5f;

bool CScale3f::IsUniform() const {
  return __builtin_fabsf(mX - mY) < kMaxDifference && __builtin_fabsf(mY - mZ) < kMaxDifference;
}

#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Goes toward its target through a filter over the last three values.
class CGaussianConvergenceCVector3f {
public:
  CGaussianConvergenceCVector3f(float sigma);
  CGaussianConvergenceCVector3f(float sigma, const CVector3f& initial, const CVector3f& target);
  ~CGaussianConvergenceCVector3f();

  void ResetKernel(float sigma);
  void ResetToValue(const CVector3f& value);
  void SetValue(const CVector3f& value);
  void SetSigma(float sigma);
  const CVector3f& Update();

  // The game inlines this; the name is a guess.
  inline void SetTarget(const CVector3f& target) { mTarget = target; }
  inline const CVector3f& GetValue() const { return mValue; }

private:
  float mSigma; // only SetSigma sets it
  CVector4f mKernel;
  CVector3f mTarget;
  CVector3f mValue;
  rstl::reserved_vector< CVector3f, 3 > mLast;
};
CHECK_SIZEOF(CGaussianConvergenceCVector3f, 0x54);

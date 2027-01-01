#include "Kyoto/Math/CConvergence.hpp"

#include "Kyoto/Math/CMath.hpp"

CGaussianConvergenceReal32::CGaussianConvergenceReal32(float sigma)
: CConvergence(0.f, 0.f, kCT_Gaussian)
, mSigma(sigma)
, mKernel(CMath::GaussianFilterKernel(sigma))
, mLast1(0.f)
, mLast2(0.f)
, mLast3(0.f) {}

CGaussianConvergenceReal32::CGaussianConvergenceReal32(float sigma, float initial, float target)
: CConvergence(initial, target, kCT_Gaussian)
, mSigma(sigma)
, mKernel(CMath::GaussianFilterKernel(sigma))
, mLast1(initial)
, mLast2(initial)
, mLast3(initial) {}

void CGaussianConvergenceReal32::ResetToValue(float value) {
  SetValue(value);
  mTarget = value;
}

void CGaussianConvergenceReal32::SetValue(float value) {
  mValue = value;
  mLast1 = value;
  mLast2 = value;
  mLast3 = value;
}

float CGaussianConvergenceReal32::Update(float dt) {
  mValue = CMath::GaussianFilterUpdate(mKernel, mTarget, mLast1, mLast2, mLast3);
  return mValue;
}

void CGaussianConvergenceReal32::SetSigma(float sigma) {
  mSigma = sigma;
  mKernel = CMath::GaussianFilterKernel(sigma);
}

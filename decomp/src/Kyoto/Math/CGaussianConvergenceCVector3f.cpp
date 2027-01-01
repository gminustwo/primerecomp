#include "Kyoto/Math/CGaussianConvergenceCVector3f.hpp"

#include "Kyoto/Math/CMath.hpp"

CGaussianConvergenceCVector3f::CGaussianConvergenceCVector3f(float sigma)
: mKernel(CMath::GaussianFilterKernel(sigma))
, mTarget(CVector3f::skZeroVector)
, mValue(CVector3f::skZeroVector)
, mLast(3, CVector3f::skZeroVector) {}

CGaussianConvergenceCVector3f::CGaussianConvergenceCVector3f(float sigma, const CVector3f& initial,
                                                             const CVector3f& target)
: mKernel(CMath::GaussianFilterKernel(sigma))
, mTarget(target)
, mValue(initial)
, mLast(3, initial) {}

void CGaussianConvergenceCVector3f::ResetKernel(float sigma) {
  mKernel = CMath::GaussianFilterKernel(sigma);
}

CGaussianConvergenceCVector3f::~CGaussianConvergenceCVector3f() {}

void CGaussianConvergenceCVector3f::ResetToValue(const CVector3f& value) {
  SetValue(value);
  mValue = value;
  mTarget = value;
}

void CGaussianConvergenceCVector3f::SetValue(const CVector3f& value) {
  mValue = value;
  for (CVector3f& last : mLast) {
    last = value;
  }
}

const CVector3f& CGaussianConvergenceCVector3f::Update() {
  mValue = CMath::GaussianFilterUpdate(mKernel, mTarget, mLast[0], mLast[1], mLast[2]);
  return mValue;
}

void CGaussianConvergenceCVector3f::SetSigma(float sigma) {
  mSigma = sigma;
  mKernel = CMath::GaussianFilterKernel(sigma);
}

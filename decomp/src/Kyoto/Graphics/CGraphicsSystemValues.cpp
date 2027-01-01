#include "Kyoto/Graphics/CGraphicsSystemValues.hpp"

CGraphicsSystemValues::CGraphicsSystemValues() {}

CGraphicsSystemValues::~CGraphicsSystemValues() {}

void CGraphicsSystemValues::SetAbsoluteModularTime(float time) {
  mValues.mAbsoluteModularTime = time;
  mChanged = true;
}

float CGraphicsSystemValues::GetAbsoluteModularTime() const { return mValues.mAbsoluteModularTime; }

void CGraphicsSystemValues::SetInverseTonemapExposure(float exposure) {
  mValues.mInverseTonemapExposure = exposure;
  mChanged = true;
}

float CGraphicsSystemValues::GetInverseTonemapExposure() const {
  return mValues.mInverseTonemapExposure;
}

SGlobalSystemValues_POD::SGlobalSystemValues_POD()
: mAbsoluteModularTime(0.f), x4_(0.f), mInverseTonemapExposure(1.f), xc_(0.f) {}

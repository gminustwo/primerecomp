#pragma once

#include "types.h"

class CGraphicsDeviceContext;

// Has the shaders use another exposure for as long as it lives.
class CScopedInverseExposureOverride {
public:
  CScopedInverseExposureOverride(CGraphicsDeviceContext& context, float inverseExposure);
  ~CScopedInverseExposureOverride();

private:
  CGraphicsDeviceContext& mContext;
  float mSaved;
};
CHECK_SIZEOF(CScopedInverseExposureOverride, 0x10);

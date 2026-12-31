#include "Kyoto/Graphics/CScopedInverseExposureOverride.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"

CScopedInverseExposureOverride::CScopedInverseExposureOverride(CGraphicsDeviceContext& context, float inverseExposure)
: mContext(context), mSaved(context.SystemValues().GetInverseTonemapExposure()) {
  mContext.SystemValues().SetInverseTonemapExposure(inverseExposure);
}

CScopedInverseExposureOverride::~CScopedInverseExposureOverride() {
  mContext.SystemValues().SetInverseTonemapExposure(mSaved);
}

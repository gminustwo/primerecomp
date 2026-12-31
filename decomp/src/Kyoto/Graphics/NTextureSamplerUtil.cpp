#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"

static const ETextureWrap kTW_ClampToBorder = ETextureWrap(4); // the name is a guess

namespace NTextureSamplerUtil {
bool sampler_in_valid_configuration(const SBuildTextureSamplerParams& params);

// One that shows its border needs one.
bool sampler_in_valid_configuration(const SBuildTextureSamplerParams& params) {
  if (params.mWrapU == kTW_ClampToBorder || params.mWrapW == kTW_ClampToBorder || params.mWrapV == kTW_ClampToBorder) {
    return params.mBorder != kTB_None;
  }
  return true;
}
} // namespace NTextureSamplerUtil

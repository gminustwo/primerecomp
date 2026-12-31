#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"

const float SBuildTextureSamplerParams::skDefaultMinLOD = 0.0f;
const float SBuildTextureSamplerParams::skDefaultMaxLOD = 16.0f;
const float SBuildTextureSamplerParams::skDefaultLODBias = 0.0f;
const ETextureBorder SBuildTextureSamplerParams::skDefaultBorder = kTB_None;
const ETextureAnisotropicRatio SBuildTextureSamplerParams::skDefaultAnisoRatio =
    ETextureAnisotropicRatio(0);

// The first two filters have one of the same number.
static inline ETextureMipFilter MipFilterFor(ETextureFilter filter) {
  return int(filter) >= -1 && int(filter) <= 1 ? ETextureMipFilter(filter) : kTMF_None;
}

SBuildTextureSamplerParams SBuildTextureSamplerParams::Invalid() {
  return SBuildTextureSamplerParams(kTF_None, kTMF_None, kTW_None, kTW_None, kTW_None, kCF_None,
                                    skDefaultMinLOD, skDefaultMaxLOD, skDefaultLODBias, kTB_None,
                                    kTAR_None);
}

SBuildTextureSamplerParams SBuildTextureSamplerParams::Simple(ETextureFilter filter,
                                                              ETextureWrap wrap,
                                                              ETextureBorder border) {
  return Simple(filter, wrap, wrap, wrap, border);
}

SBuildTextureSamplerParams SBuildTextureSamplerParams::Simple(ETextureFilter filter,
                                                              ETextureWrap wrapU,
                                                              ETextureWrap wrapV,
                                                              ETextureWrap wrapW,
                                                              ETextureBorder border) {
  return SBuildTextureSamplerParams(filter, MipFilterFor(filter), wrapU, wrapV, wrapW, kCF_None,
                                    skDefaultMinLOD, skDefaultMaxLOD, skDefaultLODBias, border,
                                    skDefaultAnisoRatio);
}

void SBuildTextureSamplerParams::MergeInOverrideParams(
    SBuildTextureSamplerParams& params, const SBuildTextureSamplerParams& overrides) {
  if (overrides.mFilter != kTF_None) {
    params.mFilter = overrides.mFilter;
  }
  if (overrides.mMipFilter != kTMF_None) {
    params.mMipFilter = overrides.mMipFilter;
  }
  if (overrides.mWrapU != kTW_None) {
    params.mWrapU = overrides.mWrapU;
  }
  if (overrides.mWrapV != kTW_None) {
    params.mWrapV = overrides.mWrapV;
  }
  if (overrides.mWrapW != kTW_None) {
    params.mWrapW = overrides.mWrapW;
  }
  if (overrides.mCompare != kCF_None) {
    params.mCompare = overrides.mCompare;
  }
  if (overrides.mBorder != kTB_None) {
    params.mBorder = overrides.mBorder;
  }
  if (overrides.mAnisotropy != kTAR_None) {
    params.mAnisotropy = overrides.mAnisotropy;
  }
  params.mMinLod = overrides.mMinLod;
  params.mMaxLod = overrides.mMaxLod;
  params.mLodBias = overrides.mLodBias;
  params.x2c_ = params.x2c_ || overrides.x2c_;
}

SBuildTextureSamplerParams::SBuildTextureSamplerParams(
    ETextureFilter filter, ETextureMipFilter mipFilter, ETextureWrap wrapU, ETextureWrap wrapV,
    ETextureWrap wrapW, ECompareFunction compare, float minLod, float maxLod, float lodBias,
    ETextureBorder border, ETextureAnisotropicRatio anisotropy)
: mFilter(filter)
, mMipFilter(mipFilter)
, mWrapU(wrapU)
, mWrapV(wrapV)
, mWrapW(wrapW)
, mCompare(compare)
, mMinLod(minLod)
, mMaxLod(maxLod)
, mLodBias(lodBias)
, mBorder(border)
, mAnisotropy(anisotropy)
, x2c_(false) {}

bool SBuildTextureSamplerParams::operator==(const SBuildTextureSamplerParams& other) const {
  return mFilter == other.mFilter && mMipFilter == other.mMipFilter && mWrapU == other.mWrapU &&
         mWrapV == other.mWrapV && mWrapW == other.mWrapW && mCompare == other.mCompare &&
         mMinLod == other.mMinLod && mMaxLod == other.mMaxLod && mLodBias == other.mLodBias &&
         mBorder == other.mBorder && mAnisotropy == other.mAnisotropy && x2c_ == other.x2c_;
}

CGraphicsTextureSampler::CGraphicsTextureSampler()
: mParams(SBuildTextureSamplerParams::Invalid()) {}

CGraphicsTextureSampler::~CGraphicsTextureSampler() {}

void CGraphicsTextureSampler::SetData(const SBuildTextureSamplerParams& params) {
  mParams = params;
}

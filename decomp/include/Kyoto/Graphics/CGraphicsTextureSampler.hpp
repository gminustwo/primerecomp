#pragma once

#include "types.h"

enum ETextureFilter : int { kTF_None = -1 };
enum ETextureMipFilter : int { kTMF_None = -1 };
enum ETextureWrap : int { kTW_None = -1, kTW_Wrap }; // the second name is a guess
enum ETextureBorder : int { kTB_None = -1 };
enum ETextureAnisotropicRatio : int { kTAR_None = -1 };
enum ECompareFunction : int { kCF_None = -1, kCF_Greater = 4, kCF_GreaterEqual = 6 };

// How to read a texture. In an override, None leaves what the texture has.
struct SBuildTextureSamplerParams {
  SBuildTextureSamplerParams(ETextureFilter filter, ETextureMipFilter mipFilter, ETextureWrap wrapU,
                             ETextureWrap wrapV, ETextureWrap wrapW, ECompareFunction compare,
                             float minLod, float maxLod, float lodBias, ETextureBorder border,
                             ETextureAnisotropicRatio anisotropy);

  static SBuildTextureSamplerParams Invalid();
  static SBuildTextureSamplerParams Simple(ETextureFilter filter, ETextureWrap wrap,
                                           ETextureBorder border);
  static SBuildTextureSamplerParams Simple(ETextureFilter filter, ETextureWrap wrapU,
                                           ETextureWrap wrapV, ETextureWrap wrapW,
                                           ETextureBorder border);
  static void MergeInOverrideParams(SBuildTextureSamplerParams& params,
                                    const SBuildTextureSamplerParams& overrides);

  bool operator==(const SBuildTextureSamplerParams& other) const;

  static const ETextureBorder skDefaultBorder;
  static const float skDefaultMinLOD;
  static const float skDefaultMaxLOD;
  static const float skDefaultLODBias;
  static const ETextureAnisotropicRatio skDefaultAnisoRatio;

  ETextureFilter mFilter;
  ETextureMipFilter mMipFilter;
  ETextureWrap mWrapU;
  ETextureWrap mWrapV;
  ETextureWrap mWrapW;
  ECompareFunction mCompare;
  float mMinLod; // the names of these three are guesses
  float mMaxLod;
  float mLodBias;
  ETextureBorder mBorder;
  ETextureAnisotropicRatio mAnisotropy;
  bool x2c_;
};
CHECK_SIZEOF(SBuildTextureSamplerParams, 0x30);

class CGraphicsTextureSampler {
public:
  CGraphicsTextureSampler();
  virtual ~CGraphicsTextureSampler();

  void SetData(const SBuildTextureSamplerParams& params);

  inline const SBuildTextureSamplerParams& GetParams() const { return mParams; }

private:
  SBuildTextureSamplerParams mParams;
};
CHECK_SIZEOF(CGraphicsTextureSampler, 0x38);

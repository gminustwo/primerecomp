#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// How a material reads one of its textures.
struct STextureUsageInfo {
  STextureUsageInfo();
  STextureUsageInfo(uint texCoordIndex, ETextureFilter filter, ETextureWrap wrap,
                    ETextureBorder border);
  STextureUsageInfo(uint texCoordIndex, ETextureFilter filter, ETextureWrap wrapU,
                    ETextureWrap wrapV, ETextureWrap wrapW, ETextureBorder border);
  STextureUsageInfo(CInputStream& in);

  void PutTo(COutputStream& out) const;

  static STextureUsageInfo WithCustomTexCoordIndex(uint index);

  uint mTexCoordIndex;
  ETextureFilter mFilter;
  ETextureWrap mWrapU;
  ETextureWrap mWrapV;
  ETextureWrap mWrapW;
  ETextureAnisotropicRatio mAnisotropy;
  ETextureBorder mBorder;
};
CHECK_SIZEOF(STextureUsageInfo, 0x1c);

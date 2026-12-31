#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"

class CVolumetricFogMaterialData final : public CMaterialData {
public:
  CVolumetricFogMaterialData(EMaterialDataId id, float param0, float param1, float param2,
                             float param3, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

  inline CVector4f GetFogParams() const { return CVector4f(x10_, x14_, x18_, x1c_); }
  inline const CGraphicsTextureToken* GetTexture() const { return mTexture.get(); }
  inline void SetParams(float param0, float param1, float param2) {
    x10_ = param0;
    x14_ = param1;
    x18_ = param2;
  }
  inline void SetTexture(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) { mTexture = texture; }

private:
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
};
CHECK_SIZEOF(CVolumetricFogMaterialData, 0x30);

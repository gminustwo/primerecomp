#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"

class CColor4f;

class CFogShapeMaterialData : public CMaterialData {
public:
  CFogShapeMaterialData(EMaterialDataId id);
  CFogShapeMaterialData(EMaterialDataId id,
                        const rstl::ncrc_ptr< CGraphicsTextureToken >& depthDensityRamp,
                        const rstl::ncrc_ptr< CGraphicsTextureToken >& colorRamp,
                        const CColor4f& fogColor, float inverseFogDepth,
                        const CVector4f& colorRampTransform);
  ~CFogShapeMaterialData() override;

  void SetColorRampTransform(const CVector4f& transform);

  const CGraphicsTextureToken* GetDepthDensityRampTexture() const;
  const CGraphicsTextureToken* GetColorRampTexture() const;
  const CVector4f& GetFogParams() const;
  const CVector4f& GetColorRampParams() const;
  float GetInverseFogDepth() const;

private:
  rstl::ncrc_ptr< CGraphicsTextureToken > mDepthDensityRamp;
  rstl::ncrc_ptr< CGraphicsTextureToken > mColorRamp;
  CVector4f mFogParams; // the color without its alpha, and the inverse fog depth
  CVector4f mColorRampParams;
};
CHECK_SIZEOF(CFogShapeMaterialData, 0x50);

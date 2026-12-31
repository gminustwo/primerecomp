#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"

// Particles that thin out near what is behind them: what they share in a scene.
class CDepthFxSceneMaterialData : public CMaterialData {
public:
  CDepthFxSceneMaterialData(const rstl::ncrc_ptr< CGraphicsTextureToken >& colorDensityMap,
                            const rstl::ncrc_ptr< CGraphicsTextureToken >& depthMap);
  ~CDepthFxSceneMaterialData() override;

  static EMaterialDataId GetDataId();

  inline const CGraphicsTextureToken* GetColorDensityMap() const { return mColorDensityMap.get(); }
  inline const CGraphicsTextureToken* GetDepthMap() const { return mDepthMap.get(); }
  // The names are guesses.
  inline void SetColorDensityMap(const rstl::ncrc_ptr< CGraphicsTextureToken >& map) { mColorDensityMap = map; }
  inline void SetDepthMap(const rstl::ncrc_ptr< CGraphicsTextureToken >& map) { mDepthMap = map; }

private:
  rstl::ncrc_ptr< CGraphicsTextureToken > mColorDensityMap;
  rstl::ncrc_ptr< CGraphicsTextureToken > mDepthMap;
};
CHECK_SIZEOF(CDepthFxSceneMaterialData, 0x30);

// And what each has of its own.
class CDepthFxNodeMaterialData : public CMaterialData {
public:
  CDepthFxNodeMaterialData(float fogDepth, float param1,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& depthDensityRamp);
  ~CDepthFxNodeMaterialData() override;

  inline const CGraphicsTextureToken* GetDepthDensityRamp() const {
    return mDepthDensityRamp.get();
  }
  inline const CVector4f& GetFogParams() const { return mFogParams; }
  inline void SetInverseDepth(float value) { mFogParams.SetX(value); } // the name is a guess

private:
  CVector4f mFogParams; // one over the depth first
  rstl::ncrc_ptr< CGraphicsTextureToken > mDepthDensityRamp;
};
CHECK_SIZEOF(CDepthFxNodeMaterialData, 0x30);

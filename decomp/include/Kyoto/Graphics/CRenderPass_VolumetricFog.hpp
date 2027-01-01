#pragma once

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CSceneRenderContext;
struct SVolumetricFogDynamicData;
struct SVolumetricFogRegionData;

// Works out how much light the fog scatters in a grid of cells before the camera, adds it up from the camera on, and
// draws it over the picture. The names of the fields are guesses.
class CRenderPass_VolumetricFog {
public:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture; // the name is a guess

  CRenderPass_VolumetricFog();
  ~CRenderPass_VolumetricFog();

  bool Generate(CGraphicsDeviceContext& context, const CCameraSceneNode& camera,
                const CSceneRenderContext& renderContext, const SVolumetricFogDynamicData& dynamicData,
                const SVolumetricFogRegionData& regions, const TTexture& attenuation);
  bool Initialize(const CSceneRenderContext& renderContext);
  bool Render(CGraphicsDeviceContext& context, const CCameraSceneNode& camera, const TTexture& depth,
              const SVolumetricFogDynamicData& dynamicData);

  const CMaterialInstanceData* GetDepthFxMtrl() const;
  const CMaterialInstanceData* GetAdditiveDepthFxMtrl() const;

private:
  rstl::ncrc_ptr< CScalableRenderTargetTexture > mCellsTarget; // the cells next to each other
  rstl::ncrc_ptr< CScalableRenderTargetTexture > mVolumeTarget;
  TTexture mCells;
  TTexture mVolume; // what the fog looks like up to there
  TTexture x40_;
  rstl::single_ptr< CMaterialInstanceData > mParamsMaterial;
  rstl::single_ptr< CMaterialInstanceData > mCellsMaterial;
  rstl::single_ptr< CMaterialInstanceData > mVolumeMaterial;
  rstl::single_ptr< CMaterialInstanceData > mRenderMaterial;
  rstl::single_ptr< CMaterialInstanceData > mDepthFxMaterial;
  rstl::single_ptr< CMaterialInstanceData > mAdditiveDepthFxMaterial;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
};
CHECK_SIZEOF(CRenderPass_VolumetricFog, 0x90);

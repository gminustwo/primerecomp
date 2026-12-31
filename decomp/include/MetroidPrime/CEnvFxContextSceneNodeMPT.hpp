#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "MetroidPrime/CEnvFxContextSceneNodeMPTProxy.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CMaterialInstance;
class CSceneRenderContext;
class CSceneTonemapParams;

// Draws the snow, the rain or what floats in water around the player. The names of the fields are guesses.
class CEnvFxContextSceneNodeMPT final : public CContextSceneNode {
public:
  enum EQuadOrient : int {
    kQO_Camera, // the names of the values are guesses
    kQO_Down
  };

  CEnvFxContextSceneNodeMPT(CScene& scene, TNodeId id, const CEnvFxContextSceneNodeMPTCreateData& createData,
                            const rstl::ncrc_ptr< CEnvFxContextSceneNodeMPTData >& data);
  ~CEnvFxContextSceneNodeMPT() override;
  void PullTransferData(CScene& scene) override;

  void Render(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
              const CSceneTonemapParams& tonemapParams);

private:
  typedef rstl::optional_object< CToken > TTexture;
  typedef rstl::single_ptr< CMaterialInstanceData > TMaterial;

  void RenderRain(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                  const CCameraSceneNode& camera, const CSceneTonemapParams& tonemapParams, uint count);
  void RenderSnow(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                  const CCameraSceneNode& camera, const CSceneTonemapParams& tonemapParams, uint count);
  void RenderUnderwater(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                        const CCameraSceneNode& camera, const CSceneTonemapParams& tonemapParams, uint count);
  void RenderScreenFacingQuads(CGraphicsDeviceContext& context, const CCameraSceneNode& camera, uint count,
                               float height, float width, CMaterialInstance& instance, EBlendMode blendMode,
                               EQuadOrient orient);

  inline bool PrepareMaterial(TMaterial& material, const TTexture& flakes, int mode);
  inline void SetParams(CMaterialInstanceData& material, const CSceneTonemapParams& tonemapParams, float opacity);

  CEnvFxContextSceneNodeMPTCreateData mCreateData;
  SEnvFxRenderData mRenderData;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mInstances;
  uint mInstancesSize;
  TMaterial mRainMaterial;
  TMaterial mSnowMaterial;
  TMaterial mUnderwaterMaterial;
  rstl::ncrc_ptr< SLdrEnvFxLooseData > mLooseData;
  TTexture mGradientTexture;
  TTexture mRainTexture;
  TTexture mSnowTexture;
  TTexture mUnderwaterTexture;
};
CHECK_SIZEOF(CEnvFxContextSceneNodeMPT, 0x160);

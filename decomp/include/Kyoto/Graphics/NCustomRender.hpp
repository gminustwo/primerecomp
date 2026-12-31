#pragma once

#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/IRenderSceneNodeCustomData.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CRenderSceneNode;
class CScene;
class CSceneRenderBins;
class CSceneRenderContext;

// Requests to a node to draw itself in some way of its own. The names of the ids and fields are guesses.
namespace NCustomRender {

// Those that any node may get; the ids of a node's own start at 0.
enum ECommonCommand { kCC_RenderMaterialOverride = 0xffffbff, kCC_ShadowMap = 0xffffc02 };

// Which levels of detail are drawn into a shadow map: that of the picture plus a number, within limits.
struct SShadowMapLodParams {
  uchar mMin;
  signed char mBias;
  uchar mMax;
};
CHECK_SIZEOF(SShadowMapLodParams, 0x3);

// Draws the node with something else in its materials.
class CRenderMaterialOverrideCommand : public IRenderSceneNodeCustomData {
public:
  CRenderMaterialOverrideCommand(rstl::single_ptr< CMaterialInstanceData >&& data,
                                 const rstl::optional_object< CGraphicsState >& state);
  ~CRenderMaterialOverrideCommand() override;
  int GetId() const override;
  CRenderMaterialOverrideCommand& operator=(CRenderMaterialOverrideCommand&& other);

  rstl::single_ptr< CMaterialInstanceData > mData;
  rstl::optional_object< CGraphicsState > mState;
};
CHECK_SIZEOF(CRenderMaterialOverrideCommand, 0x128);

class CShadowMapCommand : public IRenderSceneNodeCustomData {
public:
  CShadowMapCommand(const SShadowMapLodParams& lod);
  ~CShadowMapCommand() override;
  int GetId() const override;

  SShadowMapLodParams mLod;
};
CHECK_SIZEOF(CShadowMapCommand, 0x10);

void pre_render_for_context_custom(CRenderSceneNode& node, CScene& scene, CGraphicsDeviceContext& device,
                                   CSceneRenderContext& context, IRenderSceneNodeCustomData* data,
                                   CSceneRenderBins& bins);
void render_unsorted_custom(const CRenderSceneNode& node, const CScene& scene, CGraphicsDeviceContext& device,
                            CSceneRenderContext& context, const IRenderSceneNodeCustomData* data);
void render_sorted_custom(const CRenderSceneNode& node, const CScene& scene, CGraphicsDeviceContext& device,
                          CSceneRenderContext& context, const IRenderSceneNodeCustomData* data);
void render_skybox(CScene& scene, CGraphicsDeviceContext& device, CSceneRenderContext& context, ushort list,
                   float depth);

} // namespace NCustomRender

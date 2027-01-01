#include "Kyoto/Graphics/NCustomRender.hpp"

#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSkyboxSceneNode.hpp"
#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"

namespace NCustomRender {

CRenderMaterialOverrideCommand::CRenderMaterialOverrideCommand(rstl::single_ptr< CMaterialInstanceData >&& data,
                                                               const rstl::optional_object< CGraphicsState >& state)
: mData(rstl::move(data)), mState(state) {}

CRenderMaterialOverrideCommand::~CRenderMaterialOverrideCommand() {}

int CRenderMaterialOverrideCommand::GetId() const { return kCC_RenderMaterialOverride; }

CRenderMaterialOverrideCommand& CRenderMaterialOverrideCommand::operator=(CRenderMaterialOverrideCommand&& other) {
  mData = rstl::move(other.mData);
  if (&mState != &other.mState) {
    if (other.mState.valid()) {
      mState.assign(rstl::move(*other.mState));
    } else {
      mState.clear();
    }
  }
  return *this;
}

CShadowMapCommand::CShadowMapCommand(const SShadowMapLodParams& lod) : mLod(lod) {}

CShadowMapCommand::~CShadowMapCommand() {}

int CShadowMapCommand::GetId() const { return kCC_ShadowMap; }

void pre_render_for_context_custom(CRenderSceneNode& node, CScene& scene, CGraphicsDeviceContext& device,
                                   CSceneRenderContext& context, IRenderSceneNodeCustomData* data,
                                   CSceneRenderBins& bins) {
  node.PreRenderForContextCustom(scene, device, context, data, bins);
  node.PreRenderForContextCustomConcurrent(scene, device, context, data, bins);
}

void render_unsorted_custom(const CRenderSceneNode& node, const CScene& scene, CGraphicsDeviceContext& device,
                            CSceneRenderContext& context, const IRenderSceneNodeCustomData* data) {
  node.RenderUnsortedCustom(scene, device, context, data);
  node.RenderUnsortedCustomConcurrent(scene, device, context, data);
}

void render_sorted_custom(const CRenderSceneNode& node, const CScene& scene, CGraphicsDeviceContext& device,
                          CSceneRenderContext& context, const IRenderSceneNodeCustomData* data) {
  node.RenderDepthSortedCustom(scene, device, context, data);
}

void render_skybox(CScene& scene, CGraphicsDeviceContext& device, CSceneRenderContext& context, ushort list,
                   float depth) {
  const CRenderSceneNode* const node = scene.GetFirstActiveRenderNodeByListId(list);
  if (node == nullptr) {
    return;
  }
  const NSceneRenderGraphs::SContext pass(scene, context, kMT_ForwardRender, kMP_Unsorted);
  const CSkyboxRenderCommand command(depth);
  node->RenderUnsortedCustom(scene, device, context, &command);
  node->RenderUnsortedCustomConcurrent(scene, device, context, &command);
}

} // namespace NCustomRender

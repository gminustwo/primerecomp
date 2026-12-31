#include "Kyoto/Graphics/CProjectedSimpleShadowReceiverSceneNode.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/CSimpleShadowSceneNode.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenPtrData.hpp"
#include "Kyoto/Materials/CSimpleShadowMaterialData.hpp"
#include "Kyoto/Materials/NMaterialSimpleShadowReceiver.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "rstl/optional_object.hpp"

namespace Receiver = NMaterialSimpleShadowReceiver;

CProjectedSimpleShadowReceiverSceneNode::CProjectedSimpleShadowReceiverSceneNode(
    CScene& scene, TNodeId id, const CProjectedSimpleShadowReceiverSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CProjectedSimpleShadowReceiverSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mBounds(CAABox::skInvertedBox)
, mRenderable(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mRequester)
, mMaterial(Receiver::build_projected_simple_shadow_receiver_instance(
      rstl::single_ptr< CProjectedSimpleShadowMaterialData >(
          NEW CProjectedSimpleShadowMaterialData(Receiver::get_simple_shadow_projected_receiver_data_id())),
      rstl::single_ptr< CMaterialTextureData >(
          NEW CMaterialTextureTokenPtrData(Receiver::get_simple_shadow_texture_data_id(), nullptr))))
, mShadowData(static_cast< CProjectedSimpleShadowMaterialData* >(
      mMaterial->ComplexData(Receiver::get_simple_shadow_projected_receiver_data_id())))
, mTextureData(static_cast< CMaterialTextureTokenPtrData* >(
      mMaterial->TextureData(Receiver::get_simple_shadow_texture_data_id())))
, mDepthBias(createData.mDepthBias) {
  mRenderable.UpdateModelReadiness(scene, nullptr);
}

CProjectedSimpleShadowReceiverSceneNode::~CProjectedSimpleShadowReceiverSceneNode() {}

void CProjectedSimpleShadowReceiverSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (mActive) {
    const CProjectedSimpleShadowReceiverSceneNodeData& data =
        static_cast< const CProjectedSimpleShadowReceiverSceneNodeData& >(*mData);
    mRenderable.SetTransform(data.mTransform);
    mCasters = data.mCasters;
  }
}

void CProjectedSimpleShadowReceiverSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query,
                                                                 CSceneRenderQueryResult& result) {
  CRenderSceneNode::ProcessRenderQuery(query, result);
  if (mActive && CheckNodePassesQuery(query, mRenderable)) {
    result.Add(this);
  }
}

void CProjectedSimpleShadowReceiverSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  mRenderable.Simulate(dt);
}

void CProjectedSimpleShadowReceiverSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  mRenderable.UpdateModelReadiness(scene, nullptr);
  if (mRenderable.IsReady()) {
    mBounds = mRenderable.GetBounds();
  }
}

void CProjectedSimpleShadowReceiverSceneNode::PreRenderForContextConcurrent(const CScene& scene,
                                                                            CGraphicsDeviceContext& context,
                                                                            const CSceneRenderContext& renderContext,
                                                                            CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mRenderable);
  if (x31_2_) {
    if (!mPreRendered) {
      mPreRendered = true;
      mRenderable.PreRenderForFirstVisible(scene);
    }
    mRenderable.PreRenderForContext(scene, renderContext, bins);
    bins.Sort(kSRS_Sorted).AddSortEntry(SSceneRenderSortEntry(this, mBounds));
  }
}

void CProjectedSimpleShadowReceiverSceneNode::RenderDepthSortedEntry(const CScene& scene,
                                                                     CGraphicsDeviceContext& context,
                                                                     CSceneRenderContext& renderContext,
                                                                     const SSceneRenderSortEntry& entry) const {
  CRenderSceneNode::RenderDepthSortedEntry(scene, context, renderContext, entry);
  if (mCasters.size() == 0) {
    return;
  }
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDTE_Enabled, ECompareFunction(4), kDWE_Disabled));
  state.SetBlendMode(SBlendModeState(EBlendMode(2)));
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  if (mDepthBias.x0_.valid()) {
    depthBias.emplace(context, mBounds, *mDepthBias.x0_);
  }
  const int count = mCasters.size();
  for (int i = 0; i < count; ++i) {
    const SProjectedSimpleShadowCasterData& caster = mCasters[i];
    if (caster.mShadow.get() != nullptr) {
      const CAABox2i pixels = CGraphicsMath::ProjectToViewportSpace(
          context.GetViewport(), context.TransformCache().GetViewToClip(), context.TransformCache().GetWorldToView(),
          caster.mVisibleBounds);
      if (pixels.GetWidth() > 0 && pixels.GetHeight() > 0) {
        state.SetScissorTest(SScissorTestState::Enabled(pixels));
        mShadowData->SetShadowBounds(caster.mShadowBounds);
        mShadowData->SetOpacityMax(caster.mOpacityMax);
        mShadowData->SetOpacityAttenuation(caster.mOpacityAttenuation);
        mShadowData->SetSizeScaleMin(caster.mSizeScaleMin);
        mShadowData->SetSizeScaleAttenuation(caster.mSizeScaleAttenuation);
        mTextureData->SetTextureData(
            static_cast< const CSimpleShadowSceneNode* >(scene.GetRenderNodeByHandle(*caster.mShadow))
                ->GetTextureData());
        CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                                renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1,
                                                0);
        drawContext.mInstance.Append(GetOverrideData());
        context.BindState(state);
        mRenderable.RenderAllNoState(context, drawContext, 0);
      }
    }
    state.SetScissorTest(SScissorTestState::Disabled());
    context.BindState(state);
  }
}

const CMaterialInstanceData* CProjectedSimpleShadowReceiverSceneNode::GetOverrideData() const {
  return mMaterial.get() != nullptr && mMaterial->IsReady() ? mMaterial.get() : nullptr;
}

const CTransform4f& CProjectedSimpleShadowReceiverSceneNode::GetTransform() const {
  return mRenderable.GetTransform();
}

const CAABox& CProjectedSimpleShadowReceiverSceneNode::GetBounds() const { return mBounds; }

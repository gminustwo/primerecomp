#include "Kyoto/Graphics/CSkyboxSceneNode.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Math/CMath.hpp"

CSkyboxRenderCommand::CSkyboxRenderCommand(float depth) : mDepth(depth) {}

CSkyboxRenderCommand::~CSkyboxRenderCommand() {}

int CSkyboxRenderCommand::GetId() const { return kId; }

CSkyboxSceneNode::CSkyboxSceneNode(CScene& scene, TNodeId id, const CSkyboxSceneNodeCreateData& createData,
                                   const rstl::ncrc_ptr< CSkyboxSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mBounds(CAABox::skInvertedBox)
, mRenderable(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mRequester)
, mColorModulate(1.f, 1.f, 1.f, 1.f) {
  UpdateModelReadiness(scene);
}

void CSkyboxSceneNode::UpdateModelReadiness(CScene& scene) {
  if (!mRenderable.IsReady()) {
    mRenderable.UpdateModelReadiness(scene, nullptr);
  }
}

CSkyboxSceneNode::~CSkyboxSceneNode() {}

void CSkyboxSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (mActive) {
    const CSkyboxSceneNodeData& data = static_cast< const CSkyboxSceneNodeData& >(*mData);
    mRenderable.SetTransform(data.mTransform);
    mColorModulate = data.mColorModulate;
  }
}

void CSkyboxSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {}

void CSkyboxSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  mRenderable.Simulate(dt);
}

void CSkyboxSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  UpdateModelReadiness(scene);
  if (mRenderable.IsReady()) {
    mBounds = mRenderable.GetBounds();
  }
}

void CSkyboxSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                     const CSceneRenderContext& renderContext,
                                                     CSceneRenderBins& bins) {}

void CSkyboxSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                              CSceneRenderContext& renderContext,
                                              const SSceneRenderSortEntry& entry) const {}

void CSkyboxSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                      const CSceneRenderContext& renderContext,
                                                      const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr || data->GetId() != CSkyboxRenderCommand::kId || !mRenderable.IsReady()) {
    return;
  }
  const CCameraSceneNode* camera = scene.GetDrawCamera();
  CGraphicsTransformCache& transforms = context.TransformCache();
  transforms.BindRetroViewToWorld(camera->GetCameraToWorld().WithTranslation(CVector3f::skZeroVector));

  // The camera sees as far as the corner that is farther away.
  const CAABox& bounds = GetBounds();
  const CTransform4f& xf = camera->GetCameraToWorld();
  const CVector3f fromMin = CVector3f(xf.Get(0, 3) - bounds.GetMinPoint().GetX(),
                                      xf.Get(1, 3) - bounds.GetMinPoint().GetY(),
                                      xf.Get(2, 3) - bounds.GetMinPoint().GetZ());
  const CVector3f fromMax = CVector3f(xf.Get(0, 3) - bounds.GetMaxPoint().GetX(),
                                      xf.Get(1, 3) - bounds.GetMaxPoint().GetY(),
                                      xf.Get(2, 3) - bounds.GetMaxPoint().GetZ());
  const float minSquared = fromMin.MagSquared();
  const float maxSquared = fromMax.MagSquared();
  const SProjectionState& cameraProjection = camera->GetProjectionState();
  const float farthest = CMath::SqrtF(maxSquared < minSquared ? minSquared : maxSquared);
  SProjectionState projection = cameraProjection;
  projection.mFar = farthest;
  transforms.BindProjectionState(projection);

  const float depth = static_cast< const CSkyboxRenderCommand& >(*data).mDepth;
  const CScopedDepthRangeResetter depthRange(context, depth - 0.001f, depth);
  CModelRenderState state;
  state.mOverrides |= CModelRenderState::kOM_Color | CModelRenderState::kOM_NoDepthWrite;
  state.mColor = mColorModulate;
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &state, nullptr, nullptr, 1, 0);
  drawContext.mNoDepthFx = true;
  mRenderable.RenderUnsorted(context, drawContext, 0);
  mRenderable.RenderSorted(context, drawContext, 0);
  transforms.BindProjectionState(cameraProjection);
  transforms.BindRetroViewToWorld(camera->GetCameraToWorld());
}

const CAABox& CSkyboxSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CSkyboxSceneNode::GetTransform() const { return CTransform4f::skIdentity; }

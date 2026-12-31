#include "Kyoto/Graphics/CWorldModelSceneNode.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/NRenderDecalCommands.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "rstl/optional_object.hpp"

namespace NModelSceneNodeUtil {
uchar get_gbuffer_render_flags(NModelSceneNode::TFlags flags);
} // namespace NModelSceneNodeUtil

CWorldModelSceneNode::CWorldModelSceneNode(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                                           const rstl::ncrc_ptr< CModelSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mBounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f))
, mRenderable(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mArea, createData.mAtlas)
, mGBufferFlags(NModelSceneNodeUtil::get_gbuffer_render_flags(createData.mFlags)) {
  mRenderable.UpdateModelReadiness(scene);
}

CWorldModelSceneNode::~CWorldModelSceneNode() {}

void CWorldModelSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  const CModelSceneNodeData& data = static_cast< const CModelSceneNodeData& >(*mData);
  mState = data.mState;
  mRenderable.SetTransform(data.mTransform);
  mRenderable.SetDrawFlags(data.mDrawFlags);
}

void CWorldModelSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, mRenderable)) {
    result.Add(this);
  }
}

void CWorldModelSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  mRenderable.Simulate(dt);
}

void CWorldModelSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  mRenderable.UpdateModelReadiness(scene);
  if (mRenderable.IsReady()) {
    mBounds = mRenderable.GetBounds();
    mRenderable.PreRenderForScene();
  }
}

void CWorldModelSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                         const CSceneRenderContext& renderContext,
                                                         CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mRenderable);
  if (!x31_2_) {
    return;
  }
  if (!mPreRendered) {
    mPreRendered = true;
    mRenderable.PreRenderForFirstVisible(scene);
  }
  mRenderable.PreRenderForContext(scene, renderContext, GetFrustumForNode(*renderContext.mQuery), bins);
  mRenderable.AddUnsortedMeshes(bins.Sort(kSRS_UnsortedConcurrent),
                                renderContext.mRenderPass == CSceneRenderContext::kRP_2 ? kMG_Shadow : kMG_Unsorted, *this);
  mRenderable.AddSortedMeshes(bins.Sort(kSRS_Sorted), *this);
}

void CWorldModelSceneNode::RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                         const CSceneRenderContext& renderContext,
                                                         const SSceneRenderSortEntry& entry) const {
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1, 0);
  if (renderContext.mTechnique == EMaterialTechnique(2)) {
    drawContext.AddGBufferFlags(NGBuffer::TRenderFlags(mGBufferFlags));
  }
  mRenderable.RenderSortEntry(context, renderContext, drawContext, entry, mGroupId);
}

void CWorldModelSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                          const CSceneRenderContext& renderContext,
                                                          const IRenderSceneNodeCustomData* data) const {
  CRenderSceneNode::RenderUnsortedCustomConcurrent(scene, context, renderContext, data);
  if (data != nullptr && data->GetId() == NRenderDecal::CDecalForwardRenderCommand::kId) {
    RenderDecalCustom(context, renderContext, static_cast< const NRenderDecal::CDecalForwardRenderCommand& >(*data));
  }
}

void CWorldModelSceneNode::RenderDecalCustom(CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext,
                                             const NRenderDecal::CDecalForwardRenderCommand& command) const {
  const CTransform4f& xf = mRenderable.GetTransform();
  const CRenderWorldModel* model = mRenderable.GetRenderModel();
  context.TransformCache().BindModelToWorld(xf);
  rstl::optional_object< CScopedFrontFace > frontFace;
  if (command.mSetFrontFace) {
    frontFace.emplace(context, EFrontFace(CMath::IsTransformMirrored(xf)));
  }
  for (const ushort meshIndex : model->GetMeshes(0, kMG_All)) {
    if (!command.mBounds.DoBoundsOverlap(model->GetMeshBounds()[meshIndex].GetTransformedAABox(xf))) {
      continue;
    }
    const CRenderMesh& mesh = model->GetMeshes()[meshIndex];
    CMaterialExec::DrawIndexedMesh(context, model->GetVertexBuffer(mesh), model->GetIndexBuffer(mesh),
                                   *command.mMaterial, kPrim_Triangles, mesh.GetFirstIndex(), mesh.GetIndexCount(),
                                   renderContext.mTechnique);
  }
}

void CWorldModelSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                  CSceneRenderContext& renderContext,
                                                  const SSceneRenderSortEntry& entry) const {
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1, 0);
  mRenderable.RenderSortEntry(context, renderContext, drawContext, entry, mGroupId);
}

void CWorldModelSceneNode::RenderZPass(const CScene& scene, CGraphicsDeviceContext& context,
                                       const CSceneRenderContext& renderContext,
                                       const SSceneRenderSortEntry& entry) const {
  const CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                                renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1,
                                                0);
  mRenderable.RenderZPassEntry(context, drawContext, entry);
}

const CAABox& CWorldModelSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CWorldModelSceneNode::GetTransform() const { return mRenderable.GetTransform(); }

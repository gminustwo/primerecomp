#include "Kyoto/Graphics/CRenderSceneNode.hpp"

#include "Kyoto/Graphics/CRenderable.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"

CRenderSceneNode::CRenderSceneNode(TNodeId id, const CRenderSceneNodeCreateData&,
                                   const rstl::ncrc_ptr< CRenderSceneNodeData >& data)
: mData(data)
, mId(id)
, mListId(0xffff)
, mListIndex(0xffff)
, mGroupId(0)
, mActive(false)
, mPreRendered(false)
, x31_2_(false) {}

CRenderSceneNode::~CRenderSceneNode() {}

void CRenderSceneNode::PullTransferData(CScene& scene) {
  const CRenderSceneNodeData& data = *mData;
  if (mActive != data.mActive) {
    mActive = data.mActive;
    if (data.mActive) {
      scene.AddRenderNodeToList(*this, data.mListId);
      mPreRendered = false;
      x31_2_ = false;
      mListId = data.mListId;
    } else {
      scene.RemoveRenderNodeFromAllLists(*this);
      mListId = 0xffff;
    }
  } else if (mActive && mListId != data.mListId) {
    scene.AddRenderNodeToList(*this, data.mListId);
    mListId = data.mListId;
  }
  mGroupId = data.mGroupId;
}

void CRenderSceneNode::ProcessRenderQuery(const CSceneRenderQuery&, CSceneRenderQueryResult&) {}

void CRenderSceneNode::Simulate(CScene&, float) {}

void CRenderSceneNode::PreRenderForScene(CScene&) { mPreRendered = false; }

void CRenderSceneNode::PreRenderForContext(CScene&, CGraphicsDeviceContext&, CSceneRenderContext&) {}

void CRenderSceneNode::PreRenderForContextConcurrent(const CScene&, CGraphicsDeviceContext&,
                                                     const CSceneRenderContext&, CSceneRenderBins&) {}

void CRenderSceneNode::RenderUnsortedEntry(const CScene&, CGraphicsDeviceContext&, CSceneRenderContext&,
                                           const SSceneRenderSortEntry&) const {}

void CRenderSceneNode::RenderUnsortedEntryConcurrent(const CScene&, CGraphicsDeviceContext&,
                                                     const CSceneRenderContext&, const SSceneRenderSortEntry&) const {}

void CRenderSceneNode::RenderDepthSortedEntry(const CScene&, CGraphicsDeviceContext&, CSceneRenderContext&,
                                              const SSceneRenderSortEntry&) const {}

void CRenderSceneNode::RenderZPass(const CScene&, CGraphicsDeviceContext&, const CSceneRenderContext&,
                                   const SSceneRenderSortEntry&) const {}

void CRenderSceneNode::RenderUnsortedCustom(const CScene&, CGraphicsDeviceContext&, CSceneRenderContext&,
                                            const IRenderSceneNodeCustomData*) const {}

void CRenderSceneNode::RenderUnsortedCustomConcurrent(const CScene&, CGraphicsDeviceContext&,
                                                      const CSceneRenderContext&,
                                                      const IRenderSceneNodeCustomData*) const {}

void CRenderSceneNode::RenderDepthSortedCustom(const CScene&, CGraphicsDeviceContext&, CSceneRenderContext&,
                                               const IRenderSceneNodeCustomData*) const {}

void CRenderSceneNode::RenderPrioritySortedCustom(const CScene&, CGraphicsDeviceContext&, const CSceneRenderContext&,
                                                  const IRenderSceneNodeCustomData*) const {}

void CRenderSceneNode::PreRenderForContextCustom(CScene&, CGraphicsDeviceContext&, CSceneRenderContext&,
                                                 IRenderSceneNodeCustomData*, CSceneRenderBins&) {}

void CRenderSceneNode::PreRenderForContextCustomConcurrent(const CScene&, CGraphicsDeviceContext&,
                                                           const CSceneRenderContext&, IRenderSceneNodeCustomData*,
                                                           CSceneRenderBins&) {}

const CFrustumPlanes& CRenderSceneNode::GetFrustumForNode(const CSceneRenderQuery& query) const {
  return query.GetGroupFrustum(mGroupId);
}

bool CRenderSceneNode::CheckNodePassesQuery(const CSceneRenderQuery& query, const CAABox& bounds) const {
  return query.GetGroupFrustum(mGroupId).BoxInFrustumPlanes(bounds);
}

bool CRenderSceneNode::CheckNodePassesQuery(const CSceneRenderQuery& query, TDrawFlags flags,
                                            const CAABox& bounds) const {
  return query.DrawFilterCheck(flags) && query.GetGroupFrustum(mGroupId).BoxInFrustumPlanes(bounds);
}

bool CRenderSceneNode::CheckNodePassesQuery(const CSceneRenderQuery& query, const CRenderable& renderable) const {
  const TDrawFlags flags = renderable.GetDrawFlags();
  const CAABox bounds = renderable.GetBounds();
  return query.DrawFilterCheck(flags) && query.BoxCheck(bounds, mGroupId);
}

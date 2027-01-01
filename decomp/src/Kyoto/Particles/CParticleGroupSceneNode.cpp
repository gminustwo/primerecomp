#include "Kyoto/Particles/CParticleGroupSceneNode.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "rstl/auto_ptr.hpp"

CParticleGroupSceneNodeProxy* CParticleGroupSceneNodeProxy::Build(const CParticleGroupSceneNodeCreateData& data,
                                                                  const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                  bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CParticleGroupSceneNode, CParticleGroupSceneNodeCreateData,
                                                    CParticleGroupSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CParticleGroupSceneNodeData > shared =
      rstl::allocate_ncrc_ptr< CParticleGroupSceneNodeData >(
          rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(15) >());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(data, shared));
  return new CParticleGroupSceneNodeProxy(scene, builder, shared, active);
}

CParticleGroupSceneNodeProxy::~CParticleGroupSceneNodeProxy() { OnDelete(); }

CParticleGroupSceneNodeProxy::CParticleGroupSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                           const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                           const rstl::ncrc_ptr< CParticleGroupSceneNodeData >& data,
                                                           bool active)
: CRenderSceneNodeProxy(scene, builder, data, CTransform4f::skIdentity, active)
, mBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))
, mHasOwnNode(false) {}

void CParticleGroupSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    CParticleGroupSceneNodeData& data = static_cast< CParticleGroupSceneNodeData& >(*GetSharedData());
    data.mNodes.UpdateFrom(mNodes);
    data.mBounds = mBounds;
  }
}

CParticleGroupSceneNodeCreateData::CParticleGroupSceneNodeCreateData(
    const CRenderSceneNodeCreateData& data, const TLockedToken< IParticleDescription >& description)
: mBase(data), mDescription(description) {}

CParticleGroupSceneNodeData::CParticleGroupSceneNodeData()
: mBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f)) {}

CParticleGroupSceneNodeData::~CParticleGroupSceneNodeData() {}

CParticleGroupSceneNode::CParticleGroupSceneNode(TNodeId id, const CParticleGroupSceneNodeCreateData& createData,
                                                 const rstl::ncrc_ptr< CParticleGroupSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mDescription(*createData.mDescription)
, mGroupData(data)
, mGroupDrawFlags(data->mDrawFlags)
, mBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))
, mRevision(0)
, mDescriptionToken(createData.mDescription) {}

CParticleGroupSceneNode::~CParticleGroupSceneNode() {}

void CParticleGroupSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  const CParticleGroupSceneNodeData& data = *mGroupData;
  mBounds = data.mBounds;
  if (data.mNodes.GetRevision() == mRevision) {
    return;
  }
  mRevision = data.mNodes.GetRevision();
  mStateFlags = CParticleStaticRenderState::TFlags();
  const CSceneNodeHandleCollection::THandles& handles = data.mNodes.GetHandles();
  mNodes.reserve(handles.size());
  mNodes.clear();
  for (const rstl::rc_ptr< ISceneNodeHandle >& handle : handles) {
    if (handle.get() == nullptr) {
      continue;
    }
    if (const CRenderSceneNode* node = scene.GetRenderNodeByHandle(*handle)) {
      mNodes.push_back(node->GetId());
      mStateFlags = CParticleStaticRenderState::TFlags(
          mStateFlags.GetBits() | static_cast< const CParticleSceneNode* >(node)->GetStaticState().GetFlags().GetBits());
    }
  }
}

void CParticleGroupSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, mGroupDrawFlags, mBounds)) {
    result.Add(this);
  }
}

void CParticleGroupSceneNode::Simulate(CScene&, float) {}

static inline CParticleSceneNode* particle_node(const CScene& scene, CRenderSceneNode::TNodeId id) {
  return static_cast< CParticleSceneNode* >(const_cast< CRenderSceneNode* >(scene.GetRenderNodeById(id)));
}

void CParticleGroupSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  for (TNodeId id : mNodes) {
    if (CParticleSceneNode* node = particle_node(scene, id)) {
      node->PreRenderDataForScene(scene);
    }
  }
}

void CParticleGroupSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                            const CSceneRenderContext& renderContext,
                                                            CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mBounds);
  if (!x31_2_) {
    return;
  }
  if (!mPreRendered) {
    mPreRendered = true;
    for (TNodeId id : mNodes) {
      if (CParticleSceneNode* node = particle_node(scene, id)) {
        node->PreRenderDataForFirstVisible(scene);
      }
    }
  }
  bool sortsUnsorted = false; // some of what is usually drawn unsorted has to be sorted
  for (TNodeId id : mNodes) {
    if (CParticleSceneNode* node = particle_node(scene, id)) {
      node->PreRenderDataForContext(scene, context, renderContext, bins);
      sortsUnsorted |= node->GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Unsorted) &&
                       !node->GetFlags().Has(CParticleSceneNode::kF_Unsorted);
    }
  }
  if (mStateFlags.Has(CParticleStaticRenderState::kF_Unsorted)) {
    bins.Sort(kSRS_Unsorted).AddSortEntry(SSceneRenderSortEntry(this, GetBounds()));
    if (sortsUnsorted) {
      bins.Sort(kSRS_Sorted).AddSortEntry(SSceneRenderSortEntry(this, kSEF_Unsorted, 0.f, GetBounds()));
    }
  }
  if (mStateFlags.Has(CParticleStaticRenderState::kF_DepthSorted)) {
    CSceneRenderSort* sort = &bins.Sort(kSRS_Sorted);
    if (renderContext.mBins.GetFlags().Has(NSceneRenderContext::EFlag(5)) &&
        mStateFlags.Has(CParticleStaticRenderState::kF_Unknown18)) {
      sort = &bins.Sort(kSRS_DelayedSorted);
    }
    const NSceneRenderSort::ESortType type = NSceneRenderSort::ESortType(mDescription->GetWaterSortMode());
    const NSceneRenderSort::ESortType previous = sort->GetSortType();
    sort->SetSortType(type);
    const float bias = mDescription->GetSortBias();
    sort->AddSortEntry(SSceneRenderSortEntry(this, kSEF_DepthSorted, bias, GetBounds()));
    sort->SetSortType(previous);
  }
}

void CParticleGroupSceneNode::RenderUnsortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                  CSceneRenderContext& renderContext,
                                                  const SSceneRenderSortEntry&) const {
  for (TNodeId id : mNodes) {
    const CParticleSceneNode* node = particle_node(scene, id);
    if (node != nullptr && node->GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Unsorted) &&
        node->GetFlags().Has(CParticleSceneNode::kF_Unsorted)) {
      node->Render(NParticleSceneNode::kRP_Unsorted, context, renderContext, CParticleDrawParams());
    }
  }
}

void CParticleGroupSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                     CSceneRenderContext& renderContext,
                                                     const SSceneRenderSortEntry& entry) const {
  RenderDepthSortedEntryWithParams(scene, context, renderContext, CParticleDrawParams(), entry);
}

void CParticleGroupSceneNode::RenderDepthSortedEntryWithParams(const CScene& scene, CGraphicsDeviceContext& context,
                                                               CSceneRenderContext& renderContext,
                                                               const CParticleDrawParams& params,
                                                               const SSceneRenderSortEntry& entry) const {
  const bool unsorted = (entry.mData & kSEF_Unsorted) != 0;
  const bool sorted = (entry.mData & kSEF_DepthSorted) != 0;
  for (TNodeId id : mNodes) {
    const CParticleSceneNode* node = particle_node(scene, id);
    if (node == nullptr) {
      continue;
    }
    const CParticleStaticRenderState::TFlags flags = node->GetStaticState().GetFlags();
    if (sorted && flags.Has(CParticleStaticRenderState::kF_DepthSorted)) {
      node->Render(NParticleSceneNode::kRP_Sorted, context, renderContext, params);
    } else if (unsorted && flags.Has(CParticleStaticRenderState::kF_Unsorted) &&
               !node->GetFlags().Has(CParticleSceneNode::kF_Unsorted)) {
      node->Render(NParticleSceneNode::kRP_Unsorted, context, renderContext, params);
    }
  }
}

const CAABox& CParticleGroupSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CParticleGroupSceneNode::GetTransform() const { return CTransform4f::skIdentity; }

void CParticleGroupSceneNode::RenderUnsortedEntryWithParams(const CScene& scene, CGraphicsDeviceContext& context,
                                                            CSceneRenderContext& renderContext,
                                                            const CParticleDrawParams& params,
                                                            const SSceneRenderSortEntry&) const {
  for (TNodeId id : mNodes) {
    const CParticleSceneNode* node = particle_node(scene, id);
    if (node != nullptr && node->GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Unsorted) &&
        node->GetFlags().Has(CParticleSceneNode::kF_Unsorted)) {
      node->Render(NParticleSceneNode::kRP_Unsorted, context, renderContext, params);
    }
  }
}

#include "Kyoto/Graphics/CScene.hpp"

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CGradientAmbientContextSceneNode.hpp"
#include "Kyoto/Graphics/CModConManager.hpp"
#include "Kyoto/Graphics/CModelDataSourceManager.hpp"
#include "Kyoto/Graphics/CReflectionProbeManager.hpp"
#include "Kyoto/Graphics/CSceneDecalManager.hpp"
#include "Kyoto/Graphics/CSceneLightCache.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CSceneNodeTransitions.hpp"
#include "Kyoto/Graphics/CScenePreRenderForContextGraph.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderGraph.hpp"
#include "Kyoto/Graphics/CSceneRenderInstanced.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneTransferLock.hpp"
#include "Kyoto/Graphics/CSceneVertexBlendManager.hpp"
#include "Kyoto/Graphics/CShadowDecalManager.hpp"
#include "Kyoto/Graphics/CTerrainClutterManager.hpp"
#include "Kyoto/Graphics/ISceneGameData.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"
#include "Kyoto/Graphics/NModelDataSource.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CThreadLocalStorageValues.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_by_doubling.hpp"

#include <float.h>

extern const CGuid skUnknownMaterialId;

NScene::SPreRenderForContextCustom::SPreRenderForContextCustom(FPreRender preRender,
                                                               FPreRenderConcurrent preRenderConcurrent, void* user)
: mPreRender(preRender), mPreRenderConcurrent(preRenderConcurrent), mUser(user) {}

NScene::SRenderUnsortedCustom::SRenderUnsortedCustom(FRender render, FRenderConcurrent renderConcurrent, void* user)
: mRender(render), mRenderConcurrent(renderConcurrent), mUser(user) {}

// The names of the fields are guesses.
struct CScene::CSceneRenderGraphCollection {
  explicit CSceneRenderGraphCollection(const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts);

  rstl::ncrc_ptr< CGraphicsDeviceContextCache > mContexts;
  CScenePreRenderForContextGraph mPreRender;
  CSceneRenderUnsortedGraph mUnsorted;
  CSceneRenderZPassGraph mZPass;
};

CScene::CSceneRenderGraphCollection::CSceneRenderGraphCollection(
    const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts)
: mContexts(contexts), mPreRender(mContexts), mUnsorted(mContexts), mZPass(mContexts) {}

const CContextSceneNode::TNodeId NScene::kInvalidContextUniqueId(~0u);

// The simulation's clock starts over after this long, so that it stays exact.
static const CAnimTime skSimulationTimeLimit(15120.0f);

// Lights darker than this don't count.
static const float skMinLightIntensity = 1.0f / 256.0f;

CScene::CScene(const rstl::ncrc_ptr< CSceneTransferLock >& lock,
               const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts,
               ISceneGameData* (*gameDataBuilder)(CScene&))
: mTransferLock(lock)
, mLightCache(NEW CSceneLightCache())
, mAmbientList(ushort(-1))
, mStaticLightChanges(0)
, mStaticLightsChanged(true)
, mListsMayChange(true)
, mRenderInstancedManager(NEW CSceneRenderInstancedManager())
, mModelDataSourceManager(NModelDataSource::build_data_source_manager())
, mVertexBlendManager(rstl::make_ncrc_ptr< CSceneVertexBlendManager >())
, mDecalManager(NEW CSceneDecalManager())
, mDecalManager2(NEW CSceneDecalManager())
, mModConManager(NEW CModConManager())
, mReflectionProbeManager(NEW CReflectionProbeManager())
, mBakedLightingManager(NEW CBakedLightingManager())
, mShadowDecalManager(NEW NRenderDecal::CShadowDecalManager())
, mTerrainClutterManager(NEW NTerrainClutter::CTerrainClutterManager())
, mRenderGraphs(NEW CSceneRenderGraphCollection(contexts)) {
  if (gameDataBuilder != nullptr) {
    mGameData.reset(gameDataBuilder(*this));
  }
}

CScene::~CScene() {}

void CScene::AddSceneNode(CSceneNodeHandle& handle, const ISceneNodeBuilder& builder) {
  switch (builder.GetBuilderType()) {
  case ISceneNode::kT_Render:
    AddRenderNodeFromBuilder(handle, static_cast< const CRenderSceneNodeBuilder& >(builder));
    break;
  case ISceneNode::kT_Camera:
    AddCameraNodeFromBuilder(handle, static_cast< const CCameraSceneNodeBuilder& >(builder));
    break;
  case ISceneNode::kT_Light:
    AddLightNodeFromBuilder(handle, static_cast< const CLightSceneNodeBuilder& >(builder));
    break;
  case ISceneNode::kT_Context:
    AddContextNodeFromBuilder(handle, static_cast< const CContextSceneNodeBuilder& >(builder));
    break;
  default:
    break;
  }
}

// The first free place, or a new one.
template < typename TId, typename T, typename Alloc >
static inline TId find_free_id(rstl::vector< rstl::rc_ptr< T >, Alloc >& nodes, rstl::vector< ushort, Alloc >& versions,
                               int count) {
  for (int i = 0; i < count; ++i) {
    if (nodes[i].get() == nullptr) {
      return TId(i, versions[i] + 1);
    }
  }
  rstl::reserve_by_doubling(nodes, nodes.size() + 1, 1);
  rstl::reserve_by_doubling(versions, versions.size() + 1, 1);
  nodes.push_back(rstl::rc_ptr< T >());
  versions.push_back(0);
  return TId(nodes.size() - 1, 0);
}

void CScene::AddRenderNodeFromBuilder(CSceneNodeHandle& handle, const CRenderSceneNodeBuilder& builder) {
  const TRenderNodeId id = find_free_id< TRenderNodeId >(mRenderNodes, mRenderNodeVersions, mRenderNodes.size());
  const rstl::ncrc_ptr< CRenderSceneNode > node = builder.Build(*this, id);
  mRenderNodes[id.Value()] = node;
  mRenderNodeVersions[id.Value()] = id.Version();
  node->mListIndex = ushort(-1);
  handle.Assign(ISceneNode::kT_Render, id.Value());
}

void CScene::AddCameraNodeFromBuilder(CSceneNodeHandle& handle, const CCameraSceneNodeBuilder& builder) {
  const rstl::rc_ptr< CCameraSceneNode > node(builder.Build());
  for (int i = 0; i < mCameras.size(); ++i) {
    if (mCameras[i].get() == nullptr) {
      mCameras[i] = node;
      handle.Assign(ISceneNode::kT_Camera, i);
      return;
    }
  }
  rstl::reserve_by_doubling(mCameras, mCameras.size() + 1, 1);
  mCameras.push_back(node);
  handle.Assign(ISceneNode::kT_Camera, mCameras.size() - 1);
}

void CScene::AddLightNodeFromBuilder(CSceneNodeHandle& handle, const CLightSceneNodeBuilder& builder) {
  const TSmallNodeId id = find_free_id< TSmallNodeId >(mLights, mLightVersions, mLights.size());
  const rstl::rc_ptr< CLightSceneNode > node(builder.Build(id));
  mLights[id.Value()] = node;
  mLightVersions[id.Value()] = id.Version();
  node->mListIndex = ushort(-1);
  handle.Assign(ISceneNode::kT_Light, id.Value());
}

void CScene::AddContextNodeFromBuilder(CSceneNodeHandle& handle, const CContextSceneNodeBuilder& builder) {
  const TSmallNodeId id =
      find_free_id< TSmallNodeId >(mContextNodes, mContextNodeVersions, mContextNodeVersions.size());
  const rstl::ncrc_ptr< CContextSceneNode > node = builder.Build(*this, id);
  mContextNodes[id.Value()] = node;
  mContextNodeVersions[id.Value()] = id.Version();
  handle.Assign(ISceneNode::kT_Context, id.Value());
}

rstl::rc_ptr< CSceneNode > CScene::RemoveNode(CSceneNodeHandle& handle) {
  rstl::rc_ptr< CSceneNode > removed;
  if (!handle.IsValid()) {
    return removed;
  }
  switch (handle.GetType()) {
  case ISceneNode::kT_Render:
    removed = rstl::move(mRenderNodes[handle.GetIndex()]);
    if (CRenderSceneNode* node = static_cast< CRenderSceneNode* >(removed.get())) {
      node->RemovedFromScene(*this);
      RemoveRenderNodeFromAllLists(*node);
    }
    break;
  case ISceneNode::kT_Camera:
    removed = rstl::move(mCameras[handle.GetIndex()]);
    if (removed.get() != nullptr) {
      removed->RemovedFromScene(*this);
    }
    break;
  case ISceneNode::kT_Light:
    removed = rstl::move(mLights[handle.GetIndex()]);
    if (CLightSceneNode* node = static_cast< CLightSceneNode* >(removed.get())) {
      const bool isStatic = node->IsStatic();
      mLightCache->Clear(isStatic);
      if (isStatic) {
        MarkStaticLightChange();
      }
      node->RemovedFromScene(*this);
      RemoveLightNodeFromAllLists(*node);
    }
    break;
  case ISceneNode::kT_Context:
    removed = rstl::move(mContextNodes[handle.GetIndex()]);
    if (CContextSceneNode* node = static_cast< CContextSceneNode* >(removed.get())) {
      node->RemovedFromScene(*this);
      RemoveContextNodeFromAllLists(*node);
    }
    break;
  default:
    return removed;
  }
  handle.Clear();
  return removed;
}

void CScene::RemoveRenderNodeFromAllLists(CRenderSceneNode& node) {
  if (node.mListIndex != ushort(-1)) {
    mRenderLists.mLists[short(node.mListIndex)].mList->remove(node);
    node.mListIndex = ushort(-1);
  }
}

void CScene::MarkStaticLightChange() {
  ++mStaticLightChanges;
  mStaticLightsChanged = true;
}

void CScene::RemoveLightNodeFromAllLists(CLightSceneNode& node) {
  if (node.mListIndex != ushort(-1)) {
    mLightLists.mLists[short(node.mListIndex)].mList->remove(node);
    node.mListIndex = ushort(-1);
  }
}

void CScene::RemoveContextNodeFromAllLists(CContextSceneNode& node) {
  if (node.mListIndex != ushort(-1)) {
    mContextLists.mLists[short(node.mListIndex)].mList->remove(node);
    node.mListIndex = ushort(-1);
  }
}

void CScene::DeliverSceneNodeMsg(const ISceneNodeHandle& handle, const CSceneNodeMsg& msg) {
  if (CSceneNode* node = SceneNodeFromHandle(handle)) {
    node->HandleMsg(*this, msg);
  }
}

CSceneNode* CScene::SceneNodeFromHandle(const ISceneNodeHandle& handle) {
  const CSceneNodeHandle& own = static_cast< const CSceneNodeHandle& >(handle);
  if (!own.IsValid()) {
    return nullptr;
  }
  switch (own.GetType()) {
  case ISceneNode::kT_Render:
    return mRenderNodes[own.GetIndex()].get();
  case ISceneNode::kT_Camera:
    return mCameras[own.GetIndex()].get();
  case ISceneNode::kT_Light:
    return mLights[own.GetIndex()].get();
  case ISceneNode::kT_Context:
    return mContextNodes[own.GetIndex()].get();
  default:
    return nullptr;
  }
}

template < typename T, typename TId, typename Alloc >
static inline T* find_by_id(const rstl::vector< rstl::rc_ptr< T >, Alloc >& nodes, TId id) {
  if (uint(id.Value()) < uint(nodes.size())) {
    T* node = nodes[id.Value()].get();
    if (node != nullptr && node->GetId() == id) {
      return node;
    }
  }
  return nullptr;
}

template < typename T, typename Alloc >
static inline T* find_by_handle(const rstl::vector< rstl::rc_ptr< T >, Alloc >& nodes, const ISceneNodeHandle& handle,
                                ISceneNode::EType type) {
  const CSceneNodeHandle& own = static_cast< const CSceneNodeHandle& >(handle);
  return own.GetType() == type && own.GetIndex() < uint(nodes.size()) ? nodes[own.GetIndex()].get() : nullptr;
}

CRenderSceneNode* CScene::RenderNodeById(TRenderNodeId id) { return find_by_id(mRenderNodes, id); }

const CRenderSceneNode* CScene::GetRenderNodeById(TRenderNodeId id) const { return find_by_id(mRenderNodes, id); }

CRenderSceneNode* CScene::RenderNodeByHandle(const ISceneNodeHandle& handle) {
  return find_by_handle(mRenderNodes, handle, ISceneNode::kT_Render);
}

const CRenderSceneNode* CScene::GetRenderNodeByHandle(const ISceneNodeHandle& handle) const {
  return find_by_handle(mRenderNodes, handle, ISceneNode::kT_Render);
}

void CScene::AddRenderNodeToList(CRenderSceneNode& node, ushort list) {
  RemoveRenderNodeFromAllLists(node);
  if (!mListsMayChange) {
    node.mListIndex = ushort(-1);
    mWaitingRenderNodes.push_back(node);
    return;
  }
  SNodeList< ushort, CRenderSceneNode >& nodes = mRenderLists.FindOrCreateListForIdentifier(list);
  nodes.mList->push_back(node);
  node.mListIndex = ushort(&nodes - mRenderLists.mLists.data());
}

template < typename TId, typename T >
CScene::SNodeList< TId, T >& CScene::CNodeLists< TId, T >::FindOrCreateListForIdentifier(TId id) {
  if (SNodeList< TId, T >* list = Find(id)) {
    return *list;
  }
  TNodeList< T >* list = NEW TNodeList< T >();
  mLists.reserve(mLists.size() + 1);
  mLists.push_back(SNodeList< TId, T >(id, list));
  return mLists[mLists.size() - 1];
}

// Goes through all lists; the function may take the node out of its list.
template < typename TLists, typename F >
static inline void for_each_in_lists(TLists& lists, const F& function) {
  for (auto it = lists.begin(); it != lists.end(); ++it) {
    for (auto* node = it->mList->first(); node != nullptr;) {
      auto* next = it->mList->next(*node);
      function(*node);
      node = next;
    }
  }
}

void CScene::PullNodeTransferData(CSceneNodeTransitions& transitions) {
  CScopedSceneTransferLock lock(*mTransferLock, CScopedSceneTransferLock::kLT_Pull);
  typedef CSceneNodeTransitions::THandles THandles;

  mListsMayChange = false;
  for_each_in_lists(mRenderLists.mLists, [this](CRenderSceneNode& node) { node.PullTransferData(*this); });
  const THandles& renderHandles = transitions.GetActivationHandles();
  for (THandles::const_iterator it = renderHandles.begin(); it != renderHandles.end(); ++it) {
    if (CSceneNode* node = SceneNodeFromHandleByType(**it, ISceneNode::kT_Render)) {
      node->PullTransferData(*this);
    }
  }
  mListsMayChange = true;
  for (CRenderSceneNode* node = mWaitingRenderNodes.first(); node != nullptr;) {
    CRenderSceneNode* next = mWaitingRenderNodes.next(*node);
    mWaitingRenderNodes.remove(*node);
    AddRenderNodeToList(*node, node->mListId);
    node = next;
  }

  for (auto it = mCameras.begin(); it != mCameras.end(); ++it) {
    if (it->get() != nullptr) {
      (*it)->PullTransferData(*this);
    }
  }

  mListsMayChange = false;
  for_each_in_lists(mLightLists.mLists, [this](CLightSceneNode& node) { node.PullTransferData(*this); });
  const THandles& lightHandles = transitions.GetActivationHandles();
  for (THandles::const_iterator it = lightHandles.begin(); it != lightHandles.end(); ++it) {
    if (CSceneNode* node = SceneNodeFromHandleByType(**it, ISceneNode::kT_Light)) {
      static_cast< CLightSceneNode* >(node)->PullTransferData(*this);
    }
  }
  mListsMayChange = true;
  for (CLightSceneNode* node = mWaitingLights.first(); node != nullptr;) {
    CLightSceneNode* next = mWaitingLights.next(*node);
    mWaitingLights.remove(*node);
    AddLightNodeToList(*node, node->mListId);
    node = next;
  }

  mListsMayChange = false;
  for_each_in_lists(mContextLists.mLists, [this](CContextSceneNode& node) { node.PullTransferData(*this); });
  const THandles& contextHandles = transitions.GetActivationHandles();
  for (THandles::const_iterator it = contextHandles.begin(); it != contextHandles.end(); ++it) {
    if (CSceneNode* node = SceneNodeFromHandleByType(**it, ISceneNode::kT_Context)) {
      node->PullTransferData(*this);
    }
  }
  mListsMayChange = true;
  for (CContextSceneNode* node = mWaitingContextNodes.first(); node != nullptr;) {
    CContextSceneNode* next = mWaitingContextNodes.next(*node);
    mWaitingContextNodes.remove(*node);
    AddContextNodeToList(*node, node->mListId);
    node = next;
  }

  transitions.ClearActivationHandles();
}

CSceneNode* CScene::SceneNodeFromHandleByType(const ISceneNodeHandle& handle, ISceneNode::EType type) {
  const CSceneNodeHandle& own = static_cast< const CSceneNodeHandle& >(handle);
  return own.IsValid() && own.GetType() == type ? SceneNodeFromHandle(handle) : nullptr;
}

void CScene::AddLightNodeToList(CLightSceneNode& node, ushort list) {
  RemoveLightNodeFromAllLists(node);
  if (!mListsMayChange) {
    node.mListIndex = ushort(-1);
    mWaitingLights.push_back(node);
    return;
  }
  SNodeList< ushort, CLightSceneNode >& nodes = mLightLists.FindOrCreateListForIdentifier(list);
  nodes.mList->push_back(node);
  node.mListIndex = ushort(&nodes - mLightLists.mLists.data());
}

void CScene::AddContextNodeToList(CContextSceneNode& node, ushort list) {
  RemoveContextNodeFromAllLists(node);
  if (!mListsMayChange) {
    node.mListIndex = ushort(-1);
    mWaitingContextNodes.push_back(node);
    return;
  }
  SNodeList< ushort, CContextSceneNode >& nodes = mContextLists.FindOrCreateListForIdentifier(list);
  nodes.mList->push_back(node);
  node.mListIndex = ushort(&nodes - mContextLists.mLists.data());
}

void CScene::PostPullUpdate() {
  RebuildLightCache();
  RebuildCameraCache();
  for (auto it = mContextNodes.begin(); it != mContextNodes.end(); ++it) {
    if (it->get() != nullptr) {
      (*it)->PostPullTransferData(*this);
    }
  }
  for (auto it = mRenderLists.mLists.begin(); it != mRenderLists.mLists.end(); ++it) {
    for (CRenderSceneNode* node = it->mList->first(); node != nullptr; node = it->mList->next(*node)) {
      node->PreRenderForScene(*this);
    }
  }
}

void CScene::RebuildLightCache() {
  const bool all = mStaticLightsChanged;
  mLightCache->Clear(all);
  if (SNodeList< ushort, CContextSceneNode >* list = mContextLists.Find(mAmbientList)) {
    if (CContextSceneNode* node = list->mList->first()) {
      mLightCache->AmbientSource().SetGradientAmbient(
          static_cast< CGradientAmbientContextSceneNode* >(node)->GetGradient());
    }
  }
  if (all) {
    for (auto it = mLightLists.mLists.begin(); it != mLightLists.mLists.end(); ++it) {
      for (CLightSceneNode* node = it->mList->first(); node != nullptr; node = it->mList->next(*node)) {
        const rstl::rc_ptr< CLightSceneNode >& light = mLights[node->GetId().Value()];
        if (!(light->GetLight().GetIntensity().mValue < skMinLightIntensity)) {
          mLightCache->Add(light);
        }
      }
    }
  } else {
    for (auto it = mLightLists.mLists.begin(); it != mLightLists.mLists.end(); ++it) {
      for (CLightSceneNode* node = it->mList->first(); node != nullptr; node = it->mList->next(*node)) {
        const rstl::rc_ptr< CLightSceneNode >& light = mLights[node->GetId().Value()];
        if (!light->IsStatic() && !(light->GetLight().GetIntensity().mValue < skMinLightIntensity)) {
          mLightCache->Add(light);
        }
      }
    }
  }
  mLightCache->Finalize(all);
  mStaticLightsChanged = false;
}

void CScene::RebuildCameraCache() {
  mDrawCamera.reset();
  mCullCamera.reset();
  for (auto it = mCameras.begin(); it != mCameras.end(); ++it) {
    const rstl::rc_ptr< CCameraSceneNode >& camera = *it;
    if (camera.get() == nullptr || !camera->IsActive()) {
      continue;
    }
    if (mDrawCamera.get() == nullptr && camera->GetFlags().Has(CCameraSceneNodeData::kF_Draw)) {
      mDrawCamera = camera;
    }
    if (mCullCamera.get() == nullptr && camera->GetFlags().Has(CCameraSceneNodeData::kF_Cull)) {
      mCullCamera = camera;
    }
  }
}

void CScene::SimulateScene(float dt) {
  mSimulationTime += CAnimTime(dt);
  while (mSimulationTime >= skSimulationTimeLimit) {
    mSimulationTime -= skSimulationTimeLimit;
  }
  mModelDataSourceManager->Simulate(dt);
  for (auto it = mContextNodes.begin(); it != mContextNodes.end(); ++it) {
    if (it->get() != nullptr) {
      (*it)->Simulate(*this, dt);
    }
  }
  for (auto it = mLightLists.mLists.begin(); it != mLightLists.mLists.end(); ++it) {
    for (CLightSceneNode* node = it->mList->first(); node != nullptr; node = it->mList->next(*node)) {
      node->Simulate(*this, dt);
    }
  }
  for (auto it = mRenderLists.mLists.begin(); it != mRenderLists.mLists.end(); ++it) {
    for (CRenderSceneNode* node = it->mList->first(); node != nullptr; node = it->mList->next(*node)) {
      node->Simulate(*this, dt);
    }
  }
}

bool CScene::RenderListHasEntries(ushort list) const {
  const SNodeList< ushort, CRenderSceneNode >* nodes = mRenderLists.Find(list);
  return nodes != nullptr && !nodes->mList->empty();
}

template < typename T, typename TList >
static inline T* first_active(const TList* list) {
  if (list != nullptr) {
    for (T* node = list->mList->first(); node != nullptr; node = list->mList->next(*node)) {
      if (node->IsActive()) {
        return node;
      }
    }
  }
  return nullptr;
}

CRenderSceneNode* CScene::FirstActiveRenderNodeByListId(ushort list) {
  return first_active< CRenderSceneNode >(mRenderLists.Find(list));
}

const CRenderSceneNode* CScene::GetFirstActiveRenderNodeByListId(ushort list) const {
  return first_active< CRenderSceneNode >(mRenderLists.Find(list));
}

void CScene::ProcessQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  ProcessRenderQueryFromList(0, query, result);
}

void CScene::ProcessRenderQueryFromList(ushort list, const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (SNodeList< ushort, CRenderSceneNode >* nodes = mRenderLists.Find(list)) {
    result.ReserveBack(nodes->mList->size());
    for (CRenderSceneNode* node = nodes->mList->first(); node != nullptr; node = nodes->mList->next(*node)) {
      node->ProcessRenderQuery(query, result);
    }
  }
}

void CScene::ProcessQueryFromHandles(const rstl::vector< rstl::rc_ptr< ISceneNodeHandle >, TAllocator >& handles,
                                     CSceneRenderQueryResult& result) {
  for (auto it = handles.begin(); it != handles.end(); ++it) {
    CRenderSceneNode* node = RenderNodeByHandle(**it);
    if (node != nullptr && node->IsActive()) {
      result.Add(node);
    }
  }
}

void CScene::PreRenderForContext(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                 NScene::SPreRenderForContextCustom* custom) {
  PreRenderForContext(0, context, renderContext, custom);
}

void CScene::PreRenderForContext(ushort list, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                 NScene::SPreRenderForContextCustom* custom) {
  if (SNodeList< ushort, CRenderSceneNode >* nodes = mRenderLists.Find(list)) {
    mRenderGraphs->mPreRender.PreRender(*this, context, renderContext, *nodes->mList, custom, renderContext.mCamera);
  }
  FinishPreRenderForContext(context, renderContext);
}

void CScene::FinishPreRenderForContext(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext) {
  mBakedLightingManager->EvaluateProbesStorageBuffer(context, renderContext.mBins);
  mBakedLightingManager->UpdateLightModulationColor();
  renderContext.FinalizeInstancedBin(*this, context);
}

void CScene::PreRenderForContext(const CSceneRenderQueryResult& nodes, CGraphicsDeviceContext& context,
                                 CSceneRenderContext& renderContext) {
  for (auto it = nodes.GetNodes().begin(); it != nodes.GetNodes().end(); ++it) {
    CRenderSceneNode* node = *it;
    node->PreRenderForContextConcurrent(*this, context, renderContext, renderContext.mBins);
    node->PreRenderForContext(*this, context, renderContext);
  }
  mRenderGraphs->mPreRender.PreRenderJustModCon(*this, context, renderContext);
  FinishPreRenderForContext(context, renderContext);
}

void CScene::RenderAll(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                       EMaterialTechnique technique) const {
  RenderUnsorted(context, renderContext, technique, nullptr);
  renderContext.mBins.Sort(kSRS_Sorted).SortFarToNear();
  RenderSorted(context, renderContext, technique);
}

void CScene::RenderUnsorted(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                            EMaterialTechnique technique, NScene::SRenderUnsortedCustom* custom) const {
  mRenderGraphs->mUnsorted.Render(
      CSceneRenderGraphData(this, &context, &renderContext, kMP_Unsorted, technique, custom));
}

static inline void render_entries(const CScene& scene, CGraphicsDeviceContext& context,
                                  CSceneRenderContext& renderContext, const CSceneRenderSort::TEntries& entries) {
  for (auto it = entries.begin(); it != entries.end(); ++it) {
    it->mNode->RenderDepthSortedEntry(scene, context, renderContext, *it);
  }
}

void CScene::RenderSorted(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                          EMaterialTechnique technique) const {
  NSceneRenderGraphs::SContext pass(*this, renderContext, technique, kMP_Sorted);
  render_entries(*this, context, renderContext, renderContext.mBins.GetSort(kSRS_Sorted).GetEntries());
}

void CScene::RenderZPass(CGraphicsDeviceContext& context, ushort, CSceneRenderContext& renderContext) const {
  mRenderGraphs->mZPass.Render(
      CSceneRenderGraphData(this, &context, &renderContext, kMP_ZPass, kMT_DepthOnly, nullptr));
}

void CScene::RenderSortedWithCustom(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                    EMaterialTechnique technique, rstl::memory_array< const float > distances,
                                    rstl::memory_array< const NSceneRenderSort::ESortType > types,
                                    rstl::memory_array< const ushort > counts, uint total,
                                    void (*render)(void* user, uint first, uint count), void* user) const {
  NSceneRenderGraphs::SContext pass(*this, renderContext, technique, kMP_Sorted);
  const CMaterialInstanceData_Query query(skUnknownMaterialId, TMaterialFlags(1));
  rstl::optional_object< NRenderUtil::CScopedContextOverride > override;
  if (technique == kMT_ForwardRender) {
    override.emplace(renderContext, &query, NRenderUtil::CScopedContextOverride::kOM_Before);
  }

  const CSceneRenderSort& sort = renderContext.mBins.GetSort(kSRS_Sorted);
  const SSceneRenderSortEntry* const entries = sort.GetEntries().data();
  const uint count = sort.GetEntries().size();
  const bool hasPlane = sort.IsSortPlaneValid();
  const bool above = sort.IsCameraAbovePlane();
  const NSceneRenderSort::ESortType nearType =
      above ? NSceneRenderSort::kST_AbovePlane : NSceneRenderSort::kST_BelowPlane;
  const NSceneRenderSort::ESortType farType =
      above ? NSceneRenderSort::kST_BelowPlane : NSceneRenderSort::kST_AbovePlane;

  uint entry = 0;
  uint first = 0;
  for (uint i = 0; entry < count && i < distances.size();) {
    const SSceneRenderSortEntry& next = entries[entry];
    bool isEntryFirst;
    if (hasPlane) {
      NSceneRenderSort::ESortType type = distances[i] != FLT_MAX ? nearType : farType;
      if (types[i] != NSceneRenderSort::kST_Unsorted) {
        type = types[i];
      }
      isEntryFirst = next.mType == type ? distances[i] < next.mDistance : (next.mType < type) == above;
    } else {
      isEntryFirst = distances[i] < next.mDistance;
    }
    if (isEntryFirst) {
      next.mNode->RenderDepthSortedEntry(*this, context, renderContext, next);
      ++entry;
    } else {
      if (counts[i] != 0) {
        render(user, first, counts[i]);
        first += counts[i];
      }
      ++i;
    }
  }
  for (; entry < count; ++entry) {
    entries[entry].mNode->RenderDepthSortedEntry(*this, context, renderContext, entries[entry]);
  }
  if (first < total) {
    render(user, first, total - first);
  }
}

void CScene::RenderDelayedSorted(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                 EMaterialTechnique technique) const {
  CSceneRenderContext::CScopedMaterialPass pass(renderContext, technique, kMP_DelayedSorted);
  const CMaterialInstanceData_Query query(skUnknownMaterialId, TMaterialFlags(1));
  rstl::optional_object< NRenderUtil::CScopedContextOverride > override;
  if (technique == kMT_ForwardRender) {
    override.emplace(renderContext, &query, NRenderUtil::CScopedContextOverride::kOM_Before);
  }
  render_entries(*this, context, renderContext, renderContext.mBins.GetSort(kSRS_DelayedSorted).GetEntries());
}

void CScene::RenderDepthFxSorted(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                 EMaterialTechnique technique) const {
  CSceneRenderContext::CScopedMaterialPass pass(renderContext, technique, kMP_DepthFxSorted);
  render_entries(*this, context, renderContext, renderContext.mBins.GetSort(kSRS_DepthFxSorted).GetEntries());
}

CCameraSceneNode* CScene::DrawCamera() { return mDrawCamera.get(); }

const CCameraSceneNode* CScene::GetDrawCamera() const { return mDrawCamera.get(); }

CCameraSceneNode* CScene::CullCamera() { return mCullCamera.get(); }

const CCameraSceneNode* CScene::GetCullCamera() const { return mCullCamera.get(); }

CLightSceneNode* CScene::LightNodeById(TSmallNodeId id) { return find_by_id(mLights, id); }

const CLightSceneNode* CScene::GetLightNodeById(TSmallNodeId id) const { return find_by_id(mLights, id); }

CLightSceneNode* CScene::LightNodeByHandle(const ISceneNodeHandle& handle) {
  return find_by_handle(mLights, handle, ISceneNode::kT_Light);
}

const CLightSceneNode* CScene::GetLightNodeByHandle(const ISceneNodeHandle& handle) const {
  return find_by_handle(mLights, handle, ISceneNode::kT_Light);
}

CSceneLightCache& CScene::LightCache() { return *mLightCache; }

const CSceneLightCache& CScene::GetLightCache() const { return *mLightCache; }

const CColor4f& CScene::GetAmbientLight() const { return mLightCache->GetLightingSet().GetAmbient().mColor; }

CColor4f CScene::GetBakedAmbientLight() const { return mLightCache->GetLightingSet().GetAmbientBaked(); }

void CScene::SetFullBright(bool on) { mLightCache->SetFullBright(on); }

void CScene::SetPureBlack(bool on) { mLightCache->SetPureBlack(on); }

void CScene::EnableBakedLighting(bool on) { mLightCache->SetBakedLighting(on); }

float CScene::GetModularSimulationTime() const { return mSimulationTime.GetSeconds(); }

float CScene::ComputeModularSimulationTimeFromRawTime(float time) {
  CAnimTime result(time);
  while (result.IsNegative()) {
    result += skSimulationTimeLimit;
  }
  while (result >= skSimulationTimeLimit) {
    result -= skSimulationTimeLimit;
  }
  return result.GetSeconds();
}

ISceneGameData* CScene::SceneGameDataInterfacePtr() { return mGameData.get(); }

const ISceneGameData* CScene::GetSceneGameDataInterfacePtr() const { return mGameData.get(); }

CContextSceneNode* CScene::ContextNodeByNodeId(TSmallNodeId id) { return find_by_id(mContextNodes, id); }

const CContextSceneNode* CScene::GetContextNodeByNodeId(TSmallNodeId id) { return find_by_id(mContextNodes, id); }

CContextSceneNode* CScene::ContextNodeByHandle(const ISceneNodeHandle& handle) {
  return find_by_handle(mContextNodes, handle, ISceneNode::kT_Context);
}

const CContextSceneNode* CScene::GetContextNodeByHandle(const ISceneNodeHandle& handle) const {
  return find_by_handle(mContextNodes, handle, ISceneNode::kT_Context);
}

CContextSceneNode* CScene::FirstActiveContextNodeByListId(ushort list) {
  return first_active< CContextSceneNode >(mContextLists.Find(list));
}

const CContextSceneNode* CScene::GetFirstActiveContextNodeByListId(ushort list) const {
  return first_active< CContextSceneNode >(mContextLists.Find(list));
}

NJobSystem::CJobManager& CScene::JobManager() const { return NJobSystem::default_priority_manager(); }

void CScene::AddSceneJob(NJobSystem::CJob& job) const { NJobSystem::default_priority_manager().Enqueue(job); }

// What the waiting thread helps with; which jobs those are isn't known.
static const uchar kWaitingJobClasses = 1 << 0 | 1 << 3;

void CScene::AddSceneJobAndWait(NJobSystem::CJob& job) const {
  AddSceneJob(job);
  NJobSystem::default_priority_manager().ProcessUntilJobComplete(job, NJobSystem::TJobClasses(kWaitingJobClasses));
}

void CScene::AddSceneJobAndWait_SingleThreaded(NJobSystem::CJob& job) const {
  if (NJobSystem::CJobManager* manager = CThreadLocalStorageValues::RendererValues()->LocalJobManager()) {
    manager->Enqueue(job);
    manager->ProcessUntilJobComplete(job, NJobSystem::TJobClasses(kWaitingJobClasses));
  }
}

rstl::rc_ptr< CMaterialInstanceData > CScene::GetVertexPaintMaterial() const {
  return mVertexBlendManager->BuildVertexBlendMaterial();
}

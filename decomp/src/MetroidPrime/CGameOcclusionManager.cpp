#include "MetroidPrime/CGameOcclusionManager.hpp"

#include "Kyoto/Graphics/COcclusionContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "rstl/algorithm.hpp"

using namespace NOcclusion;

CGameOcclusionManager::CGameOcclusionManager(CStateManager& mgr)
: mDataManagers(int(kSQU_Count))
, mPortalQueryType(kPQT_Objects)
, mPortalResult(kQR_NotDone)
, mQueryValid(false)
, mGameQueries(false)
, mSceneDataValid(false)
, mEnabled(true) {}

CGameOcclusionManager::~CGameOcclusionManager() {}

bool CGameOcclusionManager::IsSceneDataValid(ESceneQueryUsage usage) const {
  const rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[ulong(long(usage))];
  return mSceneDataValid && manager.get() != nullptr && manager->IsBuilderValid();
}

bool CGameOcclusionManager::IsNodeValid() const { return mNode.get() != nullptr; }

bool CGameOcclusionManager::ResultsValid(const CStateManager& mgr, uint id) const {
  return mEnabled && is_valid(id) && mResults.get() != nullptr && mResults->IsValid();
}

const COcclusionData& CGameOcclusionManager::GetOcclusionData() const {
  return mResource.valid() ? (*mResource)->GetOcclusionData() : COcclusionData::InvalidData();
}

void CGameOcclusionManager::AddOcclusionAreaWithResource(const CStateManager& mgr, const TAreaId& area,
                                                         const CObjectId& asset, const CObjectId& data,
                                                         const CToken& token) {
  mResource.clear();
}

bool CGameOcclusionManager::InitOcclusionSceneData(const COcclusionData& data, uchar area, const CObjectId& id) {
  if (!IsNodeValid() || !area_valid(area)) {
    return false;
  }
  bool any = false;
  for (int i = 0; i < kSQU_Count; ++i) {
    const ESceneQueryUsage usage = ESceneQueryUsage(i);
    rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[ulong(long(i))];
    const bool valid = data.IsValid(usage);
    if (valid != (manager.get() != nullptr)) {
      manager = valid ? rstl::make_ncrc_ptr< CQueryDataManager >() : rstl::ncrc_ptr< CQueryDataManager >();
    }
    if (manager.get() != nullptr) {
      manager->NewResource(usage, area, id, data);
      any = true;
    }
  }
  if (IsSceneDataValid(kSQU_Game)) {
    mGameQueries = true;
    mGameResults = rstl::make_ncrc_ptr< CQueryResults >();
  } else {
    mGameQueries = false;
  }
  return any;
}

void CGameOcclusionManager::AddOcclusionArea(const TAreaId& area, const CObjectId& asset) {
  const COcclusionData& data = GetOcclusionData();
  if (!mSceneDataValid) {
    return;
  }
  const uchar id = data.GetOcclusionAreaId(asset);
  if (!area_valid(id)) {
    return;
  }
  mAreas.push_back(TArea(area, id));
  for (ulong i = 0; i < kSQU_Count; ++i) {
    rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[i];
    if (manager.get() != nullptr) {
      manager->AppendArea(id, data);
    }
  }
}

void CGameOcclusionManager::RemoveOcclusionArea(const TAreaId& area) {
  if (!mSceneDataValid) {
    return;
  }
  const rstl::vector< TArea >::iterator it =
      rstl::remove_if(mAreas.begin(), mAreas.end(), [&area](const TArea& other) { return other.first == area; });
  if (it == mAreas.end()) {
    return;
  }
  mAreas.erase(it, mAreas.end());
  COcclusionNodeDataCollection& nodeData = mNode->OcclusionNodeData();
  bool empty = false;
  for (ulong i = 0; i < kSQU_Count; ++i) {
    rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[i];
    if (manager.get() != nullptr) {
      empty |= manager->RemoveArea(it->second, GetOcclusionData(), nodeData);
    }
  }
  if (empty) {
    ClearOcclusionSceneData(nodeData);
  }
}

void CGameOcclusionManager::ClearOcclusionSceneData(COcclusionNodeDataCollection& nodeData) {
  mQueryValid = false;
  mGameQueries = false;
  mSceneDataValid = false;
  nodeData.SetQueryData(rstl::rc_ptr< COcclusionQueryData >());
  nodeData.SetMetaData(rstl::rc_ptr< CMetaData >());
  nodeData.SetGateData(rstl::rc_ptr< CCachedGateData >());
  mResource = rstl::optional_object< TLockedToken< COcclusionResourceData > >();
  mAreas.clear();
  for (ulong i = 0; i < kSQU_Count; ++i) {
    rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[i];
    manager = rstl::ncrc_ptr< CQueryDataManager >();
  }
}

void CGameOcclusionManager::QueryGameVisibility(CStateManager& mgr) {
  mPortalResult = kQR_NotDone;
  if (!CanPerformPortalQuery()) {
    return;
  }
  const CDisplayManager& displayManager = *mgr.DisplayManager();
  const CTransform4f& xf = displayManager.GetCurrentCameraTransform(mgr);
  const SProjectionState& projection = displayManager.GetProjectionState();
  mPortalResult = mQuery.PerformPortalQuery(xf, projection, mVisibleObjects, 32.0f, mPortalQueryType);
  mGameResults->RecordResults(mVisibleObjects, mPortalResult == kQR_Yes);
  mVisibleObjects.clear();
}

bool CGameOcclusionManager::CanPerformPortalQuery() const {
  return CanPerformQueries() && mGameQueries && mPortalQueryType != kPQT_None;
}

void CGameOcclusionManager::UpdateGameQueryData() {
  if (!mSceneDataValid) {
    return;
  }
  const COcclusionData& data = GetOcclusionData();
  rstl::reserved_vector< TQueryDataMask, kSQU_Count > updates(static_cast< int >(kSQU_Count));
  COcclusionNodeDataCollection& nodeData = mNode->OcclusionNodeData();
  for (int i = 0; i < kSQU_Count; ++i) {
    if (IsSceneDataValid(ESceneQueryUsage(i))) {
      updates[ulong(long(i))] = mDataManagers[ulong(long(i))]->Update(data, nodeData);
    }
  }
  const ESceneQueryUsage usage = mGameQueries ? kSQU_Game : kSQU_Scene;
  const TQueryDataMask& update = updates[ulong(long(usage))];
  const rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[ulong(long(usage))];
  if (update.GetBits() != 0 && manager.get() != nullptr) {
    if (update.Has(kQD_QueryData)) {
      mQuery.UpdateQueryData(manager->GetQueryData());
    }
    if (update.Has(kQD_GateData)) {
      mQuery.UpdateGateData(manager->GetGateData());
    }
    if (mGameQueries && update.Has(kQD_MetaData)) {
      const rstl::rc_ptr< CMetaData > meta = manager->GetMetaData();
      mResults = rstl::ncrc_ptr< CQueryResults >();
      if (meta.get() != nullptr) {
        mGameResults->Initialize(meta, 0);
      }
    }
  }
  if (!mQuery.IsValid()) {
    return;
  }
  mQueryValid = true;
  ESceneQueryUsage flow = kSQU_Scene;
  if (usage == kSQU_Scene) {
    mResults = nodeData.GetQueryResults();
  } else {
    mResults = mGameQueries ? mGameResults : rstl::ncrc_ptr< CQueryResults >();
    if (mPortalQueryType == kPQT_ObjectsAndBuffer && CanPerformPortalQuery()) {
      const COcclusionBuffer& buffer = mQuery.GetOcclusionBuffer();
      nodeData.OcclusionBuffer() = buffer;
      flow = kSQU_Game;
    }
  }
  nodeData.SetQueryDataFlow(flow);
}

bool CGameOcclusionManager::HasValidOcclusionBuffer() const {
  if (mEnabled && mGameQueries && mPortalResult == kQR_Yes) {
    return mQuery.GetOcclusionBuffer().IsValid();
  }
  return IsNodeValid() && mNode->GetOcclusionBuffer().IsValid();
}

const COcclusionBuffer& CGameOcclusionManager::GetOcclusionBuffer() const {
  return mGameQueries ? mQuery.GetOcclusionBuffer() : mNode->GetOcclusionBuffer();
}

uint CGameOcclusionManager::GetOcclusionId(const CGameObjectComponent& component, const TAreaId& area,
                                           ENodeType type) const {
  const COcclusionData& data = GetOcclusionData();
  if (!mSceneDataValid) {
    return uint(-1);
  }
  const CGuid guid = component.GetInstanceData().mEditorId;
  // Mostly the room that came last. There has to be one.
  const uchar* id = nullptr;
  const TArea& last = mAreas[ulong(long(mAreas.size()) - 1)];
  if (last.first == area) {
    id = &last.second;
  } else {
    for (rstl::vector< TArea >::const_iterator it = mAreas.begin(); it != mAreas.end(); ++it) {
      if (it->first == area) {
        id = &it->second;
        break;
      }
    }
  }
  return id != nullptr ? data.GetOcclusionId(*id, guid, type) : uint(-1);
}

void CGameOcclusionManager::PostAreaLoadUpdate(const TAreaId& area) {
  if (!mSceneDataValid) {
    return;
  }
  uchar id = 0xff;
  const TArea& last = mAreas[ulong(long(mAreas.size()) - 1)];
  if (last.first == area) {
    id = last.second;
  }
  if (!area_valid(id)) {
    for (rstl::vector< TArea >::const_iterator it = mAreas.begin(); it != mAreas.end(); ++it) {
      if (it->first == area) {
        id = it->second;
        break;
      }
    }
  }
  if (!area_valid(id)) {
    return;
  }
  for (ulong i = 0; i < kSQU_Count; ++i) {
    rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[i];
    if (manager.get() != nullptr) {
      manager->PostLoadAreaUpdate(id);
    }
  }
}

void CGameOcclusionManager::RegisterOcclusionGate(uint id, bool open) {
  if (!mSceneDataValid) {
    return;
  }
  for (ulong i = 0; i < kSQU_Count; ++i) {
    rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[i];
    if (manager.get() != nullptr) {
      manager->RegisterGate(id, open);
    }
  }
}

void CGameOcclusionManager::UpdateGateState(uint id, bool open) {
  if (!mSceneDataValid) {
    return;
  }
  for (ulong i = 0; i < kSQU_Count; ++i) {
    rstl::ncrc_ptr< CQueryDataManager >& manager = mDataManagers[i];
    if (manager.get() != nullptr) {
      manager->UpdateGateState(id, open);
    }
  }
}

bool CGameOcclusionManager::CanPerformQueries() const { return mEnabled && mQueryValid; }

EQueryResult CGameOcclusionManager::PerformLineSegmentsQuery(const rstl::vector< CVector3f >& points,
                                                             ESegmentTest test) {
  return CanPerformQueries() ? mQuery.PerformLineSegmentsQuery(points, test) : kQR_NotDone;
}

EQueryResult CGameOcclusionManager::PerformShortestPathQuery(const CVector3f& from, const CVector3f& to, float radius,
                                                             float& length) {
  return CanPerformQueries() ? mQuery.PerformShortestPathQuery(from, to, radius, length) : kQR_NotDone;
}

EQueryResult CGameOcclusionManager::PerformShortestPathQuery(const CVector3f& from, const CVector3f& to, float radius,
                                                             SPathQueryResult& result) {
  return CanPerformQueries() ? mQuery.PerformShortestPathQuery(from, to, radius, result) : kQR_NotDone;
}

bool CGameOcclusionManager::IsVisible(const CAABox& box) const {
  return HasValidOcclusionBuffer() ? GetOcclusionBuffer().IsVisible(box) : true;
}

bool CGameOcclusionManager::IsVisible(const CStateManager& mgr, const CAABox& box) const {
  const CFrustumPlanes* frustum = mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr);
  return HasValidOcclusionBuffer() ? GetOcclusionBuffer().IsVisible(box) : frustum->BoxInFrustumPlanes(box);
}

bool CGameOcclusionManager::IsFullyVisible(const CStateManager& mgr, const CAABox& box) const {
  const CFrustumPlanes* frustum = mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr);
  return HasValidOcclusionBuffer() ? GetOcclusionBuffer().IsVisible(box)
                                   : frustum->BoxFrustumPlanesCheck(box) == CFrustumPlanes::kBC_Inside;
}

CGameOcclusionManager::EVisibleState CGameOcclusionManager::GetVisibleState(const CStateManager& mgr,
                                                                            const CAABox& box) const {
  const CFrustumPlanes* frustum = mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr);
  if (HasValidOcclusionBuffer()) {
    const COcclusionBuffer& buffer = GetOcclusionBuffer();
    if (buffer.IsValid()) {
      return buffer.IsVisible(box) ? kVS_Visible : kVS_Hidden;
    }
  }
  return frustum->BoxInFrustumPlanes(box) ? kVS_InFrustum : kVS_Outside;
}

CGameOcclusionManager::EVisibleState CGameOcclusionManager::GetVisibleState(const CStateManager& mgr,
                                                                            const CAABox& box, uint id) const {
  if (ResultsValid(mgr, id)) {
    return mResults->IsVisible(id) ? kVS_Visible : kVS_Outside;
  }
  return GetVisibleState(mgr, box);
}

bool CGameOcclusionManager::GetNearVisibleMask(uint id, TPrevisBoundsMask& mask) const {
  if (!mEnabled) {
    return false;
  }
  for (uint i = 0; i < kPB_Count; ++i) {
    mask.Set(EPrevisBounds(i), mResults->IsVisible(id + i));
  }
  return true;
}

void CGameOcclusionManager::AddOcclusionArea(const CStateManager& mgr, const TAreaId& area, const CObjectId& asset,
                                             const CObjectId& data, const rstl::optional_object< CToken >& token) {
  if (data != gkInvalidAssetId && token.valid()) {
    AddOcclusionAreaWithResource(mgr, area, asset, data, *token);
  } else if (mSceneDataValid) {
    AddOcclusionArea(area, asset);
  }
}

#include "MetroidPrime/CGameAreaManager.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CRoomControllerGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserved_vector.hpp"
#include "Reprimed.hpp"

// Passes on what the path finding manager reports.
class CPathFindAreaUnloadedCallback : public IPathFindAreaUnloadedCallback {
public:
  typedef TSignalR< void, CStateManager&, const CPFArea& > TSignal;

  inline CPathFindAreaUnloadedCallback(CStateManager& mgr, const TSignal& signal) : mMgr(mgr), mSignal(signal) {}
  void Emit(const CPFArea& area) const override { mSignal.Send(mMgr, area); }

private:
  CStateManager& mMgr;
  const TSignal& mSignal;
};

const int CGameAreaManager::skMaxConcurrentLoads = 50;

CGameAreaManager::CGameAreaManager() : mRandom(0), mLastAreaLoadedFrame(0) {
  __builtin_memset(mVersions, 0, sizeof(mVersions) + sizeof(mNextFree) + sizeof(mFirstFree));
  mLastFree = skMaxAreas - 1;
  for (int i = 0; i < mLastFree; ++i) {
    mNextFree[i] = ushort(i + 1);
  }
  mNextFree[mLastFree] = skMaxAreas;
}

CGameAreaManager::~CGameAreaManager() {}

static inline const rstl::ncrc_ptr< CGameArea >* FindArea(const CGameAreaManager::TAreas& areas, TAreaId id) {
  for (CGameAreaManager::TAreas::iterator it = areas.begin(); it != areas.end(); ++it) {
    if ((*it)->GetId() == id) {
      return &*it;
    }
  }
  return nullptr;
}

static inline const rstl::ncrc_ptr< CGameArea >* FindArea(const CGameAreaManager::TAreas& loaded,
                                                          const CGameAreaManager::TAreas& loading,
                                                          const CGameAreaManager::TAreas& unloading, TAreaId id) {
  const rstl::ncrc_ptr< CGameArea >* found = FindArea(loaded, id);
  if (found == nullptr) {
    found = FindArea(loading, id);
  }
  return found != nullptr ? found : FindArea(unloading, id);
}

rstl::ncrc_ptr< const CGameArea > CGameAreaManager::GetArea(const TAreaId& area) const {
  const rstl::ncrc_ptr< CGameArea >* const found = FindArea(mLoadedAreas, mLoadingAreas, mUnloadingAreas, area);
  return found != nullptr ? rstl::ncrc_ptr< const CGameArea >(*found) : rstl::ncrc_ptr< const CGameArea >();
}

rstl::ncrc_ptr< CGameArea > CGameAreaManager::Area(const TAreaId& area) {
  const rstl::ncrc_ptr< CGameArea >* const found = FindArea(mLoadedAreas, mLoadingAreas, mUnloadingAreas, area);
  return found != nullptr ? *found : rstl::ncrc_ptr< CGameArea >();
}

rstl::ncrc_ptr< const CGameArea > CGameAreaManager::GetAreaByAssetId(const CObjectId& asset) const {
  rstl::ncrc_ptr< const CGameArea > area = GetLoadedAreaByAssetId(asset);
  if (area.get() == nullptr) {
    area = GetLoadingAreaByAssetId(asset);
    if (area.get() == nullptr) {
      area = GetUnloadingAreaByAssetId(asset);
    }
  }
  return area;
}

rstl::ncrc_ptr< const CGameArea > CGameAreaManager::GetLoadedAreaByAssetId(const CObjectId& asset) const {
  return GetAreaFromListByAssetId(mLoadedAreas, asset);
}

rstl::ncrc_ptr< const CGameArea > CGameAreaManager::GetLoadingAreaByAssetId(const CObjectId& asset) const {
  return GetAreaFromListByAssetId(mLoadingAreas, asset);
}

rstl::ncrc_ptr< const CGameArea > CGameAreaManager::GetUnloadingAreaByAssetId(const CObjectId& asset) const {
  return GetAreaFromListByAssetId(mUnloadingAreas, asset);
}

rstl::ncrc_ptr< CGameArea > CGameAreaManager::AreaByAssetId(const CObjectId& asset) {
  rstl::ncrc_ptr< CGameArea > area = LoadedAreaByAssetId(asset);
  if (area.get() == nullptr) {
    area = LoadingAreaByAssetId(asset);
    if (area.get() == nullptr) {
      area = UnloadingAreaByAssetId(asset);
    }
  }
  return area;
}

rstl::ncrc_ptr< CGameArea > CGameAreaManager::LoadedAreaByAssetId(const CObjectId& asset) {
  return AreaFromListByAssetId(mLoadedAreas, asset);
}

rstl::ncrc_ptr< CGameArea > CGameAreaManager::LoadingAreaByAssetId(const CObjectId& asset) {
  return AreaFromListByAssetId(mLoadingAreas, asset);
}

rstl::ncrc_ptr< CGameArea > CGameAreaManager::UnloadingAreaByAssetId(const CObjectId& asset) {
  return AreaFromListByAssetId(mUnloadingAreas, asset);
}

rstl::ncrc_ptr< const CGameArea > CGameAreaManager::GetAreaFromListByAssetId(const TAreas& areas,
                                                                             const CObjectId& asset) const {
  for (TAreas::iterator it = areas.begin(); it != areas.end(); ++it) {
    if ((*it)->GetAssetId() == asset) {
      return *it;
    }
  }
  return rstl::ncrc_ptr< const CGameArea >();
}

rstl::ncrc_ptr< CGameArea > CGameAreaManager::AreaFromListByAssetId(TAreas& areas, const CObjectId& asset) {
  for (TAreas::iterator it = areas.begin(); it != areas.end(); ++it) {
    if ((*it)->GetAssetId() == asset) {
      return *it;
    }
  }
  return rstl::ncrc_ptr< CGameArea >();
}

rstl::ncrc_ptr< const CGameArea >
CGameAreaManager::GetLoadedOrLoadingAreaByAssetId(const CObjectId& asset) const {
  rstl::ncrc_ptr< const CGameArea > area = GetLoadedAreaByAssetId(asset);
  if (area.get() != nullptr) {
    return area;
  }
  return GetLoadingAreaByAssetId(asset);
}

bool CGameAreaManager::IsAreaConnectionOpen(const CStateManager&, TAreaId a, TAreaId b) const {
  if (a == b) {
    return true;
  }
  if (mCurrentArea->GetId() != a && mCurrentArea->GetId() != b) {
    return false;
  }
  const rstl::ncrc_ptr< const CGameArea > areaA = GetArea(a);
  if (areaA.get() == nullptr || !areaA->IsFullyLoaded()) {
    return false;
  }
  const rstl::ncrc_ptr< const CGameArea > areaB = GetArea(b);
  if (areaB.get() == nullptr || !areaB->IsFullyLoaded()) {
    return false;
  }
  const rstl::vector< CObjectId >& neighbors = areaA->GetNeighborRooms();
  for (rstl::vector< CObjectId >::const_iterator it = neighbors.begin(); it != neighbors.end(); ++it) {
    if (areaB.get() == GetLoadedAreaByAssetId(*it).get()) {
      const rstl::ncrc_ptr< const CGameArea > other = mCurrentArea->GetId() == a ? areaB : areaA;
      const TDockDoorList* const doors =
          static_cast< const TDockDoorList* >(other->GetGameObjectSmallList(NGameObjectList::kSL_DockDoors));
      for (const CDockDoorGOC* door = doors->GetObjects().first(); door != nullptr;
           door = door->mLinkDockDoor.mNext) {
        if (door->IsAttachedDoorOpen()) {
          return true;
        }
      }
      return false;
    }
  }
  return false;
}

TAreaId CGameAreaManager::GetCurrentAreaId() const { return mCurrentArea->GetId(); }

const CObjectId& CGameAreaManager::GetCurrentAreaAssetId() const { return mCurrentArea->GetAssetId(); }

bool CGameAreaManager::IsOrParentOfCurrentAreaAssetId(const CObjectId& asset) const {
  return IsOrParentOfComparisonAreaAssetId(asset, mCurrentArea->GetAssetId());
}

bool CGameAreaManager::IsOrParentOfComparisonAreaAssetId(const CObjectId& asset, const CObjectId& comparison) const {
  const CGameArea* area = GetLoadedAreaByAssetId(comparison).get();
  while (area != nullptr) {
    if (area->GetAssetId() == asset) {
      return true;
    }
    area = GetLoadedAreaByAssetId(area->GetParentAssetId()).get();
  }
  return false;
}

rstl::ncrc_ptr< CGameArea > CGameAreaManager::CurrentArea() { return mCurrentArea; }

rstl::ncrc_ptr< const CGameArea > CGameAreaManager::GetCurrentArea() const { return mCurrentArea; }

void CGameAreaManager::SetCurrentArea(CStateManager& mgr, const TAreaId& area) {
  if (mCurrentArea.get() != nullptr && mCurrentArea->GetId() == area) {
    return;
  }
  const rstl::ncrc_ptr< CGameArea > previous = mCurrentArea;
  mCurrentArea = static_cast< const rstl::ncrc_ptr< CGameArea >& >(Area(area)); // copied, not moved
  CAudioManager::UpdateListenerAreaAssetId(mCurrentArea->GetAssetId());
  mCurrentArea->NotifySetAsCurrentArea(mgr);
  mCurrentAreaChanged.Send(mgr);
  if (previous.get() != nullptr) {
    previous->NotifyRemovedAsCurrentArea(mgr);
  }
}

bool CGameAreaManager::CanLoadArea(const CObjectId& asset) const {
  return asset != CObjectId::Invalid() && gpAreaPakManager->HasValidWorldPakResourceId(asset);
}

TAreaId CGameAreaManager::BeginAreaLoad(const CObjectId& asset, EAreaLoadType type) {
#ifdef REPRIMED
  reprimed_area_load(this, &asset, type);
#endif
  rstl::ncrc_ptr< CGameArea > area = LoadedAreaByAssetId(asset);
  if (area.get() != nullptr) {
    area->SetUnloadWhenLoadComplete(false);
    return area->GetId();
  }
  area = LoadingAreaByAssetId(asset);
  if (area.get() != nullptr) {
    if (type == kALT_Load) {
      area->SetLoadType(kALT_Load);
    }
    area->SetUnloadWhenLoadComplete(false);
    return area->GetId();
  }
  area = UnloadingAreaByAssetId(asset);
  if (area.get() != nullptr) {
    if (type == kALT_Load) {
      area->SetLoadWhenUnloadingComplete(true);
    } else {
      area->SetPreloadWhenUnloadingComplete(true);
    }
    return area->GetId();
  }

  const TAreaId id = AllocateAreaUniqueId();
  area = rstl::make_ncrc_ptr< CGameArea >(id, asset, mRandom.Next());
  area->SetLoadType(type);
  // Before the areas that lie in it.
  TAreas::iterator before = mLoadingAreas.begin();
  while (before != mLoadingAreas.end() && (*before)->GetParentAssetId() != asset) {
    ++before;
  }
  mLoadingAreas.insert(before, area);
  mAreaCreated.Send(*area);
  return id;
}

TAreaId CGameAreaManager::AllocateAreaUniqueId() {
  const ushort place = mFirstFree;
  mFirstFree = mNextFree[place];
  mNextFree[place] = skMaxAreas;
  if (place == mLastFree) {
    mLastFree = skMaxAreas;
  }
  return TAreaId(place, ++mVersions[place]);
}

void CGameAreaManager::DeallocateAreaUniqueId(TAreaId area) {
  const ushort place = area.Value();
  if (mNextFree[place] == skMaxAreas && mLastFree != place) {
    if (mFirstFree == skMaxAreas) {
      mFirstFree = place;
    }
    if (mLastFree != skMaxAreas) {
      mNextFree[mLastFree] = place;
    }
    mLastFree = place;
  }
}

void CGameAreaManager::BeginAreaUnload(const TAreaId& area) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    if ((*it)->GetId() == area) {
      mUnloadingAreas.push_back(*it);
      mLoadedAreas.erase(it);
      return;
    }
  }
  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end(); ++it) {
    if ((*it)->GetId() == area) {
      (*it)->SetUnloadWhenLoadComplete(true);
      return;
    }
  }
  for (TAreas::iterator it = mUnloadingAreas.begin(); it != mUnloadingAreas.end(); ++it) {
    if ((*it)->GetId() == area) {
      (*it)->SetLoadWhenUnloadingComplete(false);
      (*it)->SetPreloadWhenUnloadingComplete(false);
      return;
    }
  }
}

void CGameAreaManager::BeginUnloadAreasByType(const TRoomTypes& types,
                                              const rstl::growable_reserved_vector< CObjectId, 4 >& except,
                                              EIgnorePreloaded ignore) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end();) {
    if (types.Has((*it)->GetRoomType()) && !(*it)->IsGlobalArea() &&
        rstl::find(except.begin(), except.end(), (*it)->GetAssetId()) == except.end()) {
      mUnloadingAreas.push_back(*it);
      it = mLoadedAreas.erase(it);
    } else {
      ++it;
    }
  }
  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end(); ++it) {
    if (ignore == kIP_Yes && (*it)->GetLoadType() == kALT_Preload) {
      continue;
    }
    if (types.Has((*it)->GetRoomType()) &&
        rstl::find(except.begin(), except.end(), (*it)->GetAssetId()) == except.end()) {
      (*it)->SetUnloadWhenLoadComplete(true);
    }
  }
}

void CGameAreaManager::BeginUnloadAllPreloadedAreas() {
  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end(); ++it) {
    if ((*it)->GetLoadType() == kALT_Preload) {
      (*it)->SetUnloadWhenLoadComplete(true);
    }
  }
}

void CGameAreaManager::ReloadAreaIfStateChanged(CStateManager& mgr, const CObjectId& asset) {
  const rstl::ncrc_ptr< CGameArea > area = LoadedAreaByAssetId(asset);
  if (area.get() != nullptr) {
    if (!area->HaveLoadUnitsChangedSinceLastLoad(mgr)) {
      return;
    }
    BeginAreaUnload(area->GetId());
  }
  BeginAreaLoad(asset, kALT_Load);
}

bool CGameAreaManager::UpdateAllAreasUnload(CStateManager& mgr, float dt) {
  if (mLoadingAreas.size() != 0) {
    const ulong start = CStopwatch::Now();
    UpdateAreaLoading(mgr, dt);
    UpdateLoadedAreaList(mgr);
    dt -= CStopwatch::ToSeconds(CStopwatch::Now() - start);
  } else if (mLoadedAreas.size() != 0) {
    // The last ones first.
    for (TAreas::iterator it = mLoadedAreas.end(); it != mLoadedAreas.begin();) {
      --it;
      mUnloadingAreas.push_back(*it);
    }
    mLoadedAreas = TAreas();
  }
  UpdateAreaUnloading(mgr, dt);
  return mUnloadingAreas.size() != 0 || mLoadingAreas.size() != 0 || mLoadedAreas.size() != 0;
}

void CGameAreaManager::UpdateAreaLoading(CStateManager& mgr, float dt) {
  int budget = 50;
  const ulong start = CStopwatch::Now();
  if (mLoadingAreas.size() == 0) {
    return;
  }
  UpdateAreaLoadingPriorities(mgr);
  float left = dt;
  for (TAreas::iterator it = mLoadingAreas.begin(); left > 0.f && it != mLoadingAreas.end();) {
    const rstl::ncrc_ptr< CGameArea > area = *it;
    if (area->IsFullyLoaded()) {
      ++it;
    } else {
      const CGameArea::ELoadResult result = area->LoadAreaAsync(mgr, left, budget);
      if (result == CGameArea::kLR_Preloaded && area->GetUnloadWhenLoadComplete() &&
          area->CanBeginUnloadImmediately()) {
        it = mLoadingAreas.erase(it);
        area->OnCancelPreload();
        mUnloadingAreas.push_back(area);
      } else if (result == CGameArea::kLR_Canceled) {
        area->OnCancelAreaLoad();
        it = mLoadingAreas.erase(it);
        mUnloadingAreas.push_back(area);
      } else {
        ++it;
      }
      left = dt - CStopwatch::ToSeconds(CStopwatch::Now() - start);
    }
  }
}

bool CGameAreaManager::UpdateLoadedAreaList(CStateManager& mgr) {
  rstl::reserved_vector< CObjectId, skMaxAreas > finished; // filled, but not used
  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end();) {
    const rstl::ncrc_ptr< CGameArea > area = *it;
    if (area->IsLoadingWaitingToFinalize()) {
      area->FinishAreaLoad(mgr);
      mLoadedAreas.push_back(area);
      finished.push_back(area->GetAssetId());
      mLastAreaLoadedFrame = mgr.GetFrameCount();
      area->HandleAreaLoadedCallbacks(mgr);
      it = mLoadingAreas.erase(it);
      if (area->GetUnloadWhenLoadComplete()) {
        BeginAreaUnload(area->GetId());
      }
    } else {
      ++it;
    }
  }
  return mLoadingAreas.size() != 0;
}

bool CGameAreaManager::UpdateAreaUnloading(CStateManager& mgr, float dt) {
  const ulong start = CStopwatch::Now();
  float left = dt;
  for (TAreas::iterator it = mUnloadingAreas.begin(); left > 0.f && it != mUnloadingAreas.end();) {
    if ((*it)->UnloadAreaAsync(mgr, left)) {
      if ((*it)->GetId() != kInvalidAreaUniqueId) {
        DeallocateAreaUniqueId((*it)->GetId());
      }
      const bool load = (*it)->GetLoadWhenUnloadComplete();
      const bool preload = (*it)->GetPreloadWhenUnloadComplete();
      const CObjectId asset = (*it)->GetAssetId();
      it = mUnloadingAreas.erase(it);
      if (load || preload) {
        BeginAreaLoad(asset, load ? kALT_Load : kALT_Preload);
      }
    } else {
      ++it;
    }
    left = dt - CStopwatch::ToSeconds(CStopwatch::Now() - start);
  }
  return mUnloadingAreas.size() != 0;
}

// The rooms whose doors are near the player and in front of them go first.
void CGameAreaManager::UpdateAreaLoadingPriorities(CStateManager& mgr) {
  if (mLoadingAreas.size() < 2 || mgr.GetInitPhase() != CStateManager::kIP_Done) {
    return;
  }
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  const rstl::ncrc_ptr< CGameArea > parent =
      mgr.AreaManager()->LoadedAreaByAssetId(rstl::ncrc_ptr< CGameArea >(mCurrentArea)->GetParentAssetId());
  const CRoomControllerGOC* const current =
      CRoomControllerGOC::GetRoomControllerForArea(mgr, *rstl::ncrc_ptr< CGameArea >(mCurrentArea), parent);
  if (player == nullptr || parent.get() == nullptr || current == nullptr) {
    return;
  }

  const NGame::SObjectInfo& place = player->Placement();
  const CVector2f view = CVector2f(place.mTransform.Get(0, 2), place.mTransform.Get(2, 2)).AsNormalizedOrZero();
  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end(); ++it) {
    float priority = 0.f;
    if ((*it)->GetRoomType() == NGameArea::kRT_Room || (*it)->GetRoomType() == NGameArea::kRT_Room7) {
      const CRoomControllerGOC* const controller = CRoomControllerGOC::GetRoomControllerForArea(mgr, **it, parent);
      if (controller != nullptr) {
        const CGuid* const dock =
            parent->GetDockToRoom(current->EntityGOC()->GetInstanceData().mEditorId, controller->EntityGOC()->GetInstanceData().mEditorId);
        if (dock != nullptr) {
          const CGameObjectComponent* const component =
              mgr.ObjectManager().GetComponentById(mgr.ObjectManager().GetUniqueIdForEditorId(*dock));
          if (component != nullptr && component->EntityGOC() != nullptr) {
            const CEntityGOC& door = *component->EntityGOC();
            const float distance = (place.mTranslation - door.Placement().mTranslation).Magnitude();
            const CVector2f toDoor =
                CVector2f(door.Placement().mTranslation.GetX() - place.mTranslation.GetX(),
                          door.Placement().mTranslation.GetZ() - place.mTranslation.GetZ())
                    .AsNormalizedOrZero();
            priority = CMath::Clamp(0.f, distance / -200.f + 1.f, 1.f) * 100.f + 0.f +
                       CMath::Clamp(0.f, (CVector2f::Dot(view, toDoor) + 1.f) * 0.5f, 1.f) * 25.f;
          }
        }
      }
    }
    (*it)->SetLoadPriority(priority);
  }

  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end();) {
    TAreas::iterator next = it;
    ++next;
    TAreas::iterator best = it;
    for (TAreas::iterator other = next; other != mLoadingAreas.end(); ++other) {
      if ((*other)->GetLoadPriority() > (*best)->GetLoadPriority()) {
        best = other;
      }
    }
    if (it != best) {
      mLoadingAreas.swap_nodes(it, best);
    }
    it = next;
  }
}

bool CGameAreaManager::IsAreaAndNeighborAreaLoaded(const TAreaId& id) const {
  const rstl::ncrc_ptr< const CGameArea > area = GetAreaFromListByAreaId(mLoadedAreas, id);
  if (area.get() == nullptr) {
    return false;
  }
  const rstl::vector< CObjectId >& neighbors = area->GetNeighborRooms();
  for (rstl::vector< CObjectId >::const_iterator it = neighbors.begin(); it != neighbors.end(); ++it) {
    if (GetLoadedAreaByAssetId(*it).get() == nullptr) {
      return false;
    }
  }
  return true;
}

bool CGameAreaManager::HasAnyActiveChildAreas(const CObjectId& area) const {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    if ((*it)->GetParentAssetId() == area) {
      return true;
    }
  }
  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end(); ++it) {
    if ((*it)->GetParentAssetId() == area) {
      return true;
    }
  }
  for (TAreas::iterator it = mUnloadingAreas.begin(); it != mUnloadingAreas.end(); ++it) {
    if ((*it)->GetParentAssetId() == area &&
        (short((*it)->GetObjectCount()) > 0 || HasAnyActiveChildAreas((*it)->GetAssetId()))) {
      return true;
    }
  }
  return false;
}

bool CGameAreaManager::HasAnyActiveAreasByType(const TRoomTypes& types, EIgnorePreloaded ignore) const {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    if (types.Has((*it)->GetRoomType()) && !(*it)->IsGlobalArea()) {
      return true;
    }
  }
  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end(); ++it) {
    if (ignore == kIP_Yes && (*it)->GetLoadType() == kALT_Preload) {
      continue;
    }
    if (types.Has((*it)->GetRoomType())) {
      return true;
    }
  }
  for (TAreas::iterator it = mUnloadingAreas.begin(); it != mUnloadingAreas.end(); ++it) {
    if (types.Has((*it)->GetRoomType())) {
      return true;
    }
  }
  return false;
}

bool CGameAreaManager::HasAnyLoadingAreaByType(TRoomTypes types) const {
  for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end(); ++it) {
    const CGameArea& area = **it;
    if (types.Has(area.GetRoomType()) && area.IsLoading() &&
        (area.GetLoadType() == kALT_Load || (area.GetLoadType() == kALT_Preload && !area.IsPreloaded()))) {
      return true;
    }
  }
  return false;
}

bool CGameAreaManager::HasAnyUnloadingAreasByType(TRoomTypes types) const {
  for (TAreas::iterator it = mUnloadingAreas.begin(); it != mUnloadingAreas.end(); ++it) {
    if (types.Has((*it)->GetRoomType())) {
      return true;
    }
  }
  return false;
}

void CGameAreaManager::AddBeginAreaLoadingCallback(const CObjectId& asset, const TBeginLoadingCallback& callback) {
  for (rstl::vector< SBeginLoadingCallbacks >::iterator it = mBeginLoadingCallbacks.begin();
       it != mBeginLoadingCallbacks.end(); ++it) {
    if (it->mAsset == asset) {
      rstl::reserve_by_doubling(it->mCallbacks, ulong(long(it->mCallbacks.size()) + 1), 1);
      it->mCallbacks.push_back(callback);
      return;
    }
  }
  rstl::reserve_by_doubling(mBeginLoadingCallbacks, ulong(long(mBeginLoadingCallbacks.size()) + 1), 1);
  SBeginLoadingCallbacks added;
  added.mAsset = asset;
  added.mCallbacks.reserve(1);
  added.mCallbacks.push_back(callback);
  mBeginLoadingCallbacks.push_back(rstl::move(added));
}

void CGameAreaManager::RemoveBeginAreaLoadingCallback(const CObjectId& asset, const TBeginLoadingCallback& callback) {
  for (rstl::vector< SBeginLoadingCallbacks >::iterator it = mBeginLoadingCallbacks.begin();
       it != mBeginLoadingCallbacks.end(); ++it) {
    if (it->mAsset == asset) {
      const rstl::vector< TBeginLoadingCallback >::iterator last =
          rstl::remove(it->mCallbacks.begin(), it->mCallbacks.end(), callback);
      if (last != it->mCallbacks.end()) {
        it->mCallbacks.erase(last, it->mCallbacks.end());
        if (it->mCallbacks.empty()) {
          *it = rstl::move(mBeginLoadingCallbacks.back());
          mBeginLoadingCallbacks.pop_back();
          return;
        }
      }
    }
  }
}

void CGameAreaManager::NotifyBeginAreaLoading(CStateManager& mgr, const CObjectId& asset, TAreaId id) {
  const rstl::ncrc_ptr< CGameArea >* const area = FindArea(mLoadingAreas, id);
  if (area == nullptr) {
    return;
  }
  for (const SBeginLoadingCallbacks& entry : mBeginLoadingCallbacks) {
    if (entry.mAsset == asset) {
      for (const TBeginLoadingCallback& callback : entry.mCallbacks) {
        callback(mgr, **area);
      }
    }
  }
}

rstl::single_ptr< ISlot > CGameAreaManager::ConnectToAreaCreatedSignal(TFunctorR< void, CGameArea& > callback,
                                                                       EBroadcastCurrentState broadcast) {
  if (broadcast == kBCS_Yes) {
    for (TAreas::iterator it = mLoadingAreas.begin(); it != mLoadingAreas.end(); ++it) {
      callback(**it);
    }
    for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
      callback(**it);
    }
  }
  return mAreaCreated.Connect(callback);
}

rstl::single_ptr< ISlot >
CGameAreaManager::ConnectToCurrentAreaChangedSignal(TFunctorR< void, CStateManager& > callback) {
  return mCurrentAreaChanged.Connect(callback);
}

rstl::single_ptr< ISlot > CGameAreaManager::ConnectPathFindAreaUnloaded(
    const TFunctorR< void, CStateManager&, const CPFArea& >& callback) {
  return mPathFindAreaUnloaded.Connect(callback);
}

void CGameAreaManager::RemovePathFindArea(CStateManager& mgr, int area) {
  mPathFindAreas.RemoveArea(area, CPathFindAreaUnloadedCallback(mgr, mPathFindAreaUnloaded));
}

TUniqueId CGameAreaManager::GetFirstEntityUniqueIdForDataEnum(const CDataEnumValue& value) const {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    const TUniqueId id = (*it)->GetFirstEntityUniqueIdForDataEnum(value);
    if (id != kInvalidUniqueId) {
      return id;
    }
  }
  return kInvalidUniqueId;
}

rstl::ncrc_ptr< const CGameArea > CGameAreaManager::GetAreaFromListByAreaId(const TAreas& areas, TAreaId area) const {
  for (TAreas::iterator it = areas.begin(); it != areas.end(); ++it) {
    if ((*it)->GetId() == area) {
      return *it;
    }
  }
  return rstl::ncrc_ptr< const CGameArea >();
}

void CGameAreaManager::ForEachArea_BeginFrame(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->BeginFrame().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_BeforeThink(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->BeforeThink().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_Think(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->Think().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_Think_Composed(
    CStateManager& mgr, float dt, const TFunctorR< void, const TThinkSlot&, CStateManager&, const float >& callback) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->Think().EmitComposed(mgr, dt, callback);
  }
}

void CGameAreaManager::ForEachArea_AfterThink(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->AfterThink().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_BeforePhysics(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->PrePhysicsUpdate().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_UpdatePhysics(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->PostPhysicsUpdate().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_AfterPhysics(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->AfterPhysics().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_SpecialCaseTouch(CStateManager& mgr, CSpecialCaseTouchVisitor& visitor) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->SpecialTouches().Emit(mgr, visitor);
  }
}

void CGameAreaManager::ForEachArea_BeforeTouch(CStateManager& mgr) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->BeforeTouch().Emit(mgr);
  }
}

void CGameAreaManager::ForEachArea_AfterTouch(CStateManager& mgr) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->AfterTouch().Emit(mgr);
  }
}

void CGameAreaManager::ForEachArea_CinematicStarted(CStateManager& mgr) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->CinematicStarted().Emit(mgr);
  }
}

void CGameAreaManager::ForEachArea_BeforeUpdateDisplayManager(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->BeforeUpdateDisplayManager().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_AfterUpdateDisplayManager(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->AfterUpdateDisplayManager().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_UpdateEffects(
    const CStateManager& mgr, float dt,
    const TFunctorR< void, const TEffectSlot&, const CStateManager&, const float >& callback) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->UpdateEffects().EmitComposed(mgr, dt, callback);
    (*it)->UpdateCharacterEffects().Emit(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_BeforeUpdateRenderState(CStateManager& mgr) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->BeforeRenderState().Emit(mgr);
  }
}

void CGameAreaManager::ForEachArea_UpdateRenderState(const CStateManager& mgr) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->RenderState().Emit(mgr);
  }
}

void CGameAreaManager::ForEachArea_UpdateEffectsManager(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->UpdateEffectsManager(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_UpdateDecalManager(CStateManager& mgr, float dt) {
  dt *= mgr.GetCurrentTimeScale();
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->UpdateDecalManager(mgr, dt);
  }
}

void CGameAreaManager::ForEachArea_SetInventoryCallback(CStateManager& mgr, const CDataEnumValue& item, float before,
                                                        float after) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->InventoryAmount().Emit(mgr, item, before, after);
  }
}

void CGameAreaManager::ForEachArea_SetInventoryCapacityCallback(CStateManager& mgr, const CDataEnumValue& item,
                                                                float before, float after) {
  for (TAreas::iterator it = mLoadedAreas.begin(); it != mLoadedAreas.end(); ++it) {
    (*it)->InventoryCapacity().Emit(mgr, item, before, after);
  }
}

void CGameAreaManager::SetRandomSeed(uint seed) { mRandom.SetSeed(seed); }

namespace NGameAreaManager {
float get_modified_delta_time(const CStateManager& mgr, float dt) { return mgr.GetCurrentTimeScale() * dt; }
} // namespace NGameAreaManager

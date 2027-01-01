#include "MetroidPrime/Components/CRoomControllerGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/COcclusionGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRoomController.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector_grow.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_RequestLoadRoom = {0xb8225396};
static const NScriptMsg::EScriptAction skSA_RequestUnloadRoom = {0x475532a5};
static const NScriptMsg::EScriptAction skSA_RequestPreloadRoom = {0xaf96f1a1};
static const NScriptMsg::EScriptAction skSA_RequestCancelRoomPreload = {0x7f54764e};
static const NScriptMsg::EScriptAction skSA_RequestUnloadIfOrphaned = {0x3dacad24};
static const NScriptMsg::EScriptEvent skSE_Loaded = {0xf0a9cb5a};
static const NScriptMsg::EScriptEvent skSE_Unloaded = {0xf8ab527d};
static const NScriptMsg::EScriptEvent skSE_RemovedAsCurrent = {0x85adb2fd};
static const NScriptMsg::EScriptEvent skSE_SetAsCurrent = {0xdfe1c275};
static const NScriptMsg::EScriptEvent skSE_LoadedAsCurrent = {0x3dc04e78};
static const NScriptMsg::EScriptLink skSL_Neighbors = {0x3bf60e3d};
static const EComponentInterfaceType skRoomControllerType = EComponentInterfaceType(0x83cc17aa);

typedef CGameObjectSmallList< TSmallListAccessor< CRoomControllerGOC, &CRoomControllerGOC::mLinkRoomController > >
    TRoomControllerList;

static inline TAreaId IdOf(const rstl::ncrc_ptr< const CGameArea >& area) {
  return area ? area->GetId() : kInvalidAreaUniqueId;
}

COMPONENT_CASTS_SOURCE(CRoomControllerGOC, 0x83cc17aa)

COMPONENT_TYPE_SOURCE(CRoomControllerGOC, 0x83cc17aa)

COMPONENT_INTERFACE_SOURCE(CRoomControllerGOC, 0x83cc17aa)

void CRoomControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1d7e79f1:
    OnAction_RequestActivateRoom(mgr, msg);
    break;
  case 0x32c69725:
    OnAction_RequestDeactivateRoom(mgr, msg);
    break;
  case 0x3dacad24:
    OnAction_RequestUnloadIfOrphaned(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x475532a5:
    OnAction_RequestUnloadRoom(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6cf43d07:
    OnAction_SetGlobalAreaAsCurrentArea(mgr, msg);
    break;
  case 0x7f54764e:
    OnAction_RequestCancelRoomPreload(mgr, msg);
    break;
  case 0xaf96f1a1:
    OnAction_RequestPreloadRoom(mgr, msg);
    break;
  case 0xb8225396:
    OnAction_RequestLoadRoom(mgr, msg);
    break;
  case 0xed2e1f21:
    OnAction_RequestRoomMove(mgr, msg);
    break;
  case 0xf27f82b5:
    OnAction_SetRoomAsCurrentArea(mgr, msg);
    break;
  }
}

CRoomControllerGOC::CRoomControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mLoadRequests(0)
, mPreloadRequests(0)
, mHasLoadingCallback(false)
, mHasStateCallback(false)
, mNeighborState(kNS_None)
, mInList(false) {}

CRoomControllerGOC::~CRoomControllerGOC() {}

inline void CRoomControllerGOC::AddToList(CStateManager& mgr) {
  if (!mInList) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_RoomControllers)
        ->AddObject(mgr.ObjectManager(), *this, false);
    mInList = true;
  }
}

inline void CRoomControllerGOC::RemoveFromList() {
  if (mInList) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_RoomControllers)->RemoveObject(*this);
    mInList = false;
  }
}

inline void CRoomControllerGOC::QueueToNeighbors(NScriptMsg::EScriptAction action) const {
  CGameArea* const area = EntityGOC()->GetArea();
  for (const TUniqueId& id : mNeighbors) {
    area->QueueScriptMsg(CScriptMsg::Create(action, GetUniqueId(), id, rstl::rc_ptr< const SLdrActionPayload >(),
                                            NScriptMsg::skNoEvent));
  }
}

void CRoomControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  UnloadArea(mgr);
  RemoveFromList();
  const CObjectId& room = Properties< SLdrRoomController >().x8_;
  CGameAreaManager* const areas = mgr.AreaManager();
  if (mHasStateCallback) {
    const TAreaId id = IdOf(areas->GetAreaByAssetId(room));
    if (CGameArea* const area = areas->Area(id).get()) {
      area->RemoveStateNotificationCallback(
          CGameArea::TStateCallback(this, &CRoomControllerGOC::AreaStateChangedCallback));
    }
  }
  if (mHasLoadingCallback) {
    areas->RemoveBeginAreaLoadingCallback(
        room, CGameAreaManager::TBeginLoadingCallback(this, &CRoomControllerGOC::OnBeginAreaLoadingCallback));
    mHasLoadingCallback = false;
  }
}

void CRoomControllerGOC::OnAction_RequestLoadRoom(CStateManager& mgr, const CScriptMsg& msg) {
  RequestLoadRoom(mgr);
}

void CRoomControllerGOC::OnAction_RequestUnloadRoom(CStateManager& mgr, const CScriptMsg& msg) {
  RequestUnloadRoom(mgr);
}

void CRoomControllerGOC::OnAction_SetRoomAsCurrentArea(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const TAreaId id = GetAreaId(mgr);
    if (id != kInvalidAreaUniqueId) {
      mgr.AreaManager()->SetCurrentArea(mgr, id);
    }
  }
}

void CRoomControllerGOC::OnAction_SetGlobalAreaAsCurrentArea(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const rstl::ncrc_ptr< CGameArea > area =
        mgr.AreaManager()->LoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
    mgr.AreaManager()->SetCurrentArea(mgr, area->GetId());
  }
}

void CRoomControllerGOC::OnAction_RequestUnloadIfOrphaned(CStateManager& mgr, const CScriptMsg& msg) {
  if (mLoadRequests <= 0) {
    UnloadArea(mgr);
  }
}

void CRoomControllerGOC::OnAction_RequestPreloadRoom(CStateManager& mgr, const CScriptMsg& msg) {
  RequestPreloadRoom(mgr);
}

void CRoomControllerGOC::OnAction_RequestCancelRoomPreload(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPreloadRequests != 0) {
    --mPreloadRequests;
    if (mPreloadRequests <= 0 && mLoadRequests < 1) {
      UnloadArea(mgr);
    }
  }
}

void CRoomControllerGOC::OnAction_RequestActivateRoom(CStateManager& mgr, const CScriptMsg& msg) {
  if (const rstl::ncrc_ptr< CGameArea > area = Area(mgr)) {
    area->SetActiveState(mgr, CGameArea::kAAS_Active);
  }
}

void CRoomControllerGOC::OnAction_RequestDeactivateRoom(CStateManager& mgr, const CScriptMsg& msg) {
  if (const rstl::ncrc_ptr< CGameArea > area = Area(mgr)) {
    area->SetActiveState(mgr, CGameArea::kAAS_Inactive);
  }
}

void CRoomControllerGOC::OnAction_RequestRoomMove(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && GetAreaLoaded(mgr)) {
    if (const rstl::ncrc_ptr< CGameArea > area = Area(mgr)) {
      area->MoveArea(mgr, EntityGOC()->Placement().mTranslation - area->GetTransform().GetTranslation());
    }
  }
}

void CRoomControllerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (mgr.AreaManager()->CanLoadArea(Properties< SLdrRoomController >().x8_)) {
    CacheNeighboringRoomIds(mgr);
    ChangeGameObjectSmallListResidence(mgr, IsReallyActive());
    SetAreaLoadingCallbackForState(mgr);
  } else {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  }
}

void CRoomControllerGOC::CacheNeighboringRoomIds(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  {
    CGameAreaDockManager::TRooms rooms;
    EntityGOC()->GetArea()->GetNeighboringRoomControllers(EntityGOC()->GetInstanceData().mEditorId, rooms);
    for (const auto& room : rooms) {
      if (room.second == NGameArea::ERoomType(-1)) {
        continue;
      }
      const CGameObjectComponent* const object = objects.GetComponentById(objects.GetUniqueIdForEditorId(room.first));
      if (object != nullptr && object->EntityGOC() != nullptr) {
        const TUniqueId id = object->EntityGOC()->GetFirstComponentByInterfaceType(objects, skRoomControllerType);
        const CGameObjectComponent* const controller = objects.GetComponentById(id);
        if (controller != nullptr &&
            mgr.AreaManager()->CanLoadArea(static_cast< const CRoomControllerGOC* >(controller)->GetRoomResourceId())) {
          rstl::make_room(mNeighbors);
          mNeighbors.push_back(id);
        }
      }
    }
  }
  rstl::vector< TUniqueId > linked;
  FindLinkedComponents(objects, skSL_Neighbors, skRoomControllerType, linked);
  for (const TUniqueId& id : linked) {
    const CGameObjectComponent* const controller = objects.GetComponentById(id);
    if (controller != nullptr &&
        mgr.AreaManager()->CanLoadArea(static_cast< const CRoomControllerGOC* >(controller)->GetRoomResourceId()) &&
        rstl::find(mNeighbors.begin(), mNeighbors.end(), id) == mNeighbors.end()) {
      rstl::make_room(mNeighbors);
      mNeighbors.push_back(id);
    }
  }
}

void CRoomControllerGOC::ChangeGameObjectSmallListResidence(CStateManager& mgr, bool in) {
  if (in) {
    AddToList(mgr);
  } else {
    RemoveFromList();
  }
}

void CRoomControllerGOC::SetAreaLoadingCallbackForState(CStateManager& mgr) {
  if (!mHasLoadingCallback) {
    mgr.AreaManager()->AddBeginAreaLoadingCallback(
        Properties< SLdrRoomController >().x8_,
        CGameAreaManager::TBeginLoadingCallback(this, &CRoomControllerGOC::OnBeginAreaLoadingCallback));
    mHasLoadingCallback = true;
  }
}

void CRoomControllerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  ChangeGameObjectSmallListResidence(mgr, IsReallyActive());
  if (IsReallyActive()) {
    if (mLoadRequests > 0) {
      LoadArea(mgr);
    } else if (mPreloadRequests > 0) {
      PreloadArea(mgr);
    }
  } else {
    UnloadArea(mgr);
  }
}

TAreaId CRoomControllerGOC::LoadArea(CStateManager& mgr) {
  return mgr.AreaManager()->BeginAreaLoad(Properties< SLdrRoomController >().x8_, kALT_Load);
}

TAreaId CRoomControllerGOC::PreloadArea(CStateManager& mgr) {
  return mgr.AreaManager()->BeginAreaLoad(Properties< SLdrRoomController >().x8_, kALT_Preload);
}

void CRoomControllerGOC::UnloadArea(CStateManager& mgr) {
  CGameAreaManager* const areas = mgr.AreaManager();
  const TAreaId id = IdOf(areas->GetAreaByAssetId(Properties< SLdrRoomController >().x8_)); // lets go of the area first
  areas->BeginAreaUnload(id);
  UnloadNeighborAreas(mgr, kUAT_Preloaded);
}

void CRoomControllerGOC::AddOcclusionPortal(TUniqueId id) {
  if (rstl::find(mOcclusionPortals.begin(), mOcclusionPortals.end(), id) == mOcclusionPortals.end()) {
    rstl::make_room(mOcclusionPortals);
    mOcclusionPortals.push_back(id);
  }
}

bool CRoomControllerGOC::HasOcclusionPortals() const {
  return !mOcclusionPortals.empty();
}

bool CRoomControllerGOC::AreAnyOcclusionPortalsVisible(const CStateManager& mgr) const {
  for (const TUniqueId& id : mOcclusionPortals) {
    const COcclusionGOC* const portal = COcclusionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
    if (portal != nullptr && portal->IsVisible(mgr)) {
      return true;
    }
  }
  return false;
}

TAreaId CRoomControllerGOC::GetAreaId(const CStateManager& mgr) const {
  return IdOf(GetArea(mgr));
}

void CRoomControllerGOC::AreaStateChangedCallback(CStateManager& mgr, CGameArea& area,
                                                  const NGameArea::EAreaStateChange change) {
  switch (change) {
  case NGameArea::kASC_Loaded:
    QueueScriptMsgs(skSE_Loaded, mgr);
    if (mgr.AreaManager()->GetCurrentAreaId() == GetAreaId(mgr)) {
      QueueScriptMsgs(skSE_LoadedAsCurrent, mgr);
    }
    break;
  case NGameArea::kASC_Unloaded:
    QueueScriptMsgs(skSE_Unloaded, mgr);
    break;
  case NGameArea::kASC_SetAsCurrent:
    QueueScriptMsgs(skSE_SetAsCurrent, mgr);
    LoadNeighborAreas(mgr, kALT_Load);
    break;
  case NGameArea::kASC_RemovedAsCurrent:
    QueueScriptMsgs(skSE_RemovedAsCurrent, mgr);
    area.QueueScriptMsg(CScriptMsg::Create(skSA_RequestUnloadIfOrphaned, GetUniqueId(), GetUniqueId(),
                                           rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
    UnloadNeighborAreas(mgr, kUAT_Preloaded);
    break;
  default:
    break;
  }
}

void CRoomControllerGOC::OnBeginAreaLoadingCallback(CStateManager& mgr, CGameArea& area) {
  area.SetAreaTransform(GetRoomTransform());
  area.AddStateNotificationCallback(CGameArea::TStateCallback(this, &CRoomControllerGOC::AreaStateChangedCallback));
  mHasStateCallback = true;
  rstl::vector< CObjectId > rooms;
  GetNeighborAreaAssetIds(mgr, rooms);
  area.SetNeighborRooms(rstl::move(rooms));
}

void CRoomControllerGOC::RequestLoadRoom(CStateManager& mgr) {
  if (IsReallyActive()) {
    LoadArea(mgr);
  }
  ++mLoadRequests;
}

rstl::ncrc_ptr< const CGameArea > CRoomControllerGOC::GetArea(const CStateManager& mgr) const {
  return static_cast< const CGameAreaManager* >(mgr.AreaManager())
      ->GetAreaByAssetId(Properties< SLdrRoomController >().x8_);
}

rstl::ncrc_ptr< CGameArea > CRoomControllerGOC::Area(CStateManager& mgr) {
  return mgr.AreaManager()->AreaByAssetId(Properties< SLdrRoomController >().x8_);
}

const CTransform4f& CRoomControllerGOC::GetRoomTransform() const {
  return EntityGOC()->Placement().mTransform;
}

void CRoomControllerGOC::GetNeighborAreaAssetIds(const CStateManager& mgr, rstl::vector< CObjectId >& out) const {
  out.clear();
  out.reserve(mNeighbors.size());
  for (const TUniqueId& id : mNeighbors) {
    if (const CGameObjectComponent* const controller = mgr.GetObjectManager().GetComponentById(id)) {
      out.push_back(static_cast< const CRoomControllerGOC* >(controller)->GetRoomResourceId());
    }
  }
}

void CRoomControllerGOC::RequestUnloadRoom(CStateManager& mgr) {
  --mLoadRequests;
  if (IsReallyActive()) {
    CGameAreaManager* const areas = mgr.AreaManager();
    const TAreaId id = GetAreaId(mgr);
    const bool unload = mLoadRequests <= 0 && id != areas->GetCurrentAreaId();
    const bool preload = mPreloadRequests > 0 && id != areas->GetCurrentAreaId();
    if (unload) {
      UnloadArea(mgr);
    }
    if (preload) {
      PreloadArea(mgr);
    }
  }
}

void CRoomControllerGOC::RequestPreloadRoom(CStateManager& mgr) {
  if (IsReallyActive()) {
    PreloadArea(mgr);
  }
  ++mPreloadRequests;
}

bool CRoomControllerGOC::GetAreaLoaded(const CStateManager& mgr) const {
  return static_cast< const CGameAreaManager* >(mgr.AreaManager())
             ->GetLoadedAreaByAssetId(Properties< SLdrRoomController >().x8_)
             .get() != nullptr;
}

void CRoomControllerGOC::LoadNeighborAreas(CStateManager& mgr, EAreaLoadType type) {
  if (mNeighborState == kNS_None || (type == kALT_Load && mNeighborState == kNS_Preloaded)) {
    QueueToNeighbors(type != kALT_Preload ? skSA_RequestLoadRoom : skSA_RequestPreloadRoom);
    mNeighborState = type != kALT_Preload ? kNS_Loaded : kNS_Preloaded;
  }
}

void CRoomControllerGOC::UnloadNeighborAreas(CStateManager& mgr, EUnloadAreaType type) {
  if (type == kUAT_Loaded) {
    QueueToNeighbors(skSA_RequestCancelRoomPreload);
    mNeighborState = kNS_None;
  } else if (mNeighborState != kNS_None) {
    QueueToNeighbors(skSA_RequestUnloadRoom);
    mNeighborState = kNS_None;
  }
}

bool CRoomControllerGOC::GetAreaUnloaded(const CStateManager& mgr) const {
  return GetArea(mgr).get() == nullptr;
}

const CObjectId& CRoomControllerGOC::GetRoomResourceId() const {
  return Properties< SLdrRoomController >().x8_;
}

const CRoomControllerGOC* CRoomControllerGOC::GetRoomControllerForArea(const CStateManager& mgr, const CGameArea& area,
                                                                       rstl::rc_ptr< CGameArea > from) {
  while (from) {
    if (const TRoomControllerList* const list = static_cast< const TRoomControllerList* >(
            static_cast< const CGameArea& >(*from).GetGameObjectSmallList(NGameObjectList::kSL_RoomControllers))) {
      for (const CRoomControllerGOC* it = list->GetObjects().first(); it != nullptr;
           it = it->mLinkRoomController.mNext) {
        if (it->GetRoomResourceId() == area.GetAssetId()) {
          return it;
        }
      }
    }
    from = mgr.AreaManager()->LoadedAreaByAssetId(from->GetParentAssetId());
  }
  return nullptr;
}

COMPONENT_CONSTRUCT(CRoomControllerGOC)
COMPONENT_SIZE(CRoomControllerGOC)

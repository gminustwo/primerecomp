#include "MetroidPrime/Components/CRoomPreloaderGOC.hpp"

#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRoomControllerGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRoomPreloader.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Preloaded = {0xae8298e9};
static const NScriptMsg::EScriptEvent skSE_Loaded = {0x74437c0b};

typedef CGameObjectSmallList< TSmallListAccessor< CRoomControllerGOC, &CRoomControllerGOC::mLinkRoomController > >
    TRoomControllerList;

COMPONENT_CASTS_SOURCE(CRoomPreloaderGOC, 0xb2da6936)

CRoomPreloaderGOC::CRoomPreloaderGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CRoomPreloaderGOC::Think)
, mState(kS_None) {}

CRoomPreloaderGOC::~CRoomPreloaderGOC() {}

COMPONENT_TYPE_SOURCE(CRoomPreloaderGOC, 0xb2da6936)

COMPONENT_INTERFACE_SOURCE(CRoomPreloaderGOC, 0xb2da6936)

void CRoomPreloaderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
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
  case 0x757ffe45:
    OnAction_StartCompleteLoad(mgr, msg);
    break;
  case 0x934a4b98:
    OnAction_StartUnload(mgr, msg);
    break;
  case 0xc31cb7c5:
    OnAction_StartPreload(mgr, msg);
    break;
  }
}

void CRoomPreloaderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CObjectId::Invalid();
  EntityGOC()
      ->GetArea()
      ->GameObjectSmallList(NGameObjectList::kSL_RoomPreloaders)
      ->AddObject(mgr.GetObjectManager(), *this, false);
}

void CRoomPreloaderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
  IGameObjectSmallList* const list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_RoomPreloaders);
  if (IsReallyActive()) {
    list->AddObject(mgr.GetObjectManager(), *this, false);
  } else {
    list->RemoveObject(*this);
  }
}

void CRoomPreloaderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (Properties< SLdrRoomPreloader >().x18_ && GetPreloadAreaId(mgr) != kInvalidAreaUniqueId) {
    UnloadArea(mgr);
  }
  mThinkSlot.Disconnect();
  IGameObjectSmallList* const list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_RoomPreloaders);
  if (list->IsObjectInList(this)) {
    list->RemoveObject(*this);
  }
}

void CRoomPreloaderGOC::OnAction_StartPreload(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    LoadArea(mgr, true);
  }
}

void CRoomPreloaderGOC::OnAction_StartCompleteLoad(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    LoadArea(mgr, false);
  }
}

void CRoomPreloaderGOC::OnAction_StartUnload(CStateManager& mgr, const CScriptMsg& msg) {
  UnloadArea(mgr);
}

void CRoomPreloaderGOC::Think(CStateManager& mgr, float dt) {
  const rstl::ncrc_ptr< const CGameArea > area = GetArea(mgr);
  if (area.get() == nullptr) {
    mState = kS_None;
  } else if (mState == kS_Preloaded) {
    if (!area->IsFullyLoaded()) {
      return;
    }
    QueueScriptMsgs(skSE_Loaded, mgr);
    mThinkSlot.SetActive(false);
    mState = kS_Loaded;
    return;
  } else if (mState != kS_Loaded) {
    if (mState == kS_None && (area->IsPreloaded() || area->IsFullyLoaded())) {
      QueueScriptMsgs(skSE_Preloaded, mgr);
      mState = kS_Preloaded;
    }
    return;
  }
  mThinkSlot.SetActive(false);
}

rstl::ncrc_ptr< const CGameArea > CRoomPreloaderGOC::GetArea(const CStateManager& mgr) const {
  return mgr.AreaManager()->GetAreaByAssetId(Properties< SLdrRoomPreloader >().x8_);
}

rstl::ncrc_ptr< CGameArea > CRoomPreloaderGOC::Area(CStateManager& mgr) {
  return mgr.AreaManager()->AreaByAssetId(Properties< SLdrRoomPreloader >().x8_);
}

TAreaId CRoomPreloaderGOC::GetPreloadAreaId(const CStateManager& mgr) const {
  const rstl::ncrc_ptr< const CGameArea > area = GetArea(mgr);
  return area.get() != nullptr ? area->GetId() : kInvalidAreaUniqueId;
}

bool CRoomPreloaderGOC::IsTargetRoomFullyLoaded(const CStateManager& mgr) const {
  const rstl::ncrc_ptr< const CGameArea > area = GetArea(mgr);
  return area.get() != nullptr && area->IsFullyLoaded();
}

void CRoomPreloaderGOC::LoadArea(CStateManager& mgr, bool preload) {
  const CObjectId& room = Properties< SLdrRoomPreloader >().x8_;
  if (room == CObjectId::Invalid() || !mgr.AreaManager()->CanLoadArea(room)) {
    return;
  }
  if (CRoomControllerGOC* const controller = RoomControllerForArea(mgr)) {
    if (preload) {
      controller->RequestPreloadRoom(mgr);
    } else {
      controller->RequestLoadRoom(mgr);
    }
  } else {
    mgr.AreaManager()->BeginAreaLoad(room, preload ? kALT_Preload : kALT_Load);
  }
  mState = kS_None;
  if (mThinkSlot.GetSignal() == nullptr) {
    EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  }
  mThinkSlot.SetActive(true);
}

void CRoomPreloaderGOC::UnloadArea(CStateManager& mgr) {
  if (IsReallyActive() && GetPreloadAreaId(mgr) != kInvalidAreaUniqueId) {
    if (CRoomControllerGOC* const controller = RoomControllerForArea(mgr)) {
      controller->RequestUnloadRoom(mgr);
    } else {
      mgr.AreaManager()->BeginAreaUnload(GetPreloadAreaId(mgr));
    }
  }
}

CRoomControllerGOC* CRoomPreloaderGOC::RoomControllerForArea(CStateManager& mgr) {
  const CObjectId& room = Properties< SLdrRoomPreloader >().x8_;
  rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->LoadedAreaByAssetId(EntityGOC()->GetArea()->GetParentAssetId());
  while (area.get() != nullptr) {
    if (const TRoomControllerList* const list = static_cast< const TRoomControllerList* >(
            area->GameObjectSmallList(NGameObjectList::kSL_RoomControllers))) {
      for (CRoomControllerGOC* it = list->GetObjects().first(); it != nullptr; it = it->mLinkRoomController.mNext) {
        if (it->GetRoomResourceId() == room) {
          return it;
        }
      }
    }
    area = mgr.AreaManager()->LoadedAreaByAssetId(area->GetParentAssetId());
  }
  return nullptr;
}

COMPONENT_CONSTRUCT(CRoomPreloaderGOC)
COMPONENT_SIZE(CRoomPreloaderGOC)

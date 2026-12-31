#include "MetroidPrime/Components/CPlayerRoomTeleporterGOC.hpp"

#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSpawnPointGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerRoomTeleporter.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Arrived = {0x2a492646};
static const NScriptMsg::EScriptLink skSL_SpawnPoint = {0xcb245d7e};
static const CObjectId skNoRoom = CObjectId::Invalid();
static const CGuid skNoObject = CGuid::skInvalidGuidBase;
static const EGOComponentType skPlayerRoomTeleporter = EGOComponentType(0x7fae7590);

COMPONENT_CASTS_SOURCE(CPlayerRoomTeleporterGOC, 0x7fae7590)

CPlayerRoomTeleporterGOC::CPlayerRoomTeleporterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPlayerRoomTeleporterGOC::Think)
, mState(kTS_None)
, mTime(0.f)
, mRoomToUnload(skNoRoom) {}

CPlayerRoomTeleporterGOC::~CPlayerRoomTeleporterGOC() {}

COMPONENT_TYPE_SOURCE(CPlayerRoomTeleporterGOC, 0x7fae7590)

COMPONENT_INTERFACE_SOURCE(CPlayerRoomTeleporterGOC, 0x7fae7590)

void CPlayerRoomTeleporterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xb052dbde:
    OnAction_Teleport(mgr, msg);
    break;
  }
}

void CPlayerRoomTeleporterGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CPlayerRoomTeleporterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CPlayerRoomTeleporterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && mState != kTS_None);
}

void CPlayerRoomTeleporterGOC::SetTeleporterState(ETeleporterState state) {
  mState = state;
  mThinkSlot.SetActive(state != kTS_None);
  mTime = 0.f;
}

void CPlayerRoomTeleporterGOC::OnAction_Teleport(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() || mState != kTS_None || !IsDestinationValid(mgr)) {
    return;
  }
  BeginLoadingDestination(mgr);
  CGameAreaManager& areas = *mgr.AreaManager();
  const CObjectId& destination = Properties< SLdrPlayerRoomTeleporter >().x8_;
  const CGameArea* const area = EntityGOC()->GetArea();
  const CObjectId& parentId = area->GetParentAssetId();
  const CGameArea* const parent = areas.GetLoadedAreaByAssetId(parentId).get();
  if (gpAreaPakManager->IsRoomImmediateDescendantOf(destination, parentId)) {
    if (IsDestinationLoaded(mgr)) {
      SetTeleporterState(AsReal(Properties< SLdrPlayerRoomTeleporter >().x28_) > 0.f ? kTS_Waiting : kTS_Teleporting);
    } else {
      SetTeleporterState(kTS_Loading);
    }
    return;
  }
  CGameAreaManager::TRoomTypes types;
  bool changesArea = true;
  for (const CGameArea* above = area->GetParentArea(mgr); above != nullptr; above = above->GetParentArea(mgr)) {
    if (gpAreaPakManager->IsRoomDescendantOf(destination, above->GetAssetId())) {
      changesArea = !gpAreaPakManager->IsRoomImmediateDescendantOf(destination, above->GetAssetId());
      break;
    }
    types.Set(above->GetRoomType(), true);
  }
  const bool notInArea = int(parent->GetRoomType()) != 2;
  rstl::growable_reserved_vector< CObjectId, 4 > except;
  except.push_back(destination);
  if (changesArea && notInArea) {
    areas.SetCurrentArea(mgr, areas.GetLoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()))->GetId());
  } else {
    except.push_back(area->GetAssetId());
    mRoomToUnload = area->GetAssetId();
  }
  areas.BeginUnloadAreasByType(types, except, CGameAreaManager::kIP_No);
  SetTeleporterState(kTS_Loading);
}

void CPlayerRoomTeleporterGOC::Think(CStateManager& mgr, float dt) {
  if (mState == kTS_None) {
    mThinkSlot.SetActive(false);
    return;
  }
  mTime += dt;
  switch (mState) {
  case kTS_Loading:
    if (!IsDestinationLoaded(mgr)) {
      return;
    }
    mState = kTS_Waiting;
    [[fallthrough]];
  case kTS_Waiting:
    if (mTime < AsReal(Properties< SLdrPlayerRoomTeleporter >().x28_)) {
      return;
    }
    SetTeleporterState(kTS_Teleporting);
    [[fallthrough]];
  case kTS_Teleporting:
    if (CPlayerRoomTeleporterGOC* const destination = DestinationTeleporter(mgr)) {
      destination->SpawnPlayer(mgr);
      if (mRoomToUnload != skNoRoom) {
        CGameAreaManager& areas = *mgr.AreaManager();
        const CGameArea* const area = areas.GetLoadedAreaByAssetId(mRoomToUnload).get();
        if (area != nullptr) {
          areas.BeginAreaUnload(area->GetId());
        }
        mRoomToUnload = skNoRoom;
      }
    }
    SetTeleporterState(kTS_None);
    break;
  case kTS_Arrived:
    if (!(mTime < AsReal(Properties< SLdrPlayerRoomTeleporter >().x2c_))) {
      QueueScriptMsgs(skSE_Arrived, mgr);
      SetTeleporterState(kTS_None);
    }
    break;
  default:
    break;
  }
}

void CPlayerRoomTeleporterGOC::SpawnPlayer(CStateManager& mgr) {
  if (CSpawnPointGOC* const point = CSpawnPointGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_SpawnPoint)))) {
    point->SetupSpawn(mgr, NSpawnPointGOC::ESpawnType(1));
  }
  mgr.AreaManager()->SetCurrentArea(mgr, EntityGOC()->GetArea()->GetId());
  SetTeleporterState(kTS_Arrived);
}

bool CPlayerRoomTeleporterGOC::IsDestinationLoaded(const CStateManager& mgr) const {
  return mgr.AreaManager()->GetLoadedAreaByAssetId(Properties< SLdrPlayerRoomTeleporter >().x8_).get() != nullptr;
}

bool CPlayerRoomTeleporterGOC::IsDestinationValid(const CStateManager& mgr) const {
  const SLdrPlayerRoomTeleporter& properties = Properties< SLdrPlayerRoomTeleporter >();
  if (properties.x8_ == skNoRoom || properties.x18_ == skNoObject ||
      !gpAreaPakManager->HasValidWorldPakResourceId(properties.x8_)) {
    return false;
  }
  if (IsDestinationLoaded(mgr) && GetDestinationTeleporter(mgr) == nullptr) {
    return false;
  }
  return true;
}

const CPlayerRoomTeleporterGOC* CPlayerRoomTeleporterGOC::GetDestinationTeleporter(const CStateManager& mgr) const {
  const SLdrPlayerRoomTeleporter& properties = Properties< SLdrPlayerRoomTeleporter >();
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetLoadedAreaByAssetId(properties.x8_);
  if (area.get() != nullptr) {
    const CStateManagerObject& objects = mgr.GetObjectManager();
    if (const CEntityGOC* const entity =
            CEntityGOC::CastToConstPtr(objects.GetComponentById(objects.GetUniqueIdForEditorId(properties.x18_)))) {
      const CGameObjectComponent* const component =
          objects.GetComponentById(entity->GetFirstComponentByComponentType(skPlayerRoomTeleporter));
      if (component != nullptr && component->GetComponentType() == skPlayerRoomTeleporter) {
        return static_cast< const CPlayerRoomTeleporterGOC* >(component);
      }
    }
  }
  return nullptr;
}

CPlayerRoomTeleporterGOC* CPlayerRoomTeleporterGOC::DestinationTeleporter(const CStateManager& mgr) {
  return const_cast< CPlayerRoomTeleporterGOC* >(GetDestinationTeleporter(mgr));
}

void CPlayerRoomTeleporterGOC::BeginLoadingDestination(CStateManager& mgr) const {
  mgr.AreaManager()->BeginAreaLoad(Properties< SLdrPlayerRoomTeleporter >().x8_, kALT_Load);
}

COMPONENT_CONSTRUCT(CPlayerRoomTeleporterGOC)
COMPONENT_SIZE(CPlayerRoomTeleporterGOC)

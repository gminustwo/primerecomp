#include "MetroidPrime/Components/CSpawnPointGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpawnActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpawnPoint.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_Spawn = {0x07d8a5ec};
static const NScriptMsg::EScriptAction skSA_ActivateGameObject = {'ACTV'};
static const NScriptMsg::EScriptEvent skSE_RespawnedFromDeath = {0x04520b84};
static const NScriptMsg::EScriptEvent skSE_SpawnedOnLoad = {0xf58525f2};
static const NScriptMsg::EScriptEvent skSE_Spawned = {0xb4247647};
static const NScriptMsg::EScriptLink skSL_LookAtPoint = {0x114dd019};

COMPONENT_CASTS_SOURCE(CSpawnPointGOC, 0xea30e0b1)

COMPONENT_TYPE_SOURCE(CSpawnPointGOC, 0xea30e0b1)

COMPONENT_INTERFACE_SOURCE(CSpawnPointGOC, 0xea30e0b1)

void CSpawnPointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x6702608:
    OnAction_SetAsRespawnPoint(mgr, msg);
    break;
  case 0x7d8a5ec:
    OnAction_Spawn(mgr, msg, PayloadOf< SLdrSpawnActionPayload >(msg));
    break;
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
  case 0xd71b88c6:
    OnAction_SetAsDeathFallSpawnPoint(mgr, msg);
    break;
  }
}

void CSpawnPointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSpawnPointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CSpawnPointGOC::CSpawnPointGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBehavior(ISpawnPointBehavior::BuildFromScriptData(
      InterfaceOf< SLdrISpawnPointBehavior >(Properties< SLdrSpawnPoint >().x8_))) {}

CSpawnPointGOC::~CSpawnPointGOC() {}

void CSpawnPointGOC::OnAction_Spawn(CStateManager& mgr, const CScriptMsg& msg, const SLdrSpawnActionPayload& payload) {
  if (IsReallyActive()) {
    SetupSpawn(mgr, reinterpret_cast< const NSpawnPointGOC::ESpawnType& >(payload.mSpawnType));
  }
}

void CSpawnPointGOC::OnAction_SetAsRespawnPoint(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.GameData()->SetPlayerRespawnPoint(*this);
  }
}

void CSpawnPointGOC::OnAction_SetAsDeathFallSpawnPoint(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.GameData()->SetPlayerDeathFallSpawnPoint(*this);
  }
}

NScriptMsg::EScriptAction CSpawnPointGOC::GetSpawnAction() { return skSA_Spawn; }

NScriptMsg::EScriptEvent CSpawnPointGOC::GetRespawnedFromDeathEvent() { return skSE_RespawnedFromDeath; }

void CSpawnPointGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
      TFunctorR< void, CStateManager& >(static_cast< CGameObjectComponent* >(this), &CGameObjectComponent::AreaLoadedCallback));
}

void CSpawnPointGOC::AreaLoadedCallback(CStateManager& mgr) {
  if (!IsReallyActive() || mgr.GameData()->IsInSpawnSequence()) {
    return;
  }
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  if (player != nullptr && Properties< SLdrSpawnPoint >().x19_ && !player->IsReallyActive()) {
    SetupSpawn(mgr, NSpawnPointGOC::kST_Respawn);
    QueueScriptMsgs(skSE_SpawnedOnLoad, mgr);
  }
}

void CSpawnPointGOC::SetupSpawn(CStateManager& mgr, const NSpawnPointGOC::ESpawnType& spawnType) {
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  if (player != nullptr && !player->IsReallyActive()) {
    QueueScriptMsg(CScriptMsg::Create(skSA_ActivateGameObject, GetUniqueId(), player->GetUniqueId(),
                                      rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
  }
  if (mgr.GameData()->GetRespawnPoint().mId == kInvalidEditorId) {
    mgr.GameData()->SetPlayerRespawnPoint(*this);
  }
  if (mgr.GameData()->GetDeathFallSpawnPoint().mId == kInvalidEditorId) {
    mgr.GameData()->SetPlayerDeathFallSpawnPoint(*this);
  }
  mgr.GameData()->ClearPlayerDeathFallOverrideSpawnPoint();
  EntityGOC()->GetArea()->ConnectOneTimePumpScriptMsgsCallback(
      TFunctorR< void, CStateManager& >(this, spawnType == NSpawnPointGOC::kST_Respawn ? &CSpawnPointGOC::DoRespawn : &CSpawnPointGOC::DoTeleportSpawn));
  if (mBehavior.get() != nullptr) {
    mBehavior->PrepareSpawn(mgr, *this, spawnType);
  }
}

rstl::single_ptr< ISlot > CSpawnPointGOC::ConnectToOnSpawnSignal(const TFunctorR< void, CStateManager& >& callback) { return mOnSpawn.Connect(callback); }

TUniqueId CSpawnPointGOC::GetLookAtPointEntityId(const CStateManager& mgr) const { return FindLinkedObject(mgr.GetObjectManager(), skSL_LookAtPoint); }

void CSpawnPointGOC::DoRespawn(CStateManager& mgr) { DoSpawn(mgr, NSpawnPointGOC::kST_Respawn); }

void CSpawnPointGOC::DoTeleportSpawn(CStateManager& mgr) { DoSpawn(mgr, NSpawnPointGOC::kST_Teleport); }

void CSpawnPointGOC::DoSpawn(CStateManager& mgr, const NSpawnPointGOC::ESpawnType& spawnType) {
  if (mBehavior.get() != nullptr) {
    mBehavior->Spawn(mgr, *this, spawnType);
  }
  EntityGOC()->GetArea()->ConnectOneTimePumpScriptMsgsCallback(
      TFunctorR< void, CStateManager& >(this, &CSpawnPointGOC::PostSpawn));
}

void CSpawnPointGOC::PostSpawn(CStateManager& mgr) {
  if (Properties< SLdrSpawnPoint >().x18_) {
    CCameraManager* const cameras = mgr.DisplayManager()->CameraManager();
    if (!cameras->IsInCinematicCamera()) {
      cameras->ResetForRespawn(mgr);
    }
  }
  QueueScriptMsgs(skSE_Spawned, mgr);
  mOnSpawn.Send(mgr);
}

COMPONENT_CONSTRUCT(CSpawnPointGOC)
COMPONENT_SIZE(CSpawnPointGOC)

#include "MetroidPrime/Components/CCheckpointGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCheckpoint.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skRespawned = {0x6049d7cc};
static const NScriptMsg::EScriptEvent skPrepare = {0xb4861725};
static const NScriptMsg::EScriptLink skPlayerPath = {0x15812187};

COMPONENT_CASTS_SOURCE(CCheckpointGOC, 0x660fc7c1)

COMPONENT_TYPE_SOURCE(CCheckpointGOC, 0x660fc7c1)

COMPONENT_INTERFACE_SOURCE(CCheckpointGOC, 0x660fc7c1)

void CCheckpointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7f739824:
    OnAction_SetAsCheckpoint(mgr, msg);
    break;
  }
}

void CCheckpointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

// The game also looks for an invalid id among those in the properties, and does nothing with the answer.
CCheckpointGOC::CCheckpointGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(*this, &CCheckpointGOC::Think) {
  const TSLdrVector< CGuid >& ids = Properties< SLdrCheckpoint >().x8_;
  rstl::find(ids.begin(), ids.end(), CGuid::skInvalidGuidBase);
}

CCheckpointGOC::~CCheckpointGOC() {}

void CCheckpointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameData()->ClearCheckpointId(GetUniqueId());
  if (mThinkSlot.GetSignal() != nullptr) {
    if (mThinkSlot.IsActive()) {
      mgr.GameData()->RemovePlayerRespawnBreak();
    }
    mThinkSlot.Disconnect();
  }
}

void CCheckpointGOC::OnAction_SetAsCheckpoint(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() &&
      mgr.GameData()->SetCurrentCheckpointId(GetUniqueId(), Properties< SLdrCheckpoint >().x30_)) {
    mgr.GameState().PlayerState().CommitInventory(NPlayerState::kPL_Checkpoint);
  }
}

void CCheckpointGOC::Think(CStateManager& mgr, float dt) {
  CStateManagerGameData* const data = mgr.GameData();
  if (data->GetCurrentCheckpointId() == GetUniqueId()) {
    const CEntityGOC* const player = data->GetPlayer();
    if (player != nullptr && __builtin_fabsf(EntityGOC()->Placement().mTranslation.GetX() -
                                         player->Placement().mTranslation.GetX()) <= Properties< SLdrCheckpoint >().x34_) {
      return;
    }
    data->RemovePlayerRespawnBreak();
  }
  mThinkSlot.SetActive(false);
}

void CCheckpointGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CCheckpointGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrCheckpoint >().x39_ && IsReallyActive()) {
    mgr.GameData()->SetCurrentCheckpointId(GetUniqueId(), Properties< SLdrCheckpoint >().x30_);
  }
}

void CCheckpointGOC::SendPrepareMsg(CStateManager& mgr) { QueueScriptMsgs(skPrepare, mgr); }

void CCheckpointGOC::SpawnPlayer(CStateManager& mgr) {
  mgr.GameState().PlayerState().RestoreInventory(NPlayerState::kPL_Checkpoint);
  EntityGOC()->GetArea()->ConnectOneTimePumpScriptMsgsCallback(
      CGameArea::TManagerCallback(this, &CCheckpointGOC::FinishRespawn));
}

void CCheckpointGOC::FinishRespawn(CStateManager& mgr) {
  mgr.DisplayManager()->Reset(mgr);
  QueueScriptMsgs(skRespawned, mgr);
  mgr.GameData()->AddPlayerRespawnBreak();
  mThinkSlot.SetActive(true);
}

CTransform4f CCheckpointGOC::GetRespawnTransform(CStateManager& mgr) const {
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  if (Properties< SLdrCheckpoint >().x3a_) {
    xf = xf * CTransform4f::RotateY(CRelAngle::FromRadians(3.1415927f));
  }
  return xf;
}

TUniqueId CCheckpointGOC::GetPlayerPathId(const CStateManager& mgr) const {
  return FindLinkedComponent(mgr.GetObjectManager(), skPlayerPath, EComponentInterfaceType(0xf0240d23));
}

COMPONENT_CONSTRUCT(CCheckpointGOC)
COMPONENT_SIZE(CCheckpointGOC)

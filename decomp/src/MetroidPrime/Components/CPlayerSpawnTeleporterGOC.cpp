#define MPR_GUID_TEXT
#include "MetroidPrime/Components/CPlayerSpawnTeleporterGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CPlayerRespawnGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerSpawnTeleporter.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_TeleporterReached = {0x3040ed88};
static const NScriptMsg::EScriptLink skSL_SpawnPoint = {0xc76db5fe};

COMPONENT_CASTS_SOURCE(CPlayerSpawnTeleporterGOC, 0x916f072f)

CPlayerSpawnTeleporterGOC::~CPlayerSpawnTeleporterGOC() {}

COMPONENT_TYPE_SOURCE(CPlayerSpawnTeleporterGOC, 0x916f072f)

COMPONENT_INTERFACE_SOURCE(CPlayerSpawnTeleporterGOC, 0x916f072f)

void CPlayerSpawnTeleporterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x942f882f:
    OnAction_Teleport(mgr, msg);
    break;
  }
}

void CPlayerSpawnTeleporterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlayerSpawnTeleporterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CPlayerSpawnTeleporterGOC::CPlayerSpawnTeleporterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {
  mSpawnPoint = CGuid::FromString(Properties< SLdrPlayerSpawnTeleporter >().x18_);
}

void CPlayerSpawnTeleporterGOC::OnAction_Teleport(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const SLdrPlayerSpawnTeleporter& data = Properties< SLdrPlayerSpawnTeleporter >();
    mgr.GameData()->GetPlayerRespawnGOC(mgr)->BeginRoomTeleport(mgr, data.x8_, mSpawnPoint, data.x30_,
                                                                data.x34_, data.x38_, data.x39_);
  }
}

NScriptMsg::EScriptLink CPlayerSpawnTeleporterGOC::GetSpawnPointLink() {
  return skSL_SpawnPoint;
}

void CPlayerSpawnTeleporterGOC::QueueTeleporterReachedMsg(CStateManager& mgr) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_TeleporterReached, mgr);
  }
}

COMPONENT_CONSTRUCT(CPlayerSpawnTeleporterGOC)
COMPONENT_SIZE(CPlayerSpawnTeleporterGOC)

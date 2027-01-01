#include "MetroidPrime/Components/CPlayerSpawnPoint_InputMacroRelayGOC.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Teleport = {0x5fbe1fa3};
static const NScriptMsg::EScriptEvent skSE_StartPlayback = {0xb68f1078};
static const NScriptMsg::EScriptEvent skSE_StartRecording = {0x36917d04};

COMPONENT_CASTS_SOURCE(CPlayerSpawnPoint_InputMacroRelayGOC, 0xce2470cb)

CPlayerSpawnPoint_InputMacroRelayGOC::CPlayerSpawnPoint_InputMacroRelayGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CPlayerSpawnPoint_InputMacroRelayGOC::~CPlayerSpawnPoint_InputMacroRelayGOC() {}

COMPONENT_TYPE_SOURCE(CPlayerSpawnPoint_InputMacroRelayGOC, 0xce2470cb)

COMPONENT_INTERFACE_SOURCE(CPlayerSpawnPoint_InputMacroRelayGOC, 0xce2470cb)

void CPlayerSpawnPoint_InputMacroRelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x68deb54b:
    OnAction_TeleportAndStartPlayback(mgr, msg);
    break;
  case 0x88cda411:
    OnAction_TeleportAndStartRecording(mgr, msg);
    break;
  }
}

void CPlayerSpawnPoint_InputMacroRelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlayerSpawnPoint_InputMacroRelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlayerSpawnPoint_InputMacroRelayGOC::OnAction_TeleportAndStartPlayback(CStateManager& mgr,
                                                                             const CScriptMsg& msg) {
  QueueScriptMsgs(skSE_Teleport, mgr);
  QueueScriptMsgs(skSE_StartPlayback, mgr);
}

void CPlayerSpawnPoint_InputMacroRelayGOC::OnAction_TeleportAndStartRecording(CStateManager& mgr,
                                                                              const CScriptMsg& msg) {
  QueueScriptMsgs(skSE_Teleport, mgr);
  QueueScriptMsgs(skSE_StartRecording, mgr);
}

COMPONENT_CONSTRUCT(CPlayerSpawnPoint_InputMacroRelayGOC)
COMPONENT_SIZE(CPlayerSpawnPoint_InputMacroRelayGOC)

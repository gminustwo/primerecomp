#include "MetroidPrime/Components/CEnvironmentVarSenderGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvironmentVarSender.hpp"

COMPONENT_CASTS_SOURCE(CEnvironmentVarSenderGOC, 0xc26abe1a)

CEnvironmentVarSenderGOC::CEnvironmentVarSenderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CEnvironmentVarSenderGOC::~CEnvironmentVarSenderGOC() {}

COMPONENT_TYPE_SOURCE(CEnvironmentVarSenderGOC, 0xc26abe1a)

COMPONENT_INTERFACE_SOURCE(CEnvironmentVarSenderGOC, 0xc26abe1a)

void CEnvironmentVarSenderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6ec68267:
    OnAction_Ping(mgr, msg);
    break;
  }
}

void CEnvironmentVarSenderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CEnvironmentVarSenderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CEnvironmentVarSenderGOC::OnAction_Ping(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->PingEnvironmentVar(mgr, Properties< SLdrEnvironmentVarSender >().x8_, msg.GetOriginator());
  }
}

COMPONENT_CONSTRUCT(CEnvironmentVarSenderGOC)
COMPONENT_SIZE(CEnvironmentVarSenderGOC)

#include "MetroidPrime/Components/CBroadcastGlobalGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBroadcastGlobal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"

COMPONENT_CASTS_SOURCE(CBroadcastGlobalGOC, 0xa482e214)

CBroadcastGlobalGOC::CBroadcastGlobalGOC(SGOComponentInfo& info) : IBroadcasterGOC(info) {}

CBroadcastGlobalGOC::~CBroadcastGlobalGOC() {}

COMPONENT_TYPE_SOURCE(CBroadcastGlobalGOC, 0xa482e214)

void CBroadcastGlobalGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x93e048cb:
    OnAction_BroadcastValue(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xbd293690:
    OnAction_BroadcastDeprecated(mgr, msg);
    break;
  }
}

void CBroadcastGlobalGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CBroadcastGlobalGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CBroadcastGlobalGOC::OnAction_BroadcastDeprecated(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->PingDataEnum(mgr, Properties< SLdrBroadcastGlobal >().x8_, msg.GetOriginator());
  }
}

void CBroadcastGlobalGOC::OnAction_BroadcastValue(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && payload.mValue.IsValid()) {
    EntityGOC()->GetArea()->PingDataEnum(mgr, payload.mValue, msg.GetOriginator());
  }
}

NGeneration::EResetResult CBroadcastGlobalGOC::ResetForGeneration(CStateManager& mgr,
                                                                  const NGeneration::SGenerateOptions& options) {
  return NGeneration::EResetResult(0);
}

COMPONENT_CONSTRUCT(CBroadcastGlobalGOC)
COMPONENT_SIZE(CBroadcastGlobalGOC)

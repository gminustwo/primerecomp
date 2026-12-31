#include "MetroidPrime/Components/CIntToRealMapGOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntToRealMap.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

static const NScriptMsg::EScriptEvent skSE_RealOutput = {0x927aa20e}; // the name is a guess

COMPONENT_CASTS_SOURCE(CIntToRealMapGOC, 0x8c9b8856)

CIntToRealMapGOC::CIntToRealMapGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CIntToRealMapGOC::~CIntToRealMapGOC() {}

COMPONENT_TYPE_SOURCE(CIntToRealMapGOC, 0x8c9b8856)

COMPONENT_INTERFACE_SOURCE(CIntToRealMapGOC, 0x8c9b8856)

void CIntToRealMapGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xb39637e5:
    OnAction_IntInput(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  }
}

void CIntToRealMapGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CIntToRealMapGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CIntToRealMapGOC::OnAction_IntInput(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    SLdrRealActionPayload* const output = NEW SLdrRealActionPayload();
    output->mValue = Properties< SLdrIntToRealMap >().mSpline.EvaluateAt(float(int(payload.x8_)), nullptr);
    QueueScriptMsgs(skSE_RealOutput, mgr, msg.GetOriginator(), AsPayload(output));
  }
}

COMPONENT_CONSTRUCT(CIntToRealMapGOC)
COMPONENT_SIZE(CIntToRealMapGOC)

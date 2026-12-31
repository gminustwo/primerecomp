#include "MetroidPrime/Components/CRealToRealMapGOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealToRealMap.hpp"
#include "rstl/ncrc_ptr.hpp"

static const NScriptMsg::EScriptEvent skSE_RealOutput = {0xc024bf06}; // the name is a guess

COMPONENT_CASTS_SOURCE(CRealToRealMapGOC, 0xecffb88f)

CRealToRealMapGOC::CRealToRealMapGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CRealToRealMapGOC::~CRealToRealMapGOC() {}

COMPONENT_TYPE_SOURCE(CRealToRealMapGOC, 0xecffb88f)

COMPONENT_INTERFACE_SOURCE(CRealToRealMapGOC, 0xecffb88f)

void CRealToRealMapGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xa5147ef6:
    OnAction_RealInput(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

void CRealToRealMapGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRealToRealMapGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CRealToRealMapGOC::OnAction_RealInput(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    const rstl::ncrc_ptr< SLdrRealActionPayload > output = rstl::make_ncrc_ptr< SLdrRealActionPayload >();
    output->mValue = Properties< SLdrRealToRealMap >().mSpline.EvaluateAt(payload.mValue, nullptr);
    QueueScriptMsgs(skSE_RealOutput, mgr, msg.GetOriginator(), AsPayload(output));
  }
}

COMPONENT_CONSTRUCT(CRealToRealMapGOC)
COMPONENT_SIZE(CRealToRealMapGOC)

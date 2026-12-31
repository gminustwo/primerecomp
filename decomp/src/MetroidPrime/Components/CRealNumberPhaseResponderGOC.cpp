#include "MetroidPrime/Components/CRealNumberPhaseResponderGOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealNumberPhaseResponder.hpp"
#include "rstl/ncrc_ptr.hpp"

static const NScriptMsg::EScriptEvent skSE_Value = {0xf7bbac81}; // the name is a guess

COMPONENT_CASTS_SOURCE(CRealNumberPhaseResponderGOC, 0x3713fd4f)

CRealNumberPhaseResponderGOC::CRealNumberPhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mExternallyDriven(false) {}

COMPONENT_TYPE_SOURCE(CRealNumberPhaseResponderGOC, 0x3713fd4f)

void CRealNumberPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CRealNumberPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRealNumberPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CRealNumberPhaseResponderGOC::~CRealNumberPhaseResponderGOC() {}

void CRealNumberPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                            const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    const rstl::ncrc_ptr< SLdrRealActionPayload > payload = rstl::make_ncrc_ptr< SLdrRealActionPayload >();
    payload->mValue = Properties< SLdrRealNumberPhaseResponder >().mSpline.EvaluateAt(phase, nullptr);
    QueueScriptMsgs(skSE_Value, mgr, originator, AsPayload(payload));
  }
}

void CRealNumberPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                       const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    mExternallyDriven = driven == kED_Yes;
  }
}

void CRealNumberPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  CRealNumberPhaseResponderGOC::SetPhase(mgr, 0.f, NScriptMsg::SOriginator(kInvalidUniqueId), CDataEnumValue::Invalid(),
                                         -1, tags);
}

COMPONENT_CONSTRUCT(CRealNumberPhaseResponderGOC)
COMPONENT_SIZE(CRealNumberPhaseResponderGOC)

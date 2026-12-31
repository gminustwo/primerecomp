#include "MetroidPrime/Components/CTimerSequencePhaseResponderGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTimerSequenceGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimerSequencePhaseResponder.hpp"

COMPONENT_CASTS_SOURCE(CTimerSequencePhaseResponderGOC, 0xa623afa1)

CTimerSequencePhaseResponderGOC::CTimerSequencePhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mTimerSequenceId(kInvalidUniqueId)
, mExternallyDriven(false) {}

COMPONENT_TYPE_SOURCE(CTimerSequencePhaseResponderGOC, 0xa623afa1)

void CTimerSequencePhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTimerSequencePhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CTimerSequencePhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CTimerSequencePhaseResponderGOC::~CTimerSequencePhaseResponderGOC() {}

void CTimerSequencePhaseResponderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTimerSequenceId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0x046fad23));
  if (mTimerSequenceId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CTimerSequencePhaseResponderGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                               const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive() && mExternallyDriven) {
    if (CTimerSequenceGOC* sequence =
            CTimerSequenceGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTimerSequenceId))) {
      sequence->SetTimeScale(Properties< SLdrTimerSequencePhaseResponder >().mSpline.EvaluateAt(phase, nullptr));
    }
  }
}

void CTimerSequencePhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                                                          const TTags& tags) {
  if (IsReallyActive()) {
    mExternallyDriven = driven != kED_No;
  }
}

void CTimerSequencePhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    if (CTimerSequenceGOC* sequence =
            CTimerSequenceGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTimerSequenceId))) {
      sequence->SetTimeScale(1.f);
    }
  }
}

const CTimerSequenceGOC* CTimerSequencePhaseResponderGOC::GetTimerSequence(const CStateManager& mgr) const {
  return CTimerSequenceGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTimerSequenceId));
}

COMPONENT_CONSTRUCT(CTimerSequencePhaseResponderGOC)
COMPONENT_SIZE(CTimerSequencePhaseResponderGOC)

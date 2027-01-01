#include "MetroidPrime/Components/CAnimationRateModifierGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/PlaybackRateHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimationRateModifier.hpp"

static const NScriptMsg::EScriptLink skTargets = {0x3fe18ba7}; // the name is a guess

COMPONENT_CASTS_SOURCE(CAnimationRateModifierGOC, 0x97947f1e)

CAnimationRateModifierGOC::CAnimationRateModifierGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mPhase(0.f) {}

COMPONENT_TYPE_SOURCE(CAnimationRateModifierGOC, 0x97947f1e)

void CAnimationRateModifierGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAnimationRateModifierGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimationRateModifierGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CAnimationRateModifierGOC::~CAnimationRateModifierGOC() {}

void CAnimationRateModifierGOC::UpdateAnimationRate(CStateManager& mgr, float phase) {
  if (HasLinkedObject(mgr.ObjectManager(), skTargets)) {
    const float slowest = SlowestPlaybackRate();
    const float rate =
        CMath::FastMax(slowest, Properties< SLdrAnimationRateModifier >().mSpline.EvaluateAt(phase, nullptr));
    SetPlaybackRateOfLinkedObjects(*this, mgr, skTargets, rate);
  }
}

void CAnimationRateModifierGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                         const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    mPhase = phase;
    UpdateAnimationRate(mgr, phase);
  }
}

void CAnimationRateModifierGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                    const CDataEnumValue& tag, int index, const TTags& tags) {}

void CAnimationRateModifierGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    CAnimationRateModifierGOC::SetPhase(mgr, 0.f, NScriptMsg::SOriginator(kInvalidUniqueId),
                                        CDataEnumValue::Invalid(), -1, tags);
  }
}

COMPONENT_CONSTRUCT(CAnimationRateModifierGOC)
COMPONENT_SIZE(CAnimationRateModifierGOC)

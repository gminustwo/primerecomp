#include "MetroidPrime/Components/CScriptedMotionPhaseResponderGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CScriptedMotionGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_Normalized.hpp"

COMPONENT_CASTS_SOURCE(CScriptedMotionPhaseResponderGOC, 0x50b4f3d7)

CScriptedMotionPhaseResponderGOC::CScriptedMotionPhaseResponderGOC(SGOComponentInfo& info) : IPhaseResponderGOC(info) {}

COMPONENT_TYPE_SOURCE(CScriptedMotionPhaseResponderGOC, 0x50b4f3d7)

void CScriptedMotionPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CScriptedMotionPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CScriptedMotionPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CScriptedMotionPhaseResponderGOC::~CScriptedMotionPhaseResponderGOC() {}

// Without a tag the whole motion, otherwise the track or control of that name.
void CScriptedMotionPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase,
                                                const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                                                int index, const TTags& tags) {
  if (CScriptedMotionGOC* motion = ScriptedMotionGOC(mgr)) {
    if (tag == CDataEnumValue::Invalid()) {
      motion->OverallSetTime(mgr, motion->GetAbsoluteDuration() * phase);
    } else {
      SLdrScriptedMotionTimestamp_Normalized time;
      time.mFraction = phase;
      motion->TrackSetTime(mgr, tag, time);
      motion->ControlSetTime(mgr, tag, time);
    }
  }
}

CScriptedMotionGOC* CScriptedMotionPhaseResponderGOC::ScriptedMotionGOC(CStateManager& mgr) {
  const TUniqueId id = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xf78649c8));
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  return static_cast< CScriptedMotionGOC* >(mgr.ObjectManager().ComponentById(id));
}

void CScriptedMotionPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                           const CDataEnumValue& tag, int index, const TTags& tags) {
  if (CScriptedMotionGOC* motion = ScriptedMotionGOC(mgr)) {
    if (tag == CDataEnumValue::Invalid()) {
      motion->OverallStart(mgr, NScriptedMotion::kDT_Parent);
    } else {
      NScriptedMotion::SActionResult result = {false, false};
      if (driven == kED_Yes) {
        result = motion->TrackStart(mgr, tag, NScriptedMotion::kDT_Parent) || result;
        result = motion->ControlStart(mgr, tag, NScriptedMotion::kDT_Parent) || result;
      } else {
        result = motion->TrackStop(mgr, tag, NScriptedMotion::kDT_Parent) || result;
        result = motion->ControlStop(mgr, tag, NScriptedMotion::kDT_Parent) || result;
      }
    }
  }
}

void CScriptedMotionPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (CScriptedMotionGOC* motion = ScriptedMotionGOC(mgr)) {
    if (tag == CDataEnumValue::Invalid()) {
      motion->OverallReset(mgr);
    } else {
      motion->TrackReset(mgr, tag);
      motion->ControlReset(mgr, tag);
    }
  }
}

COMPONENT_CONSTRUCT(CScriptedMotionPhaseResponderGOC)
COMPONENT_SIZE(CScriptedMotionPhaseResponderGOC)

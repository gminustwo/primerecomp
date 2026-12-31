#include "MetroidPrime/Components/CSplineMotionPhaseResponderGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSplineMotionLink = {0xc7e99429};

COMPONENT_CASTS_SOURCE(CSplineMotionPhaseResponderGOC, 0xc6c04116)

CSplineMotionPhaseResponderGOC::CSplineMotionPhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mSplineMotionId(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CSplineMotionPhaseResponderGOC, 0xc6c04116)

void CSplineMotionPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CSplineMotionPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSplineMotionPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CSplineMotionPhaseResponderGOC::~CSplineMotionPhaseResponderGOC() {}

void CSplineMotionPhaseResponderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mSplineMotionId =
      FindLinkedComponent(mgr.GetObjectManager(), skSplineMotionLink, EComponentInterfaceType(0x2c4f2d31));
}

void CSplineMotionPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                              const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    if (CSplineMotionGOC* motion =
            CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSplineMotionId))) {
      motion->SetPhase(mgr, phase);
    }
  }
}

void CSplineMotionPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                                                         const TTags& tags) {
  if (IsReallyActive()) {
    if (CSplineMotionGOC* motion =
            CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSplineMotionId))) {
      motion->SetExternallyDriven(mgr, driven);
    }
  }
}

void CSplineMotionPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    if (CSplineMotionGOC* motion =
            CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSplineMotionId))) {
      motion->ResetPhase(mgr);
    }
  }
}

NGeneration::EResetResult CSplineMotionPhaseResponderGOC::ResetForGeneration(CStateManager& mgr,
                                                                             const NGeneration::SGenerateOptions& options) {
  return NGeneration::EResetResult(0);
}

COMPONENT_CONSTRUCT(CSplineMotionPhaseResponderGOC)
COMPONENT_SIZE(CSplineMotionPhaseResponderGOC)

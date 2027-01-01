#include "MetroidPrime/Components/CTimerAnimationGridParamProviderGOC.hpp"

#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skTimerLink = {0x11671184};

COMPONENT_CASTS_SOURCE(CTimerAnimationGridParamProviderGOC, 0x18b96d29)

CTimerAnimationGridParamProviderGOC::CTimerAnimationGridParamProviderGOC(SGOComponentInfo& info)
: IAnimationGridParamProviderGOC(info)
, mTimerId(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CTimerAnimationGridParamProviderGOC, 0x18b96d29)

void CTimerAnimationGridParamProviderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTimerAnimationGridParamProviderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CTimerAnimationGridParamProviderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CTimerAnimationGridParamProviderGOC::~CTimerAnimationGridParamProviderGOC() {}

void CTimerAnimationGridParamProviderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTimerId = FindLinkedObject(mgr.GetObjectManager(), skTimerLink);
}

void CTimerAnimationGridParamProviderGOC::UpdateAnimationGridParameters(CStateManager& mgr, float dt, CVector2f& parameters) {
  CGameObjectComponent* component = mgr.ObjectManager().ComponentById(mTimerId);
  if (component != nullptr && component->GetInterfaceType() == EComponentInterfaceType(0x862d63f4)) {
    parameters.SetX(static_cast< ITimerGOC* >(component)->GetTimePercentage());
  }
}

COMPONENT_CONSTRUCT(CTimerAnimationGridParamProviderGOC)
COMPONENT_SIZE(CTimerAnimationGridParamProviderGOC)

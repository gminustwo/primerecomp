#include "MetroidPrime/Components/CBlackboardRealNumberGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRealNumberGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBlackboardRealNumber.hpp"

static const NScriptMsg::EScriptLink skRealNumber = {0x29752530}; // the name is a guess

COMPONENT_CASTS_SOURCE(CBlackboardRealNumberGOC, 0x13d0f71d)

CBlackboardRealNumberGOC::CBlackboardRealNumberGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CBlackboardRealNumberGOC::BeforeThink) {}

CBlackboardRealNumberGOC::~CBlackboardRealNumberGOC() {}

COMPONENT_TYPE_SOURCE(CBlackboardRealNumberGOC, 0x13d0f71d)

COMPONENT_INTERFACE_SOURCE(CBlackboardRealNumberGOC, 0x13d0f71d)

void CBlackboardRealNumberGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CBlackboardRealNumberGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CBlackboardRealNumberGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CBlackboardRealNumberGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
}

void CBlackboardRealNumberGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(active);
  if (active) {
    TryQueryAndSetValue(mgr);
  }
}

void CBlackboardRealNumberGOC::BeforeThink(CStateManager& mgr, float dt) {
  TryQueryAndSetValue(mgr);
}

bool CBlackboardRealNumberGOC::TryQueryAndSetValue(CStateManager& mgr) {
  const NBlackboard::SBlackboardContainer& blackboards = mgr.GetGameInstanceState()->GetBlackboards();
  const SLdrBlackboardRealNumber& properties = Properties< SLdrBlackboardRealNumber >();
  return TrySetValue(mgr, blackboards.mRealNumbers.GetValue(properties.x8_, AsReal(properties.xc_)));
}

bool CBlackboardRealNumberGOC::TrySetValue(CStateManager& mgr, float value) {
  CRealNumberGOC* const number = CRealNumberGOC::CastToPtr(mgr.ObjectManager().ComponentById(
      FindOneLinkedComponent(mgr.GetObjectManager(), skRealNumber, EComponentInterfaceType(0xd855b36e))));
  if (number != nullptr) {
    return number->SetValue(mgr, value);
  }
  return false;
}

COMPONENT_CONSTRUCT(CBlackboardRealNumberGOC)
COMPONENT_SIZE(CBlackboardRealNumberGOC)

#include "MetroidPrime/Components/CBlackboardBooleanGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CBooleanGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBlackboardBoolean.hpp"

static const NScriptMsg::EScriptLink skBoolean = {0x76155ee5}; // the name is a guess

COMPONENT_CASTS_SOURCE(CBlackboardBooleanGOC, 0xa41fc3a9)

CBlackboardBooleanGOC::CBlackboardBooleanGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CBlackboardBooleanGOC::BeforeThink) {}

CBlackboardBooleanGOC::~CBlackboardBooleanGOC() {}

COMPONENT_TYPE_SOURCE(CBlackboardBooleanGOC, 0xa41fc3a9)

COMPONENT_INTERFACE_SOURCE(CBlackboardBooleanGOC, 0xa41fc3a9)

void CBlackboardBooleanGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CBlackboardBooleanGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CBlackboardBooleanGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CBlackboardBooleanGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
}

void CBlackboardBooleanGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(active);
  if (active) {
    TryQueryAndSetValue(mgr);
  }
}

void CBlackboardBooleanGOC::BeforeThink(CStateManager& mgr, float dt) {
  TryQueryAndSetValue(mgr);
}

bool CBlackboardBooleanGOC::TryQueryAndSetValue(CStateManager& mgr) {
  const NBlackboard::SBlackboardContainer& blackboards = mgr.GetGameInstanceState()->GetBlackboards();
  const SLdrBlackboardBoolean& properties = Properties< SLdrBlackboardBoolean >();
  return TrySetValue(mgr, blackboards.mBooleans.GetValue(properties.x8_, properties.xc_));
}

bool CBlackboardBooleanGOC::TrySetValue(CStateManager& mgr, bool value) {
  CBooleanGOC* const boolean = CBooleanGOC::CastToPtr(mgr.ObjectManager().ComponentById(
      FindOneLinkedComponent(mgr.GetObjectManager(), skBoolean, EComponentInterfaceType(0x5dd288e))));
  if (boolean != nullptr) {
    return boolean->SetState(mgr, value);
  }
  return false;
}

COMPONENT_CONSTRUCT(CBlackboardBooleanGOC)
COMPONENT_SIZE(CBlackboardBooleanGOC)

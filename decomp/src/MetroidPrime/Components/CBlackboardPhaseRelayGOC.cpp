#include "MetroidPrime/Components/CBlackboardPhaseRelayGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPhaseRelayGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBlackboardPhaseRelay.hpp"

static const NScriptMsg::EScriptLink skPhaseRelay = {0x235fd5f9}; // the name is a guess

COMPONENT_CASTS_SOURCE(CBlackboardPhaseRelayGOC, 0x25e4d42f)

CBlackboardPhaseRelayGOC::CBlackboardPhaseRelayGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CBlackboardPhaseRelayGOC::BeforeThink)
, mPhaseRelay(kInvalidUniqueId) {}

CBlackboardPhaseRelayGOC::~CBlackboardPhaseRelayGOC() {}

COMPONENT_TYPE_SOURCE(CBlackboardPhaseRelayGOC, 0x25e4d42f)

COMPONENT_INTERFACE_SOURCE(CBlackboardPhaseRelayGOC, 0x25e4d42f)

void CBlackboardPhaseRelayGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CBlackboardPhaseRelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CBlackboardPhaseRelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CBlackboardPhaseRelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
}

void CBlackboardPhaseRelayGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(active);
  SetupPhaseRelay(mgr);
  if (active) {
    TryQueryAndSetValue(mgr);
  }
}

void CBlackboardPhaseRelayGOC::BeforeThink(CStateManager& mgr, float dt) {
  TryQueryAndSetValue(mgr);
}

void CBlackboardPhaseRelayGOC::SetupPhaseRelay(CStateManager& mgr) {
  const CPhaseRelayGOC* const old =
      CPhaseRelayGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhaseRelay));
  if (old != nullptr) {
    const_cast< CPhaseRelayGOC* >(old)->SetExternallyDriven(mgr, IPhaseResponderGOC::kED_No, CDataEnumValue::Invalid(), -1, IPhaseResponderGOC::TTags());
  }
  mPhaseRelay = kInvalidUniqueId;
  CPhaseRelayGOC* const relay = CPhaseRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(
      FindOneLinkedComponent(mgr.GetObjectManager(), skPhaseRelay, EComponentInterfaceType(0x25d40ac3))));
  if (relay != nullptr) {
    relay->SetExternallyDriven(mgr, IPhaseResponderGOC::kED_Yes, CDataEnumValue::Invalid(), -1, IPhaseResponderGOC::TTags());
    mPhaseRelay = relay->GetUniqueId();
  }
}

void CBlackboardPhaseRelayGOC::TryQueryAndSetValue(CStateManager& mgr) {
  const NBlackboard::SBlackboardContainer& blackboards = mgr.GetGameInstanceState()->GetBlackboards();
  const SLdrBlackboardPhaseRelay& properties = Properties< SLdrBlackboardPhaseRelay >();
  const NBlackboard::CPhase phase =
      blackboards.mPhases.GetValue(properties.x8_, NBlackboard::CPhase(AsReal(properties.xc_)));
  TrySetValue(mgr, phase);
}

void CBlackboardPhaseRelayGOC::TrySetValue(CStateManager& mgr, float value) {
  const CPhaseRelayGOC* const relay =
      CPhaseRelayGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhaseRelay));
  if (relay != nullptr) {
    const_cast< CPhaseRelayGOC* >(relay)->SetPhase(mgr, value, NScriptMsg::SOriginator(GetUniqueId()),
                                                   CDataEnumValue::Invalid(), -1, IPhaseResponderGOC::TTags());
  }
}

COMPONENT_CONSTRUCT(CBlackboardPhaseRelayGOC)
COMPONENT_SIZE(CBlackboardPhaseRelayGOC)

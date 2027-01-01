#include "MetroidPrime/Components/CAnimatedMeterPhaseResponderGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimatedMeterGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

static const NScriptMsg::EScriptLink skMeter = {0x53df8dd1}; // the name is a guess

COMPONENT_CASTS_SOURCE(CAnimatedMeterPhaseResponderGOC, 0xe493532f)

COMPONENT_TYPE_SOURCE(CAnimatedMeterPhaseResponderGOC, 0xe493532f)

void CAnimatedMeterPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAnimatedMeterPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimatedMeterPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CAnimatedMeterPhaseResponderGOC::CAnimatedMeterPhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info), mMeterId(kInvalidUniqueId) {}

CAnimatedMeterPhaseResponderGOC::~CAnimatedMeterPhaseResponderGOC() {}

void CAnimatedMeterPhaseResponderGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const CStateManagerObject& objects = mgr.ObjectManager();
  const CGameObjectComponent* const meter = objects.GetComponentById(FindLinkedObject(objects, skMeter));
  if (meter != nullptr) {
    mMeterId = meter->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xad2098fa));
  }
}

void CAnimatedMeterPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                          const CDataEnumValue& tag, int index, const TTags& tags) {}

void CAnimatedMeterPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase,
                                               const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                                               int index, const TTags& tags) {
  if (IsReallyActive()) {
    if (CAnimatedMeterGOC* const meter = CAnimatedMeterGOC::CastToPtr(mgr.ObjectManager().ComponentById(mMeterId))) {
      meter->SetCountFromPhase(phase);
    }
  }
}

void CAnimatedMeterPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    if (CAnimatedMeterGOC* const meter = CAnimatedMeterGOC::CastToPtr(mgr.ObjectManager().ComponentById(mMeterId))) {
      meter->SetCountFromPhase(0.f);
    }
  }
}

COMPONENT_CONSTRUCT(CAnimatedMeterPhaseResponderGOC)
COMPONENT_SIZE(CAnimatedMeterPhaseResponderGOC)

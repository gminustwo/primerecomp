#include "MetroidPrime/Components/CCounterPhaseResponderGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCounterPhaseResponder.hpp"

static const NScriptMsg::EScriptLink skCounter = {0xeb93bbd2}; // the name is a guess

COMPONENT_CASTS_SOURCE(CCounterPhaseResponderGOC, 0x47e7ee64)

COMPONENT_TYPE_SOURCE(CCounterPhaseResponderGOC, 0x47e7ee64)

void CCounterPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCounterPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCounterPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CCounterPhaseResponderGOC::CCounterPhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info), mCounterId(kInvalidUniqueId) {}

CCounterPhaseResponderGOC::~CCounterPhaseResponderGOC() {}

void CCounterPhaseResponderGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const CStateManagerObject& objects = mgr.ObjectManager();
  const CGameObjectComponent* const counter = objects.GetComponentById(FindLinkedObject(objects, skCounter));
  if (counter != nullptr) {
    mCounterId = counter->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xa7db53c1));
  }
}

void CCounterPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                    const CDataEnumValue& tag, int index, const TTags& tags) {}

void CCounterPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                         const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    if (CCounterGOC* const counter = CCounterGOC::CastToPtr(mgr.ObjectManager().ComponentById(mCounterId))) {
      counter->SetCountFromPhase(mgr, phase, originator,
                                 Properties< SLdrCounterPhaseResponder >().x8_ ? CCounterGOC::kQVOC_Yes
                                                                               : CCounterGOC::kQVOC_No);
    }
  }
}

void CCounterPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    CCounterPhaseResponderGOC::SetPhase(mgr, 0.f, NScriptMsg::SOriginator(kInvalidUniqueId), CDataEnumValue::Invalid(),
                                        -1, tags);
  }
}

COMPONENT_CONSTRUCT(CCounterPhaseResponderGOC)
COMPONENT_SIZE(CCounterPhaseResponderGOC)

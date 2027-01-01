#include "MetroidPrime/Components/CPathMovementMagnetizationPointGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_StoppedAt = {0x73614a73};
static const NScriptMsg::EScriptEvent skSE_PassedOver = {0x30afaa86};
static const NScriptMsg::EScriptEvent skSE_NoLongerStoppedAt = {0xe284e2e3};
static const NScriptMsg::EScriptLink skSL_PathControl = {0xb97fd811};
static const EComponentInterfaceType skPathControlInterface = EComponentInterfaceType(0xf0240d23);

COMPONENT_CASTS_SOURCE(CPathMovementMagnetizationPointGOC, 0x9c7df587)

CPathMovementMagnetizationPointGOC::CPathMovementMagnetizationPointGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CPathMovementMagnetizationPointGOC::~CPathMovementMagnetizationPointGOC() {}

COMPONENT_TYPE_SOURCE(CPathMovementMagnetizationPointGOC, 0x9c7df587)

COMPONENT_INTERFACE_SOURCE(CPathMovementMagnetizationPointGOC, 0x9c7df587)

void CPathMovementMagnetizationPointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CPathMovementMagnetizationPointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPathMovementMagnetizationPointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

NGOCIter::CLinkedComponentRange
CPathMovementMagnetizationPointGOC::GetLinkedPathControlRange(const CStateManager& mgr,
                                                              const CValidConnectionPredicate* predicate) const {
  return LinkedComponentRange(mgr.GetObjectManager(), skSL_PathControl, skPathControlInterface, predicate);
}

void CPathMovementMagnetizationPointGOC::NotifyWasStoppedAt(const CStateManager& mgr) {
  QueueScriptMsgs(skSE_StoppedAt, mgr);
}

void CPathMovementMagnetizationPointGOC::NotifyWasPassedOver(const CStateManager& mgr) {
  QueueScriptMsgs(skSE_PassedOver, mgr);
}

void CPathMovementMagnetizationPointGOC::NotifyNoLongerStoppedAt(const CStateManager& mgr) {
  QueueScriptMsgs(skSE_NoLongerStoppedAt, mgr);
}

COMPONENT_CONSTRUCT(CPathMovementMagnetizationPointGOC)
COMPONENT_SIZE(CPathMovementMagnetizationPointGOC)

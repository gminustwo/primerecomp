#include "MetroidPrime/Components/CBloomEffectGOC.hpp"

COMPONENT_CASTS_SOURCE(CBloomEffectGOC, 0x7dcaf170)

CBloomEffectGOC::CBloomEffectGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mWeight(0.f) {}

CBloomEffectGOC::~CBloomEffectGOC() {}

COMPONENT_TYPE_SOURCE(CBloomEffectGOC, 0x7dcaf170)

COMPONENT_INTERFACE_SOURCE(CBloomEffectGOC, 0x7dcaf170)

void CBloomEffectGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CBloomEffectGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CBloomEffectGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CBloomEffectGOC)
COMPONENT_SIZE(CBloomEffectGOC)

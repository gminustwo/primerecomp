#include "MetroidPrime/Components/CProxyRegisteredEntityGOC.hpp"

#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProxyRegisteredEntity.hpp"

COMPONENT_CASTS_SOURCE(CProxyRegisteredEntityGOC, 0x6654ca01)

CProxyRegisteredEntityGOC::CProxyRegisteredEntityGOC(SGOComponentInfo& info) : IProxyGOC(info) {}

CProxyRegisteredEntityGOC::~CProxyRegisteredEntityGOC() {}

COMPONENT_TYPE_SOURCE(CProxyRegisteredEntityGOC, 0x6654ca01)

void CProxyRegisteredEntityGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CProxyRegisteredEntityGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

const CEntityGOC* CProxyRegisteredEntityGOC::GetRepresentativeEntity(const CStateManager& mgr) const {
  return NEntityUtils::GetFirstEntityForDataEnum(mgr, Properties< SLdrProxyRegisteredEntity >().x8_);
}

CEntityGOC* CProxyRegisteredEntityGOC::RepresentativeEntity(CStateManager& mgr) {
  return NEntityUtils::FirstEntityForDataEnum(mgr, Properties< SLdrProxyRegisteredEntity >().x8_);
}

void CProxyRegisteredEntityGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CProxyRegisteredEntityGOC)
COMPONENT_SIZE(CProxyRegisteredEntityGOC)

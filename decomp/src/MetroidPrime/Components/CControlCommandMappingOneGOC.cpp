#include "MetroidPrime/Components/CControlCommandMappingOneGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlOne.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlOne.hpp"

COMPONENT_CASTS_SOURCE(CControlCommandMappingOneGOC, 0x98aacf09)

CControlCommandMappingOneGOC::CControlCommandMappingOneGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingOneGOC::~CControlCommandMappingOneGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingOneGOC, 0x98aacf09)

void CControlCommandMappingOneGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingOneGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingOneGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingOneGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlOne > data = rstl::make_ncrc_ptr< SLdrDynamicControlOne >();
  return rstl::make_ncrc_ptr< CDynamicControlOne >(rstl::rc_ptr< STypedefInterfaceProperties >(data));
}

COMPONENT_CONSTRUCT(CControlCommandMappingOneGOC)
COMPONENT_SIZE(CControlCommandMappingOneGOC)

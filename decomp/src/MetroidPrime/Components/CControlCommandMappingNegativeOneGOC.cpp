#include "MetroidPrime/Components/CControlCommandMappingNegativeOneGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNegativeOne.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlNegativeOne.hpp"

COMPONENT_CASTS_SOURCE(CControlCommandMappingNegativeOneGOC, 0x7b8db9c7)

CControlCommandMappingNegativeOneGOC::CControlCommandMappingNegativeOneGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingNegativeOneGOC::~CControlCommandMappingNegativeOneGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingNegativeOneGOC, 0x7b8db9c7)

void CControlCommandMappingNegativeOneGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingNegativeOneGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingNegativeOneGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingNegativeOneGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlNegativeOne > data = rstl::make_ncrc_ptr< SLdrDynamicControlNegativeOne >();
  return rstl::make_ncrc_ptr< CDynamicControlNegativeOne >(rstl::rc_ptr< STypedefInterfaceProperties >(data));
}

COMPONENT_CONSTRUCT(CControlCommandMappingNegativeOneGOC)
COMPONENT_SIZE(CControlCommandMappingNegativeOneGOC)

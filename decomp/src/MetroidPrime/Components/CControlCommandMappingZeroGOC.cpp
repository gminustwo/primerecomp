#include "MetroidPrime/Components/CControlCommandMappingZeroGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlZero.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlZero.hpp"

COMPONENT_CASTS_SOURCE(CControlCommandMappingZeroGOC, 0x48c1cef7)

CControlCommandMappingZeroGOC::CControlCommandMappingZeroGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingZeroGOC::~CControlCommandMappingZeroGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingZeroGOC, 0x48c1cef7)

void CControlCommandMappingZeroGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingZeroGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingZeroGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingZeroGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlZero > data = rstl::make_ncrc_ptr< SLdrDynamicControlZero >();
  return rstl::make_ncrc_ptr< CDynamicControlZero >(rstl::rc_ptr< STypedefInterfaceProperties >(data));
}

COMPONENT_CONSTRUCT(CControlCommandMappingZeroGOC)
COMPONENT_SIZE(CControlCommandMappingZeroGOC)

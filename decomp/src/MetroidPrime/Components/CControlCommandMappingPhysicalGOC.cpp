#include "MetroidPrime/Components/CControlCommandMappingPhysicalGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingPhysical.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlPhysical.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlPhysical.hpp"

COMPONENT_CASTS_SOURCE(CControlCommandMappingPhysicalGOC, 0x65823457)

CControlCommandMappingPhysicalGOC::CControlCommandMappingPhysicalGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingPhysicalGOC::~CControlCommandMappingPhysicalGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingPhysicalGOC, 0x65823457)

void CControlCommandMappingPhysicalGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingPhysicalGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingPhysicalGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingPhysicalGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlPhysical > data = rstl::make_ncrc_ptr< SLdrDynamicControlPhysical >();
  data->mPhysicalControlEnum = Properties< SLdrControlCommandMappingPhysical >().mPhysicalControlEnum;
  return rstl::make_ncrc_ptr< CDynamicControlPhysical >(rstl::rc_ptr< STypedefInterfaceProperties >(data));
}

COMPONENT_CONSTRUCT(CControlCommandMappingPhysicalGOC)
COMPONENT_SIZE(CControlCommandMappingPhysicalGOC)

#include "MetroidPrime/Components/CControlCommandMappingNegateGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNegate.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlNegate.hpp"

static const NScriptMsg::EScriptLink skControl = {0x2742d78c}; // the name is a guess

COMPONENT_CASTS_SOURCE(CControlCommandMappingNegateGOC, 0x571f8fd2)

CControlCommandMappingNegateGOC::CControlCommandMappingNegateGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingNegateGOC::~CControlCommandMappingNegateGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingNegateGOC, 0x571f8fd2)

void CControlCommandMappingNegateGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingNegateGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingNegateGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingNegateGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlNegate > data = rstl::make_ncrc_ptr< SLdrDynamicControlNegate >();
  rstl::rc_ptr< IDynamicControl > control;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skControl)) {
    control = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlNegate >(rstl::rc_ptr< STypedefInterfaceProperties >(data), control);
}

COMPONENT_CONSTRUCT(CControlCommandMappingNegateGOC)
COMPONENT_SIZE(CControlCommandMappingNegateGOC)

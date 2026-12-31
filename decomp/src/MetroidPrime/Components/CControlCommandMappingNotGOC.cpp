#include "MetroidPrime/Components/CControlCommandMappingNotGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNot.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlNot.hpp"

static const NScriptMsg::EScriptLink skControl = {0x6a77f32a}; // the name is a guess

COMPONENT_CASTS_SOURCE(CControlCommandMappingNotGOC, 0xdb4ab61d)

CControlCommandMappingNotGOC::CControlCommandMappingNotGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingNotGOC::~CControlCommandMappingNotGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingNotGOC, 0xdb4ab61d)

void CControlCommandMappingNotGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingNotGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingNotGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingNotGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlNot > data = rstl::make_ncrc_ptr< SLdrDynamicControlNot >();
  rstl::rc_ptr< IDynamicControl > control;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skControl)) {
    control = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlNot >(rstl::rc_ptr< STypedefInterfaceProperties >(data), control);
}

COMPONENT_CONSTRUCT(CControlCommandMappingNotGOC)
COMPONENT_SIZE(CControlCommandMappingNotGOC)

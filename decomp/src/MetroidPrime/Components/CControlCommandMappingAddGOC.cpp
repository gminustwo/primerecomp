#include "MetroidPrime/Components/CControlCommandMappingAddGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlAdd.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlAdd.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skFirst = {0xc75c5430};
static const NScriptMsg::EScriptLink skSecond = {0x40c9cb84};

COMPONENT_CASTS_SOURCE(CControlCommandMappingAddGOC, 0x66ad5099)

CControlCommandMappingAddGOC::CControlCommandMappingAddGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingAddGOC::~CControlCommandMappingAddGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingAddGOC, 0x66ad5099)

void CControlCommandMappingAddGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingAddGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingAddGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingAddGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlAdd > data = rstl::make_ncrc_ptr< SLdrDynamicControlAdd >();
  rstl::rc_ptr< IDynamicControl > first;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skFirst)) {
    first = mapping->ConstructDynamicControl(mgr);
  }
  rstl::rc_ptr< IDynamicControl > second;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skSecond)) {
    second = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlAdd >(rstl::rc_ptr< STypedefInterfaceProperties >(data), first, second);
}

COMPONENT_CONSTRUCT(CControlCommandMappingAddGOC)
COMPONENT_SIZE(CControlCommandMappingAddGOC)

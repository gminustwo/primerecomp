#include "MetroidPrime/Components/CControlCommandMappingOrGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlOr.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlOr.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skFirst = {0xb3d062b4};
static const NScriptMsg::EScriptLink skSecond = {0x43fac5e5};

COMPONENT_CASTS_SOURCE(CControlCommandMappingOrGOC, 0x81ec3bb6)

CControlCommandMappingOrGOC::CControlCommandMappingOrGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingOrGOC::~CControlCommandMappingOrGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingOrGOC, 0x81ec3bb6)

void CControlCommandMappingOrGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingOrGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingOrGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingOrGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlOr > data = rstl::make_ncrc_ptr< SLdrDynamicControlOr >();
  rstl::rc_ptr< IDynamicControl > first;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skFirst)) {
    first = mapping->ConstructDynamicControl(mgr);
  }
  rstl::rc_ptr< IDynamicControl > second;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skSecond)) {
    second = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlOr >(rstl::rc_ptr< STypedefInterfaceProperties >(data), first, second);
}

COMPONENT_CONSTRUCT(CControlCommandMappingOrGOC)
COMPONENT_SIZE(CControlCommandMappingOrGOC)

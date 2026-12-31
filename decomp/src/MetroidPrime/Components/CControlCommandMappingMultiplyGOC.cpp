#include "MetroidPrime/Components/CControlCommandMappingMultiplyGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlMultiply.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlMultiply.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skFirst = {0xe28de490};
static const NScriptMsg::EScriptLink skSecond = {0x850e370b};

COMPONENT_CASTS_SOURCE(CControlCommandMappingMultiplyGOC, 0xee0426d8)

CControlCommandMappingMultiplyGOC::CControlCommandMappingMultiplyGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingMultiplyGOC::~CControlCommandMappingMultiplyGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingMultiplyGOC, 0xee0426d8)

void CControlCommandMappingMultiplyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingMultiplyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingMultiplyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingMultiplyGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlMultiply > data = rstl::make_ncrc_ptr< SLdrDynamicControlMultiply >();
  rstl::rc_ptr< IDynamicControl > first;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skFirst)) {
    first = mapping->ConstructDynamicControl(mgr);
  }
  rstl::rc_ptr< IDynamicControl > second;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skSecond)) {
    second = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlMultiply >(rstl::rc_ptr< STypedefInterfaceProperties >(data), first, second);
}

COMPONENT_CONSTRUCT(CControlCommandMappingMultiplyGOC)
COMPONENT_SIZE(CControlCommandMappingMultiplyGOC)

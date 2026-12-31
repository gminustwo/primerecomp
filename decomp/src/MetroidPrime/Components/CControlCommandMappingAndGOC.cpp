#include "MetroidPrime/Components/CControlCommandMappingAndGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlAnd.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlAnd.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skFirst = {0x67dd81cd};
static const NScriptMsg::EScriptLink skSecond = {0x7195917f};

COMPONENT_CASTS_SOURCE(CControlCommandMappingAndGOC, 0xac392770)

CControlCommandMappingAndGOC::CControlCommandMappingAndGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingAndGOC::~CControlCommandMappingAndGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingAndGOC, 0xac392770)

void CControlCommandMappingAndGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingAndGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingAndGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingAndGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlAnd > data = rstl::make_ncrc_ptr< SLdrDynamicControlAnd >();
  rstl::rc_ptr< IDynamicControl > first;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skFirst)) {
    first = mapping->ConstructDynamicControl(mgr);
  }
  rstl::rc_ptr< IDynamicControl > second;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skSecond)) {
    second = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlAnd >(rstl::rc_ptr< STypedefInterfaceProperties >(data), first, second);
}

COMPONENT_CONSTRUCT(CControlCommandMappingAndGOC)
COMPONENT_SIZE(CControlCommandMappingAndGOC)

#include "MetroidPrime/Components/CControlCommandMappingDebugMenuIntGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingDebugMenuInt.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuInt.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlDebugMenuInt.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skWhenEqual = {0xa1569468};
static const NScriptMsg::EScriptLink skOtherwise = {0xa55eb4f0};

COMPONENT_CASTS_SOURCE(CControlCommandMappingDebugMenuIntGOC, 0xcc5ae725)

CControlCommandMappingDebugMenuIntGOC::CControlCommandMappingDebugMenuIntGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingDebugMenuIntGOC::~CControlCommandMappingDebugMenuIntGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingDebugMenuIntGOC, 0xcc5ae725)

void CControlCommandMappingDebugMenuIntGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingDebugMenuIntGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingDebugMenuIntGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingDebugMenuIntGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlDebugMenuInt > data = rstl::make_ncrc_ptr< SLdrDynamicControlDebugMenuInt >();
  data->mName = Properties< SLdrControlCommandMappingDebugMenuInt >().x8_;
  data->mValue = Properties< SLdrControlCommandMappingDebugMenuInt >().x20_;
  rstl::rc_ptr< IDynamicControl > whenEqual;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skWhenEqual)) {
    whenEqual = mapping->ConstructDynamicControl(mgr);
  }
  rstl::rc_ptr< IDynamicControl > otherwise;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skOtherwise)) {
    otherwise = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlDebugMenuInt >(rstl::rc_ptr< STypedefInterfaceProperties >(data), whenEqual, otherwise);
}

COMPONENT_CONSTRUCT(CControlCommandMappingDebugMenuIntGOC)
COMPONENT_SIZE(CControlCommandMappingDebugMenuIntGOC)

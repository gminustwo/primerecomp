#include "MetroidPrime/Components/CControlCommandMappingDebugMenuRealMultiplierGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingDebugMenuRealMultiplier.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuRealMultiplier.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlDebugMenuRealMultiplier.hpp"

static const NScriptMsg::EScriptLink skControl = {0x3241e87}; // the name is a guess

COMPONENT_CASTS_SOURCE(CControlCommandMappingDebugMenuRealMultiplierGOC, 0x8b123910)

CControlCommandMappingDebugMenuRealMultiplierGOC::CControlCommandMappingDebugMenuRealMultiplierGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingDebugMenuRealMultiplierGOC::~CControlCommandMappingDebugMenuRealMultiplierGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingDebugMenuRealMultiplierGOC, 0x8b123910)

void CControlCommandMappingDebugMenuRealMultiplierGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingDebugMenuRealMultiplierGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingDebugMenuRealMultiplierGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl >
CControlCommandMappingDebugMenuRealMultiplierGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlDebugMenuRealMultiplier > data = rstl::make_ncrc_ptr< SLdrDynamicControlDebugMenuRealMultiplier >();
  data->mName = Properties< SLdrControlCommandMappingDebugMenuRealMultiplier >().x8_;
  rstl::rc_ptr< IDynamicControl > control;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skControl)) {
    control = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlDebugMenuRealMultiplier >(rstl::rc_ptr< STypedefInterfaceProperties >(data), control);
}

COMPONENT_CONSTRUCT(CControlCommandMappingDebugMenuRealMultiplierGOC)
COMPONENT_SIZE(CControlCommandMappingDebugMenuRealMultiplierGOC)

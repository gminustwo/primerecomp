#include "MetroidPrime/Components/CControlCommandMappingDebugMenuBooleanGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingDebugMenuBoolean.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuBoolean.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlDebugMenuBoolean.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skWhenEqual = {0xb13df3fd};
static const NScriptMsg::EScriptLink skOtherwise = {0x5c66f04e};

COMPONENT_CASTS_SOURCE(CControlCommandMappingDebugMenuBooleanGOC, 0xdaee1aad)

CControlCommandMappingDebugMenuBooleanGOC::CControlCommandMappingDebugMenuBooleanGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingDebugMenuBooleanGOC::~CControlCommandMappingDebugMenuBooleanGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingDebugMenuBooleanGOC, 0xdaee1aad)

void CControlCommandMappingDebugMenuBooleanGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingDebugMenuBooleanGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingDebugMenuBooleanGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl >
CControlCommandMappingDebugMenuBooleanGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlDebugMenuBoolean > data = rstl::make_ncrc_ptr< SLdrDynamicControlDebugMenuBoolean >();
  data->mName = Properties< SLdrControlCommandMappingDebugMenuBoolean >().x8_;
  data->mValue = Properties< SLdrControlCommandMappingDebugMenuBoolean >().x20_;
  rstl::rc_ptr< IDynamicControl > whenEqual;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skWhenEqual)) {
    whenEqual = mapping->ConstructDynamicControl(mgr);
  }
  rstl::rc_ptr< IDynamicControl > otherwise;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skOtherwise)) {
    otherwise = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlDebugMenuBoolean >(rstl::rc_ptr< STypedefInterfaceProperties >(data), whenEqual, otherwise);
}

COMPONENT_CONSTRUCT(CControlCommandMappingDebugMenuBooleanGOC)
COMPONENT_SIZE(CControlCommandMappingDebugMenuBooleanGOC)

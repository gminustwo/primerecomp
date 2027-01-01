#include "MetroidPrime/Components/CControlCommandMappingScriptedRealGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingScriptedReal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlScriptedReal.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlScriptedReal.hpp"

COMPONENT_CASTS_SOURCE(CControlCommandMappingScriptedRealGOC, 0xe33f78b)

CControlCommandMappingScriptedRealGOC::CControlCommandMappingScriptedRealGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingScriptedRealGOC::~CControlCommandMappingScriptedRealGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingScriptedRealGOC, 0xe33f78b)

void CControlCommandMappingScriptedRealGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingScriptedRealGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingScriptedRealGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingScriptedRealGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlScriptedReal > data = rstl::make_ncrc_ptr< SLdrDynamicControlScriptedReal >();
  data->mScriptedReal = Properties< SLdrControlCommandMappingScriptedReal >().x8_;
  return rstl::make_ncrc_ptr< CDynamicControlScriptedReal >(rstl::rc_ptr< STypedefInterfaceProperties >(data));
}

COMPONENT_CONSTRUCT(CControlCommandMappingScriptedRealGOC)
COMPONENT_SIZE(CControlCommandMappingScriptedRealGOC)

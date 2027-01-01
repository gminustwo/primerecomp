#include "MetroidPrime/Components/CControlCommandMappingDebugMenuRealEvaluatorGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingDebugMenuRealEvaluator.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuRealEvaluator.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlDebugMenuRealEvaluator.hpp"

static const NScriptMsg::EScriptLink skControl = {0xabe70a91}; // the name is a guess

COMPONENT_CASTS_SOURCE(CControlCommandMappingDebugMenuRealEvaluatorGOC, 0xab505eab)

CControlCommandMappingDebugMenuRealEvaluatorGOC::CControlCommandMappingDebugMenuRealEvaluatorGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingDebugMenuRealEvaluatorGOC::~CControlCommandMappingDebugMenuRealEvaluatorGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingDebugMenuRealEvaluatorGOC, 0xab505eab)

void CControlCommandMappingDebugMenuRealEvaluatorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingDebugMenuRealEvaluatorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingDebugMenuRealEvaluatorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl >
CControlCommandMappingDebugMenuRealEvaluatorGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlDebugMenuRealEvaluator > data = rstl::make_ncrc_ptr< SLdrDynamicControlDebugMenuRealEvaluator >();
  data->mName = Properties< SLdrControlCommandMappingDebugMenuRealEvaluator >().x8_;
  rstl::rc_ptr< IDynamicControl > control;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skControl)) {
    control = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlDebugMenuRealEvaluator >(rstl::rc_ptr< STypedefInterfaceProperties >(data), control);
}

COMPONENT_CONSTRUCT(CControlCommandMappingDebugMenuRealEvaluatorGOC)
COMPONENT_SIZE(CControlCommandMappingDebugMenuRealEvaluatorGOC)

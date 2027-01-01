#include "MetroidPrime/Components/CControlCommandMappingSplineGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingSpline.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlSpline.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlSpline.hpp"

static const NScriptMsg::EScriptLink skControl = {0x3d0927b4}; // the name is a guess

COMPONENT_CASTS_SOURCE(CControlCommandMappingSplineGOC, 0x94147bd8)

CControlCommandMappingSplineGOC::CControlCommandMappingSplineGOC(SGOComponentInfo& info) : IControlCommandMappingGOC(info) {}

CControlCommandMappingSplineGOC::~CControlCommandMappingSplineGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingSplineGOC, 0x94147bd8)

void CControlCommandMappingSplineGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingSplineGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlCommandMappingSplineGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingSplineGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlSpline > data = rstl::make_ncrc_ptr< SLdrDynamicControlSpline >();
  data->x50_ = Properties< SLdrControlCommandMappingSpline >().x40_;
  data->mSpline = Properties< SLdrControlCommandMappingSpline >().mSpline;
  rstl::rc_ptr< IDynamicControl > control;
  if (const IControlCommandMappingGOC* mapping = GetLinkedMapping(mgr, skControl)) {
    control = mapping->ConstructDynamicControl(mgr);
  }
  return rstl::make_ncrc_ptr< CDynamicControlSpline >(rstl::rc_ptr< STypedefInterfaceProperties >(data), control);
}

COMPONENT_CONSTRUCT(CControlCommandMappingSplineGOC)
COMPONENT_SIZE(CControlCommandMappingSplineGOC)

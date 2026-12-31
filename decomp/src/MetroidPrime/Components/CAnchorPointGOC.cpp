#include "MetroidPrime/Components/CAnchorPointGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnchorPoint.hpp"

COMPONENT_CASTS_SOURCE(CAnchorPointGOC, 0x44ed3d2)

CAnchorPointGOC::CAnchorPointGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAnchorPointGOC::~CAnchorPointGOC() {}

COMPONENT_TYPE_SOURCE(CAnchorPointGOC, 0x44ed3d2)

COMPONENT_INTERFACE_SOURCE(CAnchorPointGOC, 0x44ed3d2)

void CAnchorPointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAnchorPointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnchorPointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COBBox CAnchorPointGOC::GetOBBox() const {
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  const SLdrAnchorPoint& properties = Properties< SLdrAnchorPoint >();
  xf.AddTranslation(properties.x14_);
  return COBBox(xf, properties.x8_);
}

COMPONENT_CONSTRUCT(CAnchorPointGOC)
COMPONENT_SIZE(CAnchorPointGOC)

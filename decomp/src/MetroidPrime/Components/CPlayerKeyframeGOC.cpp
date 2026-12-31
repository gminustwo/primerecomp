#include "MetroidPrime/Components/CPlayerKeyframeGOC.hpp"

COMPONENT_CASTS_SOURCE(CPlayerKeyframeGOC, 0xf6751a5d)

CPlayerKeyframeGOC::~CPlayerKeyframeGOC() {}

COMPONENT_TYPE_SOURCE(CPlayerKeyframeGOC, 0xf6751a5d)

COMPONENT_INTERFACE_SOURCE(CPlayerKeyframeGOC, 0xf6751a5d)

void CPlayerKeyframeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CPlayerKeyframeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlayerKeyframeGOC::OnAction_StartAnim(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlayerKeyframeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CPlayerKeyframeGOC::CPlayerKeyframeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, x40_(-1)
, x44_(0)
, x48_(false) {}

void CPlayerKeyframeGOC::StartAnimation(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlayerKeyframeGOC::StartAnimation(CStateManager& mgr, CEntityGOC& entity) {}

rstl::optional_object< CAnimPlaybackParms >
CPlayerKeyframeGOC::BuildAnimPlaybackParms(const CStateManager& mgr, const CEntityGOC& entity,
                                           const SLdrPlayerKeyframeAnimationInfo& info) const {
  return rstl::optional_object< CAnimPlaybackParms >();
}

COMPONENT_CONSTRUCT(CPlayerKeyframeGOC)
COMPONENT_SIZE(CPlayerKeyframeGOC)

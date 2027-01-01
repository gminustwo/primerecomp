// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CRenderClipPlaneGOC.hpp"

COMPONENT_CASTS_SOURCE(CRenderClipPlaneGOC, 0x21a978d3)

CRenderClipPlaneGOC::CRenderClipPlaneGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CRenderClipPlaneGOC::~CRenderClipPlaneGOC() {}

COMPONENT_TYPE_SOURCE(CRenderClipPlaneGOC, 0x21a978d3)

COMPONENT_INTERFACE_SOURCE(CRenderClipPlaneGOC, 0x21a978d3)

void CRenderClipPlaneGOC::AreaEntitiesLoaded(CStateManager& mgr) {}

void CRenderClipPlaneGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CRenderClipPlaneGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRenderClipPlaneGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CRenderClipPlaneGOC)
COMPONENT_SIZE(CRenderClipPlaneGOC)

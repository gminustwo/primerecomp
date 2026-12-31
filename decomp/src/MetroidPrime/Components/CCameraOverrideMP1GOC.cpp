#include "MetroidPrime/Components/CCameraOverrideMP1GOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraOverrideMP1.hpp"

COMPONENT_CASTS_SOURCE(CCameraOverrideMP1GOC, 0xe5740bfd)

CCameraOverrideMP1GOC::CCameraOverrideMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CCameraOverrideMP1GOC::~CCameraOverrideMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCameraOverrideMP1GOC, 0xe5740bfd)

COMPONENT_INTERFACE_SOURCE(CCameraOverrideMP1GOC, 0xe5740bfd)

void CCameraOverrideMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

inline void CCameraOverrideMP1GOC::Setup(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const SLdrCameraOverrideMP1& properties = Properties< SLdrCameraOverrideMP1 >();
  if (properties.mNearClipDistance > 0.f) {
    logic.GetCameraManager()->SetNearClipDistanceOverride(properties.mNearClipDistance);
  }
  if (properties.mFarClipDistance > 0.f) {
    logic.GetCameraManager()->SetFarClipDistanceOverride(properties.mFarClipDistance);
  }
}

void CCameraOverrideMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    Setup(mgr);
  }
}

void CCameraOverrideMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Setup(mgr);
  } else {
    Cleanup(mgr);
  }
}

void CCameraOverrideMP1GOC::Cleanup(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const SLdrCameraOverrideMP1& properties = Properties< SLdrCameraOverrideMP1 >();
  if (properties.mNearClipDistance > 0.f) {
    logic.GetCameraManager()->SetNearClipDistanceOverride(0.f);
  }
  if (properties.mFarClipDistance > 0.f) {
    logic.GetCameraManager()->SetFarClipDistanceOverride(0.f);
  }
}

void CCameraOverrideMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  Cleanup(mgr);
}

COMPONENT_CONSTRUCT(CCameraOverrideMP1GOC)
COMPONENT_SIZE(CCameraOverrideMP1GOC)

#include "MetroidPrime/Components/CCameraWaterStateProxyMP1GOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"

COMPONENT_CASTS_SOURCE(CCameraWaterStateProxyMP1GOC, 0x6a7a53b0)

CCameraWaterStateProxyMP1GOC::CCameraWaterStateProxyMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CCameraWaterStateProxyMP1GOC, 0x6a7a53b0)

void CCameraWaterStateProxyMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CCameraWaterStateProxyMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                       bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CCameraWaterStateProxyMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                                  bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CCameraWaterStateProxyMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x2c1a2a02};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xde7e517};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x99655851};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x5b16cc17};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraWaterStateProxyMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xde7e517:
    return kSS_Inactive;
  case 0x2c1a2a02:
    return kSS_Active;
  case 0x5b16cc17:
    return kSS_Zero;
  case 0x99655851:
    return kSS_MaxReached;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraWaterStateProxyMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

CCameraWaterStateProxyMP1GOC::~CCameraWaterStateProxyMP1GOC() {}

void CCameraWaterStateProxyMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, EScriptObjectType(0x8c)));
}

void CCameraWaterStateProxyMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  mInsideFluidSlot = mgr.DisplayManager()->CameraManager()->ConnectInsideFluidStateChangedCallback(
      TFunctorR< void, CStateManager&, const bool >(this, &CCameraWaterStateProxyMP1GOC::InsideFluidStateChanged));
}

void CCameraWaterStateProxyMP1GOC::InsideFluidStateChanged(CStateManager& mgr, bool inside) {
  if (inside) {
    mEntity->EnteredWater(mgr);
  } else {
    mEntity->ExitedWater(mgr);
  }
}

void CCameraWaterStateProxyMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mInsideFluidSlot.reset(nullptr);
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CCameraWaterStateProxyMP1GOC)
COMPONENT_SIZE(CCameraWaterStateProxyMP1GOC)

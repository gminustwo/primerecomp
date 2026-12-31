#define MPR_GUID_TEXT
#include "MetroidPrime/Components/CNotSTD_DockMP1GOC.hpp"

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNotSTD_DockMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

COMPONENT_CASTS_SOURCE(CNotSTD_DockMP1GOC, 0x3168fe6)

CNotSTD_DockMP1GOC::CNotSTD_DockMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CNotSTD_DockMP1GOC::~CNotSTD_DockMP1GOC() {}

COMPONENT_TYPE_SOURCE(CNotSTD_DockMP1GOC, 0x3168fe6)

void CNotSTD_DockMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x13eadd70:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x2de7e063:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x3ff55dbd:
    OnAction_SetToZero(mgr, msg);
    break;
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
  case 0x4aefafa1:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x98b31731:
    OnAction_SetToMax(mgr, msg);
    break;
  case 0xc548b24c:
    OnAction_Start(mgr, msg);
    break;
  case 0xee257e00:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xf91f6c8f:
    OnAction_Increment(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CNotSTD_DockMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xee257e00};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x2de7e063};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x13eadd70};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0xf91f6c8f};
  case kSM_SetToMax:
    return NScriptMsg::EScriptAction{0x98b31731};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x3ff55dbd};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0xc548b24c};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x4aefafa1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CNotSTD_DockMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                        bool b) const {
  switch (action.mValue) {
  case 0x13eadd70:
    return kSM_Decrement;
  case 0x2de7e063:
    return kSM_Deactivate;
  case 0x3ff55dbd:
    return kSM_SetToZero;
  case 0x4aefafa1:
    return kSM_ToggleActive;
  case 0x98b31731:
    return kSM_SetToMax;
  case 0xc548b24c:
    return kSM_Start;
  case 0xee257e00:
    return kSM_Activate;
  case 0xf91f6c8f:
    return kSM_Increment;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CNotSTD_DockMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x91e68200};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xd7214b90};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x97622e8f};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xe1511cfb};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CNotSTD_DockMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x91e68200:
    return kSS_Active;
  case 0x97622e8f:
    return kSS_MaxReached;
  case 0xd7214b90:
    return kSS_Inactive;
  case 0xe1511cfb:
    return kSS_Zero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CNotSTD_DockMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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

void CNotSTD_DockMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CNotSTD_DockMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CNotSTD_DockMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CNotSTD_DockMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CNotSTD_DockMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CNotSTD_DockMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CNotSTD_DockMP1GOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CNotSTD_DockMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CNotSTD_DockMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void* CNotSTD_DockMP1GOC::TypesMatch(int type) const {
  if (type == kTI_CNotSTD_DockMP1GOC || type == kTI_IMP1EntityBaseGOC) {
    return const_cast< CNotSTD_DockMP1GOC* >(this);
  }
  // Those after IMP1EntityBaseGOC derive from it.
  return type > kTI_IMP1EntityBaseGOC ? nullptr : CGameObjectComponent::TypesMatch(type);
}

void CNotSTD_DockMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CVector3f scale =
      NScriptLoaderUtils::GetAreaTransformedScale(*EntityGOC()->GetArea(), EntityGOC()->Placement().mScale);
  const SLdrNotSTD_DockMP1& from = Properties< SLdrNotSTD_DockMP1 >();
  const CGuid dockId = from.x18_.empty() ? CGuid::skInvalidGuidBase : CGuid::FromString(from.x18_);
  mEntity.emplace(CEntityInfoMP1(this, kST_Dock), EntityGOC()->Placement().mTransform, scale, dockId,
                  info.mArea->GetId(), from.x8_, 0, from.x30_, from.x58_, from.x59_);
}

COMPONENT_CONSTRUCT(CNotSTD_DockMP1GOC)
COMPONENT_SIZE(CNotSTD_DockMP1GOC)

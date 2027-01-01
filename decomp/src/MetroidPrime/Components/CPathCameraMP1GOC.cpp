#include "MetroidPrime/Components/CPathCameraMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathCameraMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

COMPONENT_CASTS_SOURCE(CPathCameraMP1GOC, 0xc6e2de1f)

CPathCameraMP1GOC::CPathCameraMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CPathCameraMP1GOC, 0xc6e2de1f)

void CPathCameraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1d56a46c:
    OnAction_Increment(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x98f47a71:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xdd2fdedf:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe6f39bc4:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xf64343ab:
    OnAction_Decrement(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPathCameraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x98f47a71};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe6f39bc4};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0xf64343ab};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x1d56a46c};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xdd2fdedf};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPathCameraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x1d56a46c:
    return kSM_Increment;
  case 0x98f47a71:
    return kSM_Activate;
  case 0xdd2fdedf:
    return kSM_ToggleActive;
  case 0xe6f39bc4:
    return kSM_Deactivate;
  case 0xf64343ab:
    return kSM_Decrement;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPathCameraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x3021622b};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x5cf81f19};
  case kSS_CameraPath:
    return NScriptMsg::EScriptEvent{0x655173c3};
  case kSS_CameraTarget:
    return NScriptMsg::EScriptEvent{0x99e8a0ac};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPathCameraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x3021622b:
    return kSS_Active;
  case 0x5cf81f19:
    return kSS_Inactive;
  case 0x655173c3:
    return kSS_CameraPath;
  case 0x99e8a0ac:
    return kSS_CameraTarget;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPathCameraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_CameraPath:
  case kSS_CameraTarget:
    return true;
  default:
    return false;
  }
}

void CPathCameraMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPathCameraMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPathCameraMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPathCameraMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPathCameraMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPathCameraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void* CPathCameraMP1GOC::TypesMatch(int type) const {
  if (type == kTI_CPathCameraMP1GOC || type == kTI_IMP1EntityBaseGOC) {
    return const_cast< CPathCameraMP1GOC* >(this);
  }
  // Those after IMP1EntityBaseGOC derive from it.
  return type > kTI_IMP1EntityBaseGOC ? nullptr : CGameObjectComponent::TypesMatch(type);
}

void CPathCameraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CCameraManagerMP1& cameras = *GameLogicMP1(mgr).GetCameraManager();
  const SLdrPathCameraMP1& properties = Properties< SLdrPathCameraMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, EScriptObjectType(0x2f)), EntityGOC()->Placement().mTransform,
                  NTypedefToMP1Type::SLdrFlags5_MP1TypedefToFlags(properties.mFlags), properties.mLengthExtent,
                  properties.mFilterMag, properties.mFilterProportion,
                  CPathCameraMP1::EInitialSplinePosition(properties.mInitPos), properties.mMinEaseDist,
                  properties.mMaxEaseDist, cameras.GetDefaultNearClipDistance(), cameras.GetDefaultFarClipDistance(),
                  properties.x30_, properties.x28_, properties.x2c_);
}

float CPathCameraMP1GOC::GetAssumedPlayerSpeed() const { return 10.f; }

COMPONENT_CONSTRUCT(CPathCameraMP1GOC)
COMPONENT_SIZE(CPathCameraMP1GOC)

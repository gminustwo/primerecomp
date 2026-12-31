#include "MetroidPrime/Components/CCameraLetterBoxGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCameraLetterbox.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraLetterBox.hpp"

COMPONENT_CASTS_SOURCE(CCameraLetterBoxGOC, 0x945e0902)

CCameraLetterBoxGOC::CCameraLetterBoxGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mEnabled(false) {}

CCameraLetterBoxGOC::~CCameraLetterBoxGOC() {}

COMPONENT_TYPE_SOURCE(CCameraLetterBoxGOC, 0x945e0902)

COMPONENT_INTERFACE_SOURCE(CCameraLetterBoxGOC, 0x945e0902)

void CCameraLetterBoxGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6cf8b2d9:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xe764e902:
    OnAction_Increment(mgr, msg);
    break;
  }
}

void CCameraLetterBoxGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mEnabled && Properties< SLdrCameraLetterBox >().x25_) {
    DisableLetterbox(mgr);
  }
}

void CCameraLetterBoxGOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mEnabled) {
    EnableLetterbox(mgr);
  }
}

void CCameraLetterBoxGOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mEnabled) {
    DisableLetterbox(mgr);
  }
}

NScriptMsg::EScriptEvent CCameraLetterBoxGOC::GetFullyEnabledEvent() { return {0xd0c37a52}; }

NScriptMsg::EScriptEvent CCameraLetterBoxGOC::GetFullyDisabledEvent() { return {0xa76fada4}; }

void CCameraLetterBoxGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() && mEnabled && Properties< SLdrCameraLetterBox >().x24_) {
    DisableLetterbox(mgr);
  }
}

void CCameraLetterBoxGOC::DisableLetterbox(CStateManager& mgr) {
  mEnabled = false;
  mgr.DisplayManager()->CameraLetterBox()->Set(mgr, GetUniqueId(), 0.f, Properties< SLdrCameraLetterBox >().x8_,
                                               Properties< SLdrCameraLetterBox >().mDisableLetterboxTime);
}

void CCameraLetterBoxGOC::EnableLetterbox(CStateManager& mgr) {
  mEnabled = true;
  mgr.DisplayManager()->CameraLetterBox()->Set(mgr, GetUniqueId(), Properties< SLdrCameraLetterBox >().x18_,
                                               Properties< SLdrCameraLetterBox >().x8_,
                                               Properties< SLdrCameraLetterBox >().mEnableLetterboxTime);
}

COMPONENT_CONSTRUCT(CCameraLetterBoxGOC)
COMPONENT_SIZE(CCameraLetterBoxGOC)

#include "MetroidPrime/Components/CControllerActionGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControllerAction.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skPressed = {0x182aa1fb};
static const NScriptMsg::EScriptEvent skReleased = {0x2a45662a};
static const NScriptMsg::EScriptEvent skHeld = {0xfe2011ad};
static const NScriptMsg::EScriptEvent skNotHeld = {0x4a1a0bd7};

COMPONENT_CASTS_SOURCE(CControllerActionGOC, 0xd616ee8b)

CControllerActionGOC::~CControllerActionGOC() {}

COMPONENT_TYPE_SOURCE(CControllerActionGOC, 0xd616ee8b)

COMPONENT_INTERFACE_SOURCE(CControllerActionGOC, 0xd616ee8b)

void CControllerActionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x5aa0af66:
    OnAction_QueryHeld(mgr, msg);
    break;
  }
}

void CControllerActionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CControllerActionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CControllerActionGOC::CControllerActionGOC(SGOComponentInfo& info)
: CGameObjectComponent(
      (info.mActive = info.mActive && static_cast< const SLdrControllerAction& >(*info.mProperties).x18_, info))
, mThinkSlot(*this, &CControllerActionGOC::Think)
, mReleaseTimer(0.f)
, mRepeatTimer(0.f)
, mHeld(false)
, mReleased(false) {}

void CControllerActionGOC::OnAction_QueryHeld(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(IsHeld(mgr, NPlayerState::EPlayerIndex(Properties< SLdrControllerAction >().x10_)) ? skHeld
                                                                                                      : skNotHeld,
                    mgr);
  }
}

void CControllerActionGOC::Think(CStateManager& mgr, float dt) {
  if (Properties< SLdrControllerAction >().x1c_ && mgr.DisplayManager()->CameraManager()->IsInCinematicCamera()) {
    return;
  }
  const SLdrControllerAction& properties = Properties< SLdrControllerAction >();
  if (properties.x10_ != 0) {
    return;
  }
  const CCommandFrame::EFilterMode filter = CCommandFrame::EFilterMode(properties.x1d_);
  const CCommandFrame& commands = mgr.GetCommandFrame();
  const CFinalInput& input = mgr.GetFinalInput();
  const bool wasHeld = mHeld;
  mHeld = commands.GetDigitalHeldInput(properties.x8_, input, filter);

  if (properties.x1f_) {
    if (mHeld) {
      if (!(mRepeatTimer <= 0.f)) {
        const float left = mRepeatTimer - dt;
        mRepeatTimer = CMath::FastFSel(left, left, 0.f);
      } else {
        QueueScriptMsgs(skHeld, mgr);
        mRepeatTimer = AsReal(properties.x14_);
      }
    } else {
      mRepeatTimer = 0.f;
    }
  }

  const bool pressed = properties.x19_ ? !wasHeld && mHeld
                                       : commands.GetDigitalPressedInput(properties.x8_, input, filter);
  bool released = false;
  if (!properties.x1a_) {
    released = commands.GetDigitalReleasedInput(properties.x8_, input, filter);
  } else if (!mHeld && !mReleased) {
    if (!(mReleaseTimer <= 0.f)) {
      const float left = mReleaseTimer - dt;
      mReleaseTimer = CMath::FastFSel(left, left, 0.f);
    } else {
      released = true;
    }
  }

  if (pressed) {
    mReleased = false;
    mReleaseTimer = AsReal(properties.xc_);
    QueueScriptMsgs(skPressed, mgr);
  } else if (released) {
    mReleased = true;
    QueueScriptMsgs(skReleased, mgr);
  }
}

void CControllerActionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (Properties< SLdrControllerAction >().x1e_ && IsReallyActive()) {
    QueueScriptMsgs(IsHeld(mgr, NPlayerState::EPlayerIndex(Properties< SLdrControllerAction >().x10_)) ? skHeld
                                                                                                      : skNotHeld,
                    mgr);
  }
  mThinkSlot.SetActive(IsReallyActive());
}

bool CControllerActionGOC::IsHeld(CStateManager& mgr, NPlayerState::EPlayerIndex player) const {
  const SLdrControllerAction& properties = Properties< SLdrControllerAction >();
  return player == 0 && mgr.GetCommandFrame().GetDigitalHeldInput(properties.x8_, mgr.GetFinalInput(),
                                                                  CCommandFrame::EFilterMode(properties.x1d_));
}

COMPONENT_CONSTRUCT(CControllerActionGOC)
COMPONENT_SIZE(CControllerActionGOC)

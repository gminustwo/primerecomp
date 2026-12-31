#include "MetroidPrime/Components/CControlCommandSpooferGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlCommandSpoofer.hpp"

static const NScriptMsg::EScriptEvent skLooped = {0x945a8343};   // the name is a guess
static const NScriptMsg::EScriptEvent skFinished = {0xd200f965}; // the name is a guess

static constexpr float skPressedThreshold = 0.00001f;

COMPONENT_CASTS_SOURCE(CControlCommandSpooferGOC, 0xf0d1bcc7)

CControlCommandSpooferGOC::~CControlCommandSpooferGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandSpooferGOC, 0xf0d1bcc7)

COMPONENT_INTERFACE_SOURCE(CControlCommandSpooferGOC, 0xf0d1bcc7)

void CControlCommandSpooferGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4d6ba312:
    OnAction_StartSpoofingForeverWithoutLoop(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x957be2e3:
    OnAction_StopSpoofing(mgr, msg);
    break;
  case 0xc4f3e1fb:
    OnAction_StartSpoofingLoop(mgr, msg);
    break;
  case 0xeff445f0:
    OnAction_StartSpoofingOneShot(mgr, msg);
    break;
  }
}

void CControlCommandSpooferGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CControlCommandSpooferGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CControlCommandSpooferGOC::CControlCommandSpooferGOC(SGOComponentInfo& info)

: CGameObjectComponent(info)

, mThinkSlot(*this, &CControlCommandSpooferGOC::Think)

, x80_(false)

, mLoop(false)

, mForever(false)

, mSpoofing(false)

, mStarting(false)

, mStopping(false)

, mDuration(0.f)

, mTime(0.f)

, mPreviousTime(0.f) {}

void CControlCommandSpooferGOC::OnAction_StartSpoofingLoop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mLoop = true;
    mForever = false;
    StartSpoofing();
  }
}

void CControlCommandSpooferGOC::OnAction_StartSpoofingOneShot(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mLoop = false;
    mForever = false;
    StartSpoofing();
  }
}

void CControlCommandSpooferGOC::OnAction_StartSpoofingForeverWithoutLoop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mLoop = false;
    mForever = true;
    StartSpoofing();
  }
}

void CControlCommandSpooferGOC::OnAction_StopSpoofing(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mSpoofing) {
    mStopping = true;
  }
}

void CControlCommandSpooferGOC::StartSpoofing() {
  mSpoofing = true;
  mStarting = true;
  mStopping = false;
  mTime = 0.f;
  mPreviousTime = 0.f;
  mThinkSlot.SetActive(true);
}

void CControlCommandSpooferGOC::StopSpoofing() {
  mSpoofing = false;
  mStarting = false;
  mStopping = false;
  mThinkSlot.SetActive(false);
}

void CControlCommandSpooferGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mDuration = 0.f;
  for (const SLdrControlCommandSpoof& spoof : Properties< SLdrControlCommandSpoofer >().x8_) {
    mDuration = CMath::FastMax(mDuration, spoof.mSpline.GetDuration());
  }
}

void CControlCommandSpooferGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(mSpoofing && IsReallyActive());
}

void CControlCommandSpooferGOC::Think(CStateManager& mgr, float dt) {
  CCommandFrame& frame = mgr.CommandFrame();
  if (mStopping) {
    for (const SLdrControlCommandSpoof& spoof : Properties< SLdrControlCommandSpoofer >().x8_) {
      SpoofCommandOnStop(frame, spoof);
    }
    StopSpoofing();
    return;
  }
  const float time = mTime + dt;
  bool finished = true;
  for (const SLdrControlCommandSpoof& spoof : Properties< SLdrControlCommandSpoofer >().x8_) {
    if (mStarting) {
      mStarting = false;
      SpoofCommandOnStart(frame, spoof);
    } else {
      SpoofCommand(frame, spoof);
    }
    finished &= !(spoof.mSpline.GetDuration() > time);
  }
  mPreviousTime = mTime;
  mTime = time;
  if (!finished) {
    return;
  }
  if (mLoop) {
    mTime = mDuration > dt ? time - mDuration : 0.f;
    QueueScriptMsgs(skLooped, mgr);
  } else if (!mForever) {
    if (Properties< SLdrControlCommandSpoofer >().x34_) {
      mStopping = true;
    } else {
      StopSpoofing();
    }
    QueueScriptMsgs(skFinished, mgr);
  }
}

void CControlCommandSpooferGOC::SpoofCommandOnStart(CCommandFrame& frame, const SLdrControlCommandSpoof& spoof) {
  const float value = spoof.mSpline.EvaluateAt(mTime, nullptr);
  const SLdrControlCommandSpoofer& properties = Properties< SLdrControlCommandSpoofer >();
  if (__builtin_fabsf(value) < skPressedThreshold) {
    if (properties.x32_) {
      frame.SpoofDigitalReleasedOnceNextFrame(spoof.x0_);
    } else {
      frame.SpoofDigitalNotHeldOnceNextFrame(spoof.x0_);
    }
  } else if (properties.x30_) {
    frame.SpoofDigitalPressedAndAnalogInputOnceNextFrame(spoof.x0_, value);
  } else {
    frame.SpoofDigitalHeldAndAnalogInputOnceNextFrame(spoof.x0_, value);
  }
}

void CControlCommandSpooferGOC::SpoofCommandOnStop(CCommandFrame& frame, const SLdrControlCommandSpoof& spoof) {
  const float value = spoof.mSpline.EvaluateAt(mPreviousTime, nullptr);
  if (!(__builtin_fabsf(value) < skPressedThreshold) && Properties< SLdrControlCommandSpoofer >().x34_) {
    frame.SpoofDigitalReleasedOnceNextFrame(spoof.x0_);
  }
}

void CControlCommandSpooferGOC::SpoofCommand(CCommandFrame& frame, const SLdrControlCommandSpoof& spoof) {
  const float value = spoof.mSpline.EvaluateAt(mTime, nullptr);
  const float magnitude = __builtin_fabsf(value);
  const SLdrControlCommandSpoofer& properties = Properties< SLdrControlCommandSpoofer >();
  if (properties.x31_ || properties.x33_) {
    const float previous = __builtin_fabsf(spoof.mSpline.EvaluateAt(mPreviousTime, nullptr));
    if (magnitude < skPressedThreshold) {
      if (!(previous < skPressedThreshold) && Properties< SLdrControlCommandSpoofer >().x33_) {
        frame.SpoofDigitalReleasedOnceNextFrame(spoof.x0_);
        return;
      }
    } else if (previous < skPressedThreshold && Properties< SLdrControlCommandSpoofer >().x31_) {
      frame.SpoofDigitalPressedAndAnalogInputOnceNextFrame(spoof.x0_, value);
      return;
    }
  }
  if (magnitude < skPressedThreshold) {
    frame.SpoofDigitalNotHeldOnceNextFrame(spoof.x0_);
  } else {
    frame.SpoofDigitalHeldAndAnalogInputOnceNextFrame(spoof.x0_, value);
  }
}

COMPONENT_CONSTRUCT(CControlCommandSpooferGOC)
COMPONENT_SIZE(CControlCommandSpooferGOC)

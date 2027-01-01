#include "MetroidPrime/Components/CRelayFrameDelayGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayFrameDelay.hpp"

static const NScriptMsg::EScriptEvent skSE_Relay = {0x9e57f42e}; // the name is a guess

COMPONENT_CASTS_SOURCE(CRelayFrameDelayGOC, 0x455285e2)

CRelayFrameDelayGOC::CRelayFrameDelayGOC(SGOComponentInfo& info) : CGameObjectComponent(info), mBeginFrameSlot(*this,
                                         &CRelayFrameDelayGOC::BeginFrame) {}

COMPONENT_TYPE_SOURCE(CRelayFrameDelayGOC, 0x455285e2)

COMPONENT_INTERFACE_SOURCE(CRelayFrameDelayGOC, 0x455285e2)

void CRelayFrameDelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x668fe46c:
    OnAction_Action(mgr, msg);
    break;
  }
}

void CRelayFrameDelayGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeginFrame().Connect(mBeginFrameSlot);
  mBeginFrameSlot.SetActive(false);
}

void CRelayFrameDelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeginFrameSlot.Disconnect();
}

CRelayFrameDelayGOC::~CRelayFrameDelayGOC() {}

void CRelayFrameDelayGOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && (mDelayed.empty() || !Properties< SLdrRelayFrameDelay >().x8_)) {
    mDelayed.reserve(ulong(long(mDelayed.size())) + 1);
    mDelayed.push_back(SDelayedMsg(mgr.GetFrameCount(), msg.GetOriginator()));
    mBeginFrameSlot.SetActive(true);
    if (Properties< SLdrRelayFrameDelay >().x8_) {
      DeactivateWholeObject(*this);
    }
  }
}

void CRelayFrameDelayGOC::BeginFrame(CStateManager& mgr, float dt) {
  const uint frame = uint(mgr.GetFrameCount());
  while (mDelayed.front().mFrame < frame) {
    QueueScriptMsgs(skSE_Relay, mgr, mDelayed.front().mOriginator);
    mDelayed.pop_front();
    if (mDelayed.empty()) {
      rstl::deque< SDelayedMsg >().swap(mDelayed);
      mBeginFrameSlot.SetActive(false);
      return;
    }
  }
}

void CRelayFrameDelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mBeginFrameSlot.SetActive(!mDelayed.empty());
  } else if ((mActiveBits & 0x58) == 0x58) {
    mBeginFrameSlot.SetActive(false);
  }
}

COMPONENT_CONSTRUCT(CRelayFrameDelayGOC)
COMPONENT_SIZE(CRelayFrameDelayGOC)

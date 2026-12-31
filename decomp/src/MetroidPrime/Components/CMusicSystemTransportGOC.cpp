#include "MetroidPrime/Components/CMusicSystemTransportGOC.hpp"

#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMusicSystemTransport.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Started = {0x45e26d3b};
static const NScriptMsg::EScriptEvent skSE_Stopped = {0x90de1ce6};

COMPONENT_CASTS_SOURCE(CMusicSystemTransportGOC, 0x47a60dc3)

CMusicSystemTransportGOC::CMusicSystemTransportGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mWhenCompleted{0} {}

CMusicSystemTransportGOC::~CMusicSystemTransportGOC() {}

COMPONENT_TYPE_SOURCE(CMusicSystemTransportGOC, 0x47a60dc3)

COMPONENT_INTERFACE_SOURCE(CMusicSystemTransportGOC, 0x47a60dc3)

void CMusicSystemTransportGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x4349e18:
    OnAction_Start(mgr, msg);
    break;
  case 0x1b768e35:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0x3f2d8097:
    OnAction_FadeOutAndPause(mgr, msg);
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
  case 0xfda095ba:
    OnAction_FadeOutAndReset(mgr, msg);
    break;
  }
}

void CMusicSystemTransportGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CMusicSystemTransportGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CMusicSystemTransportGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mWhenCompleted = skSE_Started;
    const SLdrMusicSystemTransport& data = Properties< SLdrMusicSystemTransport >();
    mgr.MusicManager()->StartMusic(mgr, GetUniqueId(), data.x78_ ? &data.x8_ : nullptr);
  }
}

void CMusicSystemTransportGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mWhenCompleted = skSE_Started;
    const SLdrMusicSystemTransport& data = Properties< SLdrMusicSystemTransport >();
    mgr.MusicManager()->ResetAndStartMusic(mgr, GetUniqueId(), data.x78_ ? &data.x8_ : nullptr);
  }
}

void CMusicSystemTransportGOC::OnAction_FadeOutAndPause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mWhenCompleted = skSE_Stopped;
    const SLdrMusicSystemTransport& data = Properties< SLdrMusicSystemTransport >();
    mgr.MusicManager()->FadeOutAndPauseMusic(mgr, GetUniqueId(), data.x79_ ? &data.x40_ : nullptr);
  }
}

void CMusicSystemTransportGOC::OnAction_FadeOutAndReset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mWhenCompleted = skSE_Stopped;
    const SLdrMusicSystemTransport& data = Properties< SLdrMusicSystemTransport >();
    mgr.MusicManager()->FadeOutAndResetMusic(mgr, GetUniqueId(), data.x79_ ? &data.x40_ : nullptr);
  }
}

void CMusicSystemTransportGOC::NotifyActionCompleted(CStateManager& mgr) {
  if (mWhenCompleted.mValue != 0 && IsReallyActive()) {
    QueueScriptMsgs(mWhenCompleted, mgr);
    mWhenCompleted.mValue = 0;
  }
}

COMPONENT_CONSTRUCT(CMusicSystemTransportGOC)
COMPONENT_SIZE(CMusicSystemTransportGOC)

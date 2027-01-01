#include "MetroidPrime/Components/CPlaylistGOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlaylist.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_GroupFinished = {0xd86917d4};
static const NScriptMsg::EScriptEvent skSE_Actions[] = {
    {0x85abd97a}, {0x9c4416ee}, {0xe59978cc}, {0x72b75576}, {0x2e2b5a4d},
    {0x65aec809}, {0xecb6a300}, {0xe5155e67}, {0x6bebccd3}, {0xcfc0af12},
};

COMPONENT_CASTS_SOURCE(CPlaylistGOC, 0xba796fef)

CPlaylistGOC::CPlaylistGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mGroup(0)
, mAction(0)
, mMirrored(false)
, mEventsEnabled(true) {}

COMPONENT_TYPE_SOURCE(CPlaylistGOC, 0xba796fef)

COMPONENT_INTERFACE_SOURCE(CPlaylistGOC, 0xba796fef)

void CPlaylistGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x56a047e9:
    OnAction_SelectNextGroup(mgr, msg);
    break;
  case 0x6fa51263:
    OnAction_DisableMirror(mgr, msg);
    break;
  case 0x83e0a447:
    OnAction_EnableEvents(mgr, msg);
    break;
  case 0xabd53efd:
    OnAction_EnableMirror(mgr, msg);
    break;
  case 0xb7cf1b5a:
    OnAction_DisableEvents(mgr, msg);
    break;
  case 0xe5ce2374:
    OnAction_SelectFirstGroup(mgr, msg);
    break;
  case 0xe9454731:
    OnAction_PlayAction(mgr, msg);
    break;
  case 0xf7f8c214:
    OnAction_SelectNextAction(mgr, msg);
    break;
  case 0xf8f379f2:
    OnAction_SelectFirstAction(mgr, msg);
    break;
  }
}

void CPlaylistGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlaylistGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CPlaylistGOC::~CPlaylistGOC() {}

void CPlaylistGOC::OnAction_PlayAction(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const SLdrPlaylistActions& group = Properties< SLdrPlaylist >().x8_[mGroup];
    int action = group.x0_[mAction];
    if (mMirrored) {
      action = group.x28_ - 1 - action;
    }
    if (action >= 0 && action < int(sizeof(skSE_Actions) / sizeof(skSE_Actions[0]))) {
      if (mEventsEnabled) {
        QueueScriptMsgs(skSE_Actions[action], mgr, msg.GetOriginator());
      }
      IncrementAction(mgr);
    }
  }
}

void CPlaylistGOC::OnAction_SelectFirstAction(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mAction = 0;
  }
}

void CPlaylistGOC::OnAction_SelectNextAction(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    IncrementAction(mgr);
  }
}

void CPlaylistGOC::OnAction_SelectFirstGroup(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mGroup = 0;
  }
}

void CPlaylistGOC::OnAction_SelectNextGroup(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    IncrementGroup(mgr);
  }
}

void CPlaylistGOC::OnAction_EnableMirror(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = true;
  }
}

void CPlaylistGOC::OnAction_DisableMirror(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = false;
  }
}

void CPlaylistGOC::OnAction_EnableEvents(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEventsEnabled = true;
  }
}

void CPlaylistGOC::OnAction_DisableEvents(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEventsEnabled = false;
  }
}

void CPlaylistGOC::IncrementAction(CStateManager& mgr) {
  if (++mAction >= Properties< SLdrPlaylist >().x8_[mGroup].x0_.size()) {
    if (mEventsEnabled) {
      QueueScriptMsgs(skSE_GroupFinished, mgr);
    }
    mAction = 0;
  }
}

void CPlaylistGOC::IncrementGroup(CStateManager& mgr) {
  if (++mGroup >= Properties< SLdrPlaylist >().x8_.size()) {
    mGroup = 0;
  }
}

COMPONENT_CONSTRUCT(CPlaylistGOC)
COMPONENT_SIZE(CPlaylistGOC)

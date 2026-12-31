#include "MetroidPrime/Components/CMusicStateControllerGOC.hpp"

#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMusicStateController.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_TransitionStarted = {0xc6c65c0d};
static const NScriptMsg::EScriptEvent skSE_TransitionFinished = {0xd4cb503d};

static inline bool IsMixState(ELdrMixStateType state) {
  return state >= NMusicManager::kMS_First && state < NMusicManager::kMS_Count;
}

COMPONENT_CASTS_SOURCE(CMusicStateControllerGOC, 0x1ac8c8fd)

CMusicStateControllerGOC::CMusicStateControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CMusicStateControllerGOC::~CMusicStateControllerGOC() {}

COMPONENT_TYPE_SOURCE(CMusicStateControllerGOC, 0x1ac8c8fd)

COMPONENT_INTERFACE_SOURCE(CMusicStateControllerGOC, 0x1ac8c8fd)

void CMusicStateControllerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CMusicStateControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x24dd7a79:
    OnAction_TransitionToAndPlay(mgr, msg);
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
  case 0xe918b717:
    OnAction_TransitionToAndPause(mgr, msg);
    break;
  }
}

void CMusicStateControllerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CMusicStateControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CMusicStateControllerGOC::OnAction_TransitionToAndPlay(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const SLdrMusicStateController& from = Properties< SLdrMusicStateController >();
    if (IsMixState(from.mMixStateType)) {
      mgr.MusicManager()->RequestTransition(mgr, GetUniqueId(), NMusicManager::EMixState(from.mMixStateType), from.x8_,
                                            NMusicManager::ESynchronization(from.mMixStateSynchronization), from.x38_,
                                            CMusicManager::kSP_No);
    }
  }
}

void CMusicStateControllerGOC::OnAction_TransitionToAndPause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const SLdrMusicStateController& from = Properties< SLdrMusicStateController >();
    if (IsMixState(from.mMixStateType)) {
      mgr.MusicManager()->RequestTransition(mgr, GetUniqueId(), NMusicManager::EMixState(from.mMixStateType), from.x8_,
                                            NMusicManager::ESynchronization(from.mMixStateSynchronization), from.x38_,
                                            CMusicManager::kSP_Yes);
    }
  }
}

void CMusicStateControllerGOC::NotifyTransitionStarted(CStateManager& mgr) {
  QueueScriptMsgs(skSE_TransitionStarted, mgr);
}

void CMusicStateControllerGOC::NotifyTransitionFinished(CStateManager& mgr) {
  QueueScriptMsgs(skSE_TransitionFinished, mgr);
}

COMPONENT_CONSTRUCT(CMusicStateControllerGOC)
COMPONENT_SIZE(CMusicStateControllerGOC)

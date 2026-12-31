#include "MetroidPrime/Components/CCinematicGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCinematicActorGOC.hpp"
#include "MetroidPrime/Components/CCinematicCameraShotGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCinematic.hpp"

static const NScriptMsg::EScriptAction kActivate = {'ACTV'};
static const NScriptMsg::EScriptAction kDeactivate = {'ICTV'};

// The names of these are guesses.
static const NScriptMsg::EScriptEvent kStarted = {0xdf511f63};
static const NScriptMsg::EScriptEvent kShotOver = {0xe7bf4db7};
static const NScriptMsg::EScriptLink kShot = {0x834166a9};
static const NScriptMsg::EScriptLink kActor = {0x3d44a0cc};

static constexpr EComponentInterfaceType kShotType = EComponentInterfaceType(0x89f426f2);
static constexpr EComponentInterfaceType kActorType = EComponentInterfaceType(0xd298fc35);

COMPONENT_CASTS_SOURCE(CCinematicGOC, 0xc9eebc83)

CCinematicGOC::CCinematicGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mCurrentShotId(kInvalidUniqueId), mLoop(Properties< SLdrCinematic >().x9_) {}

CCinematicGOC::~CCinematicGOC() {}

COMPONENT_TYPE_SOURCE(CCinematicGOC, 0xc9eebc83)

COMPONENT_INTERFACE_SOURCE(CCinematicGOC, 0xc9eebc83)

void CCinematicGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CCinematicGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x206ffdd:
    OnAction_RestartCinematic(mgr, msg);
    break;
  case 0x370125ae:
    OnAction_StartOrRestartCinematic(mgr, msg);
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
  case 0xbf6e8cd9:
    OnAction_StartCinematic(mgr, msg);
    break;
  case 0xee4e1e6a:
    OnAction_BreakCinematicLoop(mgr, msg);
    break;
  case 0xefc9cc11:
    OnAction_ForceCurrentShotComplete(mgr, msg);
    break;
  }
}

void CCinematicGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCinematicGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCinematicGOC::OnAction_BookmarkCinematicShot(CStateManager& mgr, const CScriptMsg& msg) {}

void CCinematicGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCinematicGOC::OnAction_RestartCinematicShot(CStateManager& mgr, const CScriptMsg& msg) {}

inline TUniqueId CCinematicGOC::GetFirstShotId(const CStateManager& mgr) const {
  return FindLinkedComponent_if(mgr.GetObjectManager(), kShot, kShotType, NGOCUtils::CIsActiveGOCPredicate());
}

inline void CCinematicGOC::PlayFirstShot(TUniqueId shotId) {
  const NScriptMsg::EScriptAction action = mCurrentShotId == shotId
                                               ? CCinematicCameraShotGOC::GetRestartShotAction()
                                               : CCinematicCameraShotGOC::GetPlayShotAction();
  QueueScriptMsg(CScriptMsg::Create(action, GetUniqueId(), shotId, rstl::rc_ptr< const SLdrActionPayload >(),
                                    NScriptMsg::skNoEvent));
  mCurrentShotId = kInvalidUniqueId;
}

void CCinematicGOC::OnAction_StartCinematic(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCurrentShotId == kInvalidUniqueId) {
    const TUniqueId shotId = GetFirstShotId(mgr);
    if (shotId != kInvalidUniqueId) {
      QueueScriptMsg(CScriptMsg::Create(CCinematicCameraShotGOC::GetPlayShotAction(), GetUniqueId(), shotId,
                                        rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
    }
  }
}

void CCinematicGOC::OnAction_ForceCurrentShotComplete(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCurrentShotId != kInvalidUniqueId) {
    QueueScriptMsg(CScriptMsg::Create(CCinematicCameraShotGOC::GetForceCompleteAction(), GetUniqueId(),
                                      mCurrentShotId, rstl::rc_ptr< const SLdrActionPayload >(),
                                      NScriptMsg::skNoEvent));
  }
}

void CCinematicGOC::OnAction_RestartCinematic(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCurrentShotId != kInvalidUniqueId) {
    const TUniqueId shotId = GetFirstShotId(mgr);
    if (shotId != kInvalidUniqueId) {
      PlayFirstShot(shotId);
    }
  }
}

void CCinematicGOC::OnAction_StartOrRestartCinematic(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCurrentShotId == kInvalidUniqueId) {
    OnAction_StartCinematic(mgr, msg);
  }
}

void CCinematicGOC::OnAction_BreakCinematicLoop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mLoop = false;
  }
}

void CCinematicGOC::NotifyShotActive(CStateManager& mgr, TUniqueId shotId) {
  if (mCurrentShotId == kInvalidUniqueId) {
    rstl::vector< TUniqueId > actorIds;
    GetCinematicActorIds(mgr, actorIds);
    CGameArea* const area = EntityGOC()->GetArea();
    for (const TUniqueId id : actorIds) {
      const CGameObjectComponent* const actor = mgr.GetObjectManager().GetComponentById(id);
      if (actor != nullptr) {
        area->QueueScriptMsg(CScriptMsg::Create(kActivate, GetUniqueId(), actor->GetEntityUniqueId(),
                                                rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
        area->QueueScriptMsg(CScriptMsg::Create(CCinematicActorGOC::GetSetupCharacterAction(), GetUniqueId(),
                                                actor->GetUniqueId(), rstl::rc_ptr< const SLdrActionPayload >(),
                                                NScriptMsg::skNoEvent));
      }
    }
    QueueScriptMsgs(kStarted, mgr, NScriptMsg::SOriginator(shotId));
    mLoop = Properties< SLdrCinematic >().x9_;
  }
  mCurrentShotId = shotId;
}

void CCinematicGOC::GetCinematicActorIds(const CStateManager& mgr, rstl::vector< TUniqueId >& ids) const {
  rstl::vector< TUniqueId > unused; // the game has an empty list here that nothing uses
  FindLinkedComponents(mgr.GetObjectManager(), kActor, kActorType, ids);
}

void CCinematicGOC::NotifyShotInactive(CStateManager& mgr, TUniqueId shotId) {
  if (mCurrentShotId == shotId) {
    mCurrentShotId = kInvalidUniqueId;
  }
}

void CCinematicGOC::NotifyShotOver(CStateManager& mgr, TUniqueId shotId) {
  if (mCurrentShotId != shotId) {
    return;
  }
  if (mLoop) {
    const TUniqueId firstId = GetFirstShotId(mgr);
    if (firstId != kInvalidUniqueId) {
      PlayFirstShot(firstId);
      return;
    }
  }
  QueueScriptMsgs(kShotOver, mgr, NScriptMsg::SOriginator(shotId));
  if (Properties< SLdrCinematic >().x8_) {
    CGameInstanceState& state = *mgr.GameInstanceState();
    if (state.GetTransitionState().IsInTransition()) {
      state.TransitionRequests().CloseCurrentTransition(true);
    }
  }
  rstl::vector< TUniqueId > actorIds;
  GetCinematicActorIds(mgr, actorIds);
  CGameArea* const area = EntityGOC()->GetArea();
  for (const TUniqueId id : actorIds) {
    const CGameObjectComponent* const actor = mgr.GetObjectManager().GetComponentById(id);
    if (actor != nullptr) {
      area->QueueScriptMsg(CScriptMsg::Create(kDeactivate, GetUniqueId(), actor->GetEntityUniqueId(),
                                              rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
    }
  }
}

COMPONENT_CONSTRUCT(CCinematicGOC)
COMPONENT_SIZE(CCinematicGOC)

#include "MetroidPrime/Components/CPlayerDeathFallGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CSpawnPointGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGraphicalTransition.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerDeathFall.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const NScriptMsg::EScriptEvent skSE_Covering = {0x1e23bfb7};
static const NScriptMsg::EScriptEvent skSE_Uncovering = {0xc3c60019};
static const NScriptMsg::EScriptEvent skSE_Finished = {0x4fbbd24f};
static const NScriptMsg::EScriptEvent skSE_PlayerFreeze = {0xd7bad36e};
static const NScriptMsg::EScriptEvent skSE_PlayerUnfreeze = {0x755270b4};
static const NScriptMsg::EScriptEvent skSE_CameraFreeze = {0xda5ed82b};
static const NScriptMsg::EScriptEvent skSE_CameraUnfreeze = {0xe6f7a0b5};
static const NScriptMsg::EScriptEvent skSE_Started = {0x78a09430};
static const NScriptMsg::EScriptEvent skSE_Spawning = {0x3f344fc3};

COMPONENT_CASTS_SOURCE(CPlayerDeathFallGOC, 0xcba2fc47)

COMPONENT_TYPE_SOURCE(CPlayerDeathFallGOC, 0xcba2fc47)

COMPONENT_INTERFACE_SOURCE(CPlayerDeathFallGOC, 0xcba2fc47)

void CPlayerDeathFallGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CPlayerDeathFallGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x204de2b4:
    OnAction_NotifyRespawnAudioSettingsApplied(mgr, msg);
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
  case 0x7f9bd55b:
    OnAction_NotifyOfPlayerDeathFall(mgr, msg);
    break;
  case 0xbb10f044:
    OnAction_NotifyRespawnAudioSettingsRemoved(mgr, msg);
    break;
  }
}

void CPlayerDeathFallGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CPlayerDeathFallGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

CPlayerDeathFallGOC::CPlayerDeathFallGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPlayerDeathFallGOC::Think)
, mState(kS_None)
, mTime(0.f)
, mTimeLeft(0.f)
, mSpawnPoint(kInvalidEditorId)
, mPlayerFrozen(false)
, mCameraFrozen(false)
, mListenerFrozen(false)
, mPauseHeld(false)
, mWantsStart(false)
, mAudioSettingsApplied(false)
, mAudioSettingsRemoved(false) {}

CPlayerDeathFallGOC::~CPlayerDeathFallGOC() {}

void CPlayerDeathFallGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mgr.GameData()->SetPlayerDeathFallId(GetUniqueId());
}

rstl::single_ptr< ISlot >
CPlayerDeathFallGOC::ConnectPlayerDeathFallRespawn(TFunctorR< void, CStateManager&, const CVector3f& > callback) {
  return mRespawn.Connect(callback);
}

void CPlayerDeathFallGOC::OnAction_NotifyOfPlayerDeathFall(CStateManager& mgr, const CScriptMsg& msg) {
  mSpawnPoint = mgr.GameData()->GetDeathFallOverrideSpawnPoint().mId;
  if (mSpawnPoint == kInvalidEditorId) {
    mSpawnPoint = mgr.GameData()->GetDeathFallSpawnPoint().mId;
  }
  if (IsReallyActive() && (mState == kS_Uncovered || mState == kS_None)) {
    mWantsStart = true;
  }
}

void CPlayerDeathFallGOC::OnAction_NotifyRespawnAudioSettingsApplied(CStateManager& mgr, const CScriptMsg& msg) {
  mAudioSettingsApplied = true;
}

void CPlayerDeathFallGOC::OnAction_NotifyRespawnAudioSettingsRemoved(CStateManager& mgr, const CScriptMsg& msg) {
  mAudioSettingsRemoved = true;
}

void CPlayerDeathFallGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mgr.GameData()->SetInSpawnSequence(false);
  if (mListenerFrozen) {
    CAudioManager::SetListenerFrozen(false);
    mListenerFrozen = false;
  }
  if (mPauseHeld) {
    mgr.GameInstanceState()->PauseState().ReleasePause();
    mPauseHeld = false;
  }
  PlayerUnfreeze(mgr);
  CameraUnfreeze(mgr);
  mgr.GameData()->SetPlayerDeathFallId(kInvalidUniqueId);
}

void CPlayerDeathFallGOC::PlayerFreeze(CStateManager& mgr) {
  if (Properties< SLdrPlayerDeathFall >().x24_) {
    QueueScriptMsgs(skSE_PlayerFreeze, mgr);
    mPlayerFrozen = true;
  }
}

void CPlayerDeathFallGOC::PlayerUnfreeze(CStateManager& mgr) {
  if (mPlayerFrozen) {
    QueueScriptMsgs(skSE_PlayerUnfreeze, mgr);
    mPlayerFrozen = false;
  }
}

void CPlayerDeathFallGOC::CameraFreeze(CStateManager& mgr) {
  if (Properties< SLdrPlayerDeathFall >().x25_) {
    QueueScriptMsgs(skSE_CameraFreeze, mgr);
    mCameraFrozen = true;
  }
}

void CPlayerDeathFallGOC::CameraUnfreeze(CStateManager& mgr) {
  if (mCameraFrozen) {
    QueueScriptMsgs(skSE_CameraUnfreeze, mgr);
    mCameraFrozen = false;
  }
}

void CPlayerDeathFallGOC::Think(CStateManager& mgr, float dt) {
  if (mWantsStart && mState == kS_None) {
    mWantsStart = false;
    mgr.GameData()->SetInSpawnSequence(true);
    CameraFreeze(mgr);
    PlayerFreeze(mgr);
    mAudioSettingsApplied = false;
    QueueScriptMsgs(skSE_Started, mgr);
    SetState(kS_Falling);
    if (!mPauseHeld) {
      mgr.GameInstanceState()->PauseState().RequestPause();
      mPauseHeld = true;
    }
  }
  if (mState == kS_None) {
    return;
  }
  CGameInstanceState* const instance = mgr.GameInstanceState();
  const NGameInstanceState::CGraphicalTransitionState& transition = instance->GetTransitionState();
  if (!transition.IsAvailable()) {
    return;
  }
  mTimeLeft = CMath::FastMax(0.f, mTimeLeft - dt);
  switch (mState) {
  case kS_Falling: {
    mTime += dt;
    const SLdrPlayerRespawnData& data = Properties< SLdrPlayerDeathFall >().mPlayerRespawnData;
    const bool waiting = mTime < data.x0_ && data.x10_;
    const bool applied = mAudioSettingsApplied;
    const bool quits = mgr.GameInstanceState()->GetWantsToQuit();
    if (applied && !waiting && !quits) {
      instance->TransitionRequests().OpenTransition(NGraphicalTransition::get_deathfall_id(), NGameFlow::kGFM_None);
      CAudioManager::SetListenerFrozen(true);
      mListenerFrozen = true;
      mTimeLeft = Properties< SLdrPlayerDeathFall >().mPlayerRespawnData.xc_;
      QueueScriptMsgs(skSE_Covering, mgr);
      SetState(kS_Covering);
    }
    break;
  }
  case kS_Covering: {
    mTime += dt;
    if (transition.GetCurrent().GetId() == NGraphicalTransition::get_deathfall_id().GetId()) {
      const uint id = NGraphicalTransition::get_deathfall_id().GetId();
      if (!transition.IsOpen() || transition.GetCurrent().GetId() != id) {
        return;
      }
    }
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      QueueScriptMsg(CScriptMsg::Create(skSA_DeactivateGameObject, GetUniqueId(), player->GetUniqueId(),
                                        rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
    }
    if (const CSpawnPointGOC* const point = CSpawnPointGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(mgr.GetObjectManager().GetUniqueIdForEditorId(mSpawnPoint)))) {
      mgr.DisplayManager()->CameraManager()->GameCamera(mgr).TeleportCamera(point->EntityGOC()->Placement().mTransform);
    }
    SetState(kS_Spawning);
    break;
  }
  case kS_Spawning:
    CameraUnfreeze(mgr);
    QueueScriptMsgs(skSE_Spawning, mgr);
    if (CSpawnPointGOC* const point = CSpawnPointGOC::CastToPtr(
            mgr.ObjectManager().ComponentById(mgr.GetObjectManager().GetUniqueIdForEditorId(mSpawnPoint)))) {
      point->SetupSpawn(mgr, NSpawnPointGOC::ESpawnType(1));
      mRespawn.Send(mgr, point->EntityGOC()->Placement().mTranslation);
    }
    mgr.GameData()->AddPlayerRespawnBreak();
    SetState(kS_Uncovering);
    break;
  case kS_Uncovering:
    instance->TransitionRequests().CloseCurrentTransition(false);
    CAudioManager::SetListenerFrozen(false);
    mListenerFrozen = false;
    mAudioSettingsRemoved = false;
    QueueScriptMsgs(skSE_Uncovering, mgr);
    SetState(kS_Uncovered);
    break;
  case kS_Uncovered: {
    mTime += dt;
    const bool covered = transition.GetCurrent().GetId() == NGraphicalTransition::get_deathfall_id().GetId();
    const SLdrPlayerDeathFall& properties = Properties< SLdrPlayerDeathFall >();
    if (properties.x24_) {
      if (mTime < AsReal(properties.x20_)) {
        return;
      }
      PlayerUnfreeze(mgr);
    }
    if (covered || !mAudioSettingsRemoved) {
      return;
    }
    const float damage = mgr.GameData()->GetDeathFallDamage();
    if (damage > 0.f) {
      mgr.GameState().PlayerState().RemoveFromInventory(Properties< SLdrPlayerDeathFall >().x1c_, damage);
      mgr.GameData()->SetDeathFallDamage(0.f);
    }
    if (mPauseHeld) {
      mgr.GameInstanceState()->PauseState().ReleasePause();
      mPauseHeld = false;
    }
    mgr.GameData()->SetInSpawnSequence(false);
    mgr.GameData()->RemovePlayerRespawnBreak();
    QueueScriptMsgs(skSE_Finished, mgr);
    SetState(kS_None);
    break;
  }
  default:
    break;
  }
}

COMPONENT_CONSTRUCT(CPlayerDeathFallGOC)
COMPONENT_SIZE(CPlayerDeathFallGOC)

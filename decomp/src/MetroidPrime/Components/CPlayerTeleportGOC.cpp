#include "MetroidPrime/Components/CPlayerTeleportGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CSpawnPointGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGraphicalTransition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerTeleport.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const NScriptMsg::EScriptEvent skSE_Teleported = {0xd3d50932};
static const NScriptMsg::EScriptEvent skSE_FadeInStarted = {0x3290e92b};
static const NScriptMsg::EScriptEvent skSE_TeleportDone = {0xd2dd1655};
static const NScriptMsg::EScriptEvent skSE_PlayerFreeze = {0x9c561da3};
static const NScriptMsg::EScriptEvent skSE_PlayerUnfreeze = {0xb796b104};
static const NScriptMsg::EScriptEvent skSE_CameraFreeze = {0x28c86729};
static const NScriptMsg::EScriptEvent skSE_CameraUnfreeze = {0xa8b97770};
static const NScriptMsg::EScriptEvent skSE_AudioSettingsChange = {0xf1692422};
static const NScriptMsg::EScriptLink skSL_SpawnPoint = {0x72a9fbed};
static const EComponentInterfaceType skSpawnPointInterface = EComponentInterfaceType(0xea30e0b1);
enum { kTeleportSpawn = 1 };

COMPONENT_CASTS_SOURCE(CPlayerTeleportGOC, 0x238467f5)

CPlayerTeleportGOC::CPlayerTeleportGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPlayerTeleportGOC::Think)
, mState(kTS_Idle)
, mTimeInState(0.f)
, mFadeTime(0.f)
, mSpawnPoint(kInvalidUniqueId)
, mPlayerFrozen(false)
, mCameraFrozen(false)
, mAudioFrozen(false)
, mPauseHeld(false)
, mTeleportRequested(false)
, mAudioSettingsApplied(false)
, mAudioSettingsRemoved(false)
, mInSpawnSequence(false) {}

CPlayerTeleportGOC::~CPlayerTeleportGOC() {}

COMPONENT_TYPE_SOURCE(CPlayerTeleportGOC, 0x238467f5)

COMPONENT_INTERFACE_SOURCE(CPlayerTeleportGOC, 0x238467f5)

void CPlayerTeleportGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3f18a6da:
    OnAction_NotifyTeleportIntent(mgr, msg);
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
  case 0xcda630c4:
    OnAction_NotifyRespawnAudioSettingsRemoved(mgr, msg);
    break;
  case 0xf18d80b8:
    OnAction_NotifyRespawnAudioSettingsApplied(mgr, msg);
    break;
  }
}

void CPlayerTeleportGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CPlayerTeleportGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CPlayerTeleportGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (const CEntityGOC* const spawnPoint = CEntityGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_SpawnPoint)))) {
    mSpawnPoint = spawnPoint->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skSpawnPointInterface);
  }
}

void CPlayerTeleportGOC::SetSpawnSequence(CStateManager& mgr, bool in) {
  mgr.GameData()->SetInSpawnSequence(in);
  mInSpawnSequence = in;
}

void CPlayerTeleportGOC::PlayerFreeze(CStateManager& mgr) {
  if (Properties< SLdrPlayerTeleport >().x24_) {
    QueueScriptMsgs(skSE_PlayerFreeze, mgr);
    mPlayerFrozen = true;
  }
}

void CPlayerTeleportGOC::PlayerUnfreeze(CStateManager& mgr) {
  if (mPlayerFrozen) {
    QueueScriptMsgs(skSE_PlayerUnfreeze, mgr);
    mPlayerFrozen = false;
  }
}

void CPlayerTeleportGOC::CameraFreeze(CStateManager& mgr) {
  if (Properties< SLdrPlayerTeleport >().x25_) {
    QueueScriptMsgs(skSE_CameraFreeze, mgr);
    mCameraFrozen = true;
  }
}

void CPlayerTeleportGOC::CameraUnfreeze(CStateManager& mgr) {
  if (mCameraFrozen) {
    QueueScriptMsgs(skSE_CameraUnfreeze, mgr);
    mCameraFrozen = false;
  }
}

inline void CPlayerTeleportGOC::AudioFreeze() {
  CAudioManager::SetListenerFrozen(true);
  mAudioFrozen = true;
}

inline void CPlayerTeleportGOC::AudioUnfreeze() {
  CAudioManager::SetListenerFrozen(false);
  mAudioFrozen = false;
}

inline void CPlayerTeleportGOC::PauseFreeze(CStateManager& mgr) {
  if (!mPauseHeld) {
    mgr.GameInstanceState()->PauseState().RequestPause();
    mPauseHeld = true;
  }
}

inline void CPlayerTeleportGOC::PauseUnfreeze(CStateManager& mgr) {
  if (mPauseHeld) {
    mgr.GameInstanceState()->PauseState().ReleasePause();
    mPauseHeld = false;
  }
}

void CPlayerTeleportGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (mInSpawnSequence) {
    SetSpawnSequence(mgr, false);
  }
  if (mAudioFrozen) {
    AudioUnfreeze();
  }
  PauseUnfreeze(mgr);
  PlayerUnfreeze(mgr);
  CameraUnfreeze(mgr);
}

void CPlayerTeleportGOC::OnAction_NotifyTeleportIntent(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mSpawnPoint != kInvalidUniqueId && (mState == kTS_Wait || mState == kTS_Idle)) {
    mTeleportRequested = true;
  }
}

void CPlayerTeleportGOC::OnAction_NotifyRespawnAudioSettingsApplied(CStateManager& mgr, const CScriptMsg& msg) {
  mAudioSettingsApplied = true;
}

void CPlayerTeleportGOC::OnAction_NotifyRespawnAudioSettingsRemoved(CStateManager& mgr, const CScriptMsg& msg) {
  mAudioSettingsRemoved = true;
}

void CPlayerTeleportGOC::Think(CStateManager& mgr, float dt) {
  const SLdrPlayerTeleport& properties = Properties< SLdrPlayerTeleport >();
  if (mTeleportRequested && mState == kTS_Idle) {
    mTeleportRequested = false;
    SetSpawnSequence(mgr, true);
    CameraFreeze(mgr);
    mAudioSettingsApplied = false;
    QueueScriptMsgs(skSE_AudioSettingsChange, mgr);
    mState = kTS_WaitForAudio;
    mTimeInState = 0.f;
    PauseFreeze(mgr);
  }
  if (mState == kTS_Idle) {
    return;
  }
  CGameInstanceState& instance = *mgr.GameInstanceState();
  if (!instance.GetTransitionState().IsAvailable()) {
    return;
  }
  mFadeTime = CMath::FastMax(mFadeTime - dt, 0.f);
  switch (mState) {
  case kTS_WaitForAudio: {
    mTimeInState += dt;
    const bool waited = !(mTimeInState < properties.mPlayerRespawnData.x0_) || !properties.mPlayerRespawnData.x10_;
    const bool applied = mAudioSettingsApplied;
    if (!mgr.GetGameInstanceState()->GetWantsToQuit() && applied && waited) {
      instance.TransitionRequests().OpenTransition(NGraphicalTransition::get_fadetoblack_id(), NGameFlow::kGFM_None);
      AudioFreeze();
      mFadeTime = properties.mPlayerRespawnData.xc_;
      QueueScriptMsgs(skSE_AudioSettingsChange, mgr);
      mState = kTS_FadeOut;
      mTimeInState = 0.f;
    }
    break;
  }
  case kTS_FadeOut: {
    mTimeInState += dt;
    const CDataEnumValue& fade = NGraphicalTransition::get_fadetoblack_id();
    if (instance.GetTransitionState().IsOpen() && instance.GetTransitionState().GetCurrent() == fade) {
      if (CEntityGOC* const player = mgr.GameData()->Player()) {
        player->QueueScriptMsg(CScriptMsg::Create(skSA_DeactivateGameObject, GetUniqueId(), player->GetUniqueId(),
                                                  rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
      }
      if (const CSpawnPointGOC* const spawnPoint =
              CSpawnPointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSpawnPoint))) {
        mgr.DisplayManager()->CameraManager()->GameCamera(mgr).TeleportCamera(
            spawnPoint->EntityGOC()->Placement().mTransform);
      }
      QueueScriptMsgs(skSE_Teleported, mgr);
      PlayerFreeze(mgr);
      mState = kTS_Spawn;
      mTimeInState = 0.f;
    }
    break;
  }
  case kTS_Spawn:
    CameraUnfreeze(mgr);
    mTimeInState += dt;
    if (CSpawnPointGOC* const spawnPoint = CSpawnPointGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSpawnPoint))) {
      spawnPoint->SetupSpawn(mgr, NSpawnPointGOC::ESpawnType(kTeleportSpawn));
    }
    if (mTimeInState >= Properties< SLdrPlayerTeleport >().x20_) {
      mState = kTS_FadeIn;
      mTimeInState = 0.f;
    }
    break;
  case kTS_FadeIn:
    instance.TransitionRequests().CloseCurrentTransition(false);
    AudioUnfreeze();
    mAudioSettingsRemoved = false;
    QueueScriptMsgs(skSE_FadeInStarted, mgr);
    mState = kTS_Wait;
    mTimeInState = 0.f;
    break;
  case kTS_Wait: {
    mTimeInState += dt;
    const CDataEnumValue& fade = NGraphicalTransition::get_fadetoblack_id();
    if (!(mTimeInState < Properties< SLdrPlayerTeleport >().x1c_)) {
      const bool open = instance.GetTransitionState().GetCurrent() == fade;
      PlayerUnfreeze(mgr);
      if (!open && mAudioSettingsRemoved) {
        PauseUnfreeze(mgr);
        SetSpawnSequence(mgr, false);
        QueueScriptMsgs(skSE_TeleportDone, mgr);
        mState = kTS_Idle;
        mTimeInState = 0.f;
      }
    }
    break;
  }
  default:
    break;
  }
}

COMPONENT_CONSTRUCT(CPlayerTeleportGOC)
COMPONENT_SIZE(CPlayerTeleportGOC)

#include "MetroidPrime/Components/CPlayerRespawnGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CPlayerSpawnTeleporterGOC.hpp"
#include "MetroidPrime/Components/CSpawnPointGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NGraphicalTransition.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerRespawn.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"

// The name is a guess.
static inline bool is_open(const NGameInstanceState::CGraphicalTransitionState& state, const CDataEnumValue& transition) {
  return state.IsOpen() && state.GetCurrent() == transition;
}

// The names are guesses.
static const NScriptMsg::EScriptAction kDeactivateGameObject = {0x49435456};
static const NScriptMsg::EScriptEvent skNoEvent = {0x0};
static const NScriptMsg::EScriptEvent skSE_ScreenCovering = {0x3f93581};
static const NScriptMsg::EScriptEvent skSE_Unloading = {0xf33a783f};
static const NScriptMsg::EScriptEvent skSE_Loading = {0xfd02edac};
static const NScriptMsg::EScriptEvent skSE_ScreenUncovering = {0x278c290b};
static const NScriptMsg::EScriptEvent skSE_Finished = {0x47d2cbc9};
static const NScriptMsg::EScriptEvent skSE_FreezePlayer = {0x65511b27};
static const NScriptMsg::EScriptEvent skSE_UnfreezePlayer = {0x27ea72c2};
static const NScriptMsg::EScriptEvent skSE_FreezeCamera = {0xc3d7ffb8};
static const NScriptMsg::EScriptEvent skSE_UnfreezeCamera = {0x9f479c};
static const NScriptMsg::EScriptEvent skSE_PlayerDied = {0x7000c991};
static const NScriptMsg::EScriptEvent skSE_Begins = {0xd261235b};
static const NScriptMsg::EScriptEvent skSE_AreasLoaded = {0x47fd09f3};
static const EGOComponentType skSpawnPoint = EGOComponentType(-0x15cf1f4f);
static const EGOComponentType skTeleporter = EGOComponentType(-0x6e90f8d1);

COMPONENT_CASTS_SOURCE(CPlayerRespawnGOC, 0x8c2ccfac)

COMPONENT_TYPE_SOURCE(CPlayerRespawnGOC, 0x8c2ccfac)

COMPONENT_INTERFACE_SOURCE(CPlayerRespawnGOC, 0x8c2ccfac)

void CPlayerRespawnGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3134bce4:
    OnAction_NotifyRespawnAudioFadeOutFinished(mgr, msg);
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
  case 0x4d110a44:
    OnAction_NotifyOfDemoLevel(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x88546902:
    OnAction_NotifyOfBuddyDeath(mgr, msg);
    break;
  case 0xaeae0e32:
    OnAction_NotifyRespawnAudioFadeInFinished(mgr, msg);
    break;
  case 0xb8e43dff:
    OnAction_NotifyOfPlayerDeath(mgr, msg);
    break;
  }
}

CPlayerRespawnGOC::CPlayerRespawnGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPlayerRespawnGOC::Think)
, mBeginFrameSlot(*this, &CPlayerRespawnGOC::BeginFrameNotifyHandler)
, mState(kS_None)
, mAreaState(kAS_None)
, mTime(0.f)
, mCoverTime(0.f)
, mUncoverDelay(0.f)
, mCoverDelay(0.f)
, mSpawnPoint(kInvalidEditorId)
, mTeleporter(CGuid::skInvalidGuidBase)
, mTeleportArea(gkInvalidAssetId)
, mArea(gkInvalidAssetId)
, mKind(kK_Reload)
, x11c_(5000.f)
, mUnloadRooms(false)
, mUnloadAnything(true)
, mPlayerFrozen(false)
, mCameraFrozen(false)
, mListenerFrozen(false)
, mPauseHeld(false)
, mRequested(false)
, mDemoLevel(false)
, mTellTeleporter(kTT_No)
, mAudioFadedOut(false)
, mAudioFadedIn(false) {
  // The game looks for it and does nothing with what it finds.
  const TSLdrVector< CGuid >& ids = Properties< SLdrPlayerRespawn >().x20_;
  rstl::find(ids.begin(), ids.end(), CGuid::skInvalidGuidBase);
}

CPlayerRespawnGOC::~CPlayerRespawnGOC() {}

void CPlayerRespawnGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mgr.GameData()->SetPlayerRespawnId(GetUniqueId());
}

void CPlayerRespawnGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeginFrame().Connect(mBeginFrameSlot);
  mBeginFrameSlot.SetActive(true);
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CPlayerRespawnGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CPlayerRespawnGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mBeginFrameSlot.Disconnect();
  mgr.GameData()->SetInSpawnSequence(false);
  if (mListenerFrozen) {
    CAudioManager::SetListenerFrozen(false);
    mListenerFrozen = false;
  }
  if (mPauseHeld) {
    mgr.GameInstanceState()->PauseState().ReleasePause();
    mPauseHeld = false;
  }
  mgr.GameData()->SetPlayerRespawnId(kInvalidUniqueId);
}

void CPlayerRespawnGOC::OnAction_NotifyOfPlayerDeath(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() || !CanBegin()) {
    return;
  }
  mRequested = true;
  if (Properties< SLdrPlayerRespawn >().x4e_) {
    mKind = kK_Stay;
    mSpawnPoint = mgr.GameData()->GetRespawnPoint().mId;
  } else {
    mKind = kK_Reload;
    QueueScriptMsgs(skSE_PlayerDied, mgr, msg.GetOriginator());
  }
}

void CPlayerRespawnGOC::OnAction_NotifyOfBuddyDeath(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() || !CanBegin()) {
    return;
  }
  mRequested = true;
  if (Properties< SLdrPlayerRespawn >().x4e_) {
    mKind = kK_Stay;
    mSpawnPoint = mgr.GameData()->GetRespawnPoint().mId;
  } else {
    mKind = kK_Reload;
  }
}

void CPlayerRespawnGOC::OnAction_NotifyOfDemoLevel(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && CanBegin()) {
    mRequested = true;
    mDemoLevel = true;
    mKind = kK_Reload;
  }
}

void CPlayerRespawnGOC::OnAction_NotifyRespawnAudioFadeOutFinished(CStateManager& mgr, const CScriptMsg& msg) {
  mAudioFadedOut = true;
}

void CPlayerRespawnGOC::OnAction_NotifyRespawnAudioFadeInFinished(CStateManager& mgr, const CScriptMsg& msg) {
  mAudioFadedIn = true;
}

void CPlayerRespawnGOC::BeginRoomTeleport(const CStateManager& mgr, CObjectId area, CGuid teleporter, float coverDelay,
                                          float uncoverDelay, bool unloadAnything, bool tellAtEnd) {
  if (!IsReallyActive() || !CanBegin()) {
    return;
  }
  const CObjectId& current = mgr.AreaManager()->GetCurrentAreaAssetId();
  mRequested = true;
  mKind = kK_RoomTeleport;
  mTeleporter = teleporter;
  mCoverDelay = coverDelay;
  mUncoverDelay = tellAtEnd ? uncoverDelay : 0.f;
  mUnloadAnything = unloadAnything;
  mTellTeleporter = tellAtEnd ? kTT_AtEnd : kTT_AtSpawn;
  mTeleportArea = area;
  const CObjectId parent = gpAreaPakManager->GetCommonParentRoomResourceId(current, area);
  if (parent == CObjectId::Invalid() || int(gpAreaPakManager->GetRoomTypeByResourceId(parent)) == 2) {
    mUnloadRooms = true;
  }
}

void CPlayerRespawnGOC::CameraFreeze(CStateManager& mgr) {
  if (Properties< SLdrPlayerRespawn >().x4d_) {
    QueueScriptMsgs(skSE_FreezeCamera, mgr);
    mCameraFrozen = true;
  }
}

void CPlayerRespawnGOC::CameraUnfreeze(CStateManager& mgr) {
  if (mCameraFrozen) {
    QueueScriptMsgs(skSE_UnfreezeCamera, mgr);
    mCameraFrozen = false;
  }
}

void CPlayerRespawnGOC::PlayerFreeze(CStateManager& mgr) {
  if (Properties< SLdrPlayerRespawn >().x4c_) {
    QueueScriptMsgs(skSE_FreezePlayer, mgr);
    mPlayerFrozen = true;
  }
}

void CPlayerRespawnGOC::PlayerUnfreeze(CStateManager& mgr) {
  if (mPlayerFrozen) {
    QueueScriptMsgs(skSE_UnfreezePlayer, mgr);
    mPlayerFrozen = false;
  }
}

void CPlayerRespawnGOC::MusicFadeOut(CStateManager& mgr, bool fade, float time) {
  if (fade) {
    mgr.MusicManager()->FadeOutAndPauseMusic(mgr, kInvalidUniqueId, nullptr);
  }
}

const CDataEnumValue& CPlayerRespawnGOC::GetRespawnTransitionId() const {
  return mDemoLevel && mKind != kK_Stay ? NGraphicalTransition::get_fadetoblack_id()
                                        : NGraphicalTransition::get_deathrespawn_id();
}

CPlayerSpawnTeleporterGOC* CPlayerRespawnGOC::GetDestTeleporterGOC(CStateManager& mgr) {
  if (mTeleporter == CGuid::skInvalidGuidBase) {
    return nullptr;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  const CEntityGOC* const entity =
      CEntityGOC::CastToConstPtr(objects.GetComponentById(objects.GetUniqueIdForEditorId(mTeleporter)));
  return entity != nullptr ? CPlayerSpawnTeleporterGOC::CastToPtr(
                                 objects.ComponentById(entity->GetFirstComponentByComponentType(skTeleporter)))
                           : nullptr;
}

void CPlayerRespawnGOC::Think(CStateManager& mgr, float dt) {
  if (mRequested && mState == kS_None) {
    mRequested = false;
    mgr.GameData()->SetInSpawnSequence(true);
    CameraFreeze(mgr);
    PlayerFreeze(mgr);
    mAudioFadedOut = false;
    QueueScriptMsgs(skSE_Begins, mgr);
    mTime = 0.f;
    mState = kS_CoverScreen;
    if (!mPauseHeld) {
      mgr.GameInstanceState()->PauseState().RequestPause();
      mPauseHeld = true;
    }
  }
  if (mState == kS_None) {
    return;
  }
  CGameInstanceState* const instance = mgr.GameInstanceState();
  if (!instance->GetTransitionState().IsAvailable() && mKind != kK_RoomTeleport) {
    return;
  }
  mCoverTime = CMath::FastMax(0.f, mCoverTime - dt);
  switch (mState) {
  case kS_CoverScreen: {
    mTime += dt;
    bool ready = mAudioFadedOut;
    if (mKind == kK_RoomTeleport) {
      if (mTime < mCoverDelay) {
        ready = false;
      }
    } else {
      const SLdrPlayerRespawnData& data = Properties< SLdrPlayerRespawn >().mPlayerRespawnData;
      ready = ready && (!(mTime < data.x0_) || !data.x10_);
    }
    if (mgr.GetGameInstanceState()->GetWantsToQuit() || !ready) {
      return;
    }
    if (mKind != kK_RoomTeleport) {
      instance->TransitionRequests().OpenTransition(GetRespawnTransitionId(), NGameFlow::EGameFlowMessages(-1));
    }
    CAudioManager::SetListenerFrozen(true);
    mListenerFrozen = true;
    mCoverTime = Properties< SLdrPlayerRespawn >().mPlayerRespawnData.xc_;
    QueueScriptMsgs(skSE_ScreenCovering, mgr);
    mTime = 0.f;
    mState = kS_WaitForCover;
    break;
  }
  case kS_WaitForCover: {
    mTime += dt;
    if (mKind != kK_RoomTeleport && instance->GetTransitionState().GetCurrent() == GetRespawnTransitionId() &&
        !is_open(instance->GetTransitionState(), GetRespawnTransitionId())) {
      return;
    }
    if (mTellTeleporter != kTT_AtSpawn) {
      if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
        QueueScriptMsg(CScriptMsg::Create(kDeactivateGameObject, GetUniqueId(), player->GetUniqueId(),
                                          rstl::rc_ptr< const SLdrActionPayload >(), skNoEvent));
      }
    }
    const CStateManagerObject& objects = mgr.GetObjectManager();
    if (const CSpawnPointGOC* const spawnPoint =
            CSpawnPointGOC::CastToConstPtr(objects.GetComponentById(objects.GetUniqueIdForEditorId(mSpawnPoint)))) {
      mgr.DisplayManager()->CameraManager()->GameCamera(mgr).TeleportCamera(
          spawnPoint->GetEntityGOC()->Placement().mTransform);
    }
    mTime = 0.f;
    if (mKind != kK_Stay) {
      QueueScriptMsgs(skSE_Unloading, mgr);
      mAreaState = kAS_BeginUnload;
      mState = kS_Unload;
    } else {
      mState = kS_Spawn;
    }
    break;
  }
  case kS_Unload: {
    const bool wait = mCoverTime > 0.f && mKind == kK_Reload;
    if (mgr.ObjectManager().UpdateLoadtimeProcessQueue(mgr, dt) || wait) {
      return;
    }
    QueueScriptMsgs(skSE_Loading, mgr);
    mTime = 0.f;
    mState = kS_Load;
    break;
  }
  case kS_Load:
    if (mAreaState != kAS_None) {
      return;
    }
    mTime = 0.f;
    if (mDemoLevel) {
      mgr.GameInstanceState()->GameFlowRequests().QueueGameFlowMessage(NGameFlow::EGameFlowMessages(10));
      mState = kS_WaitForGameFlow;
    } else {
      mState = kS_Spawn;
    }
    break;
  case kS_WaitForGameFlow:
    if (int(mgr.GetGameInstanceState()->GetGameFlowState()) != 5) {
      return;
    }
    mTime = 0.f;
    mState = kS_Spawn;
    break;
  case kS_Spawn: {
    CameraUnfreeze(mgr);
    CStateManagerObject& objects = mgr.ObjectManager();
    if (CSpawnPointGOC* const spawnPoint =
            CSpawnPointGOC::CastToPtr(objects.ComponentById(objects.GetUniqueIdForEditorId(mSpawnPoint)))) {
      spawnPoint->SetupSpawn(mgr, NSpawnPointGOC::ESpawnType(int(mDemoLevel)));
    }
    if (mTellTeleporter == kTT_AtSpawn) {
      GetDestTeleporterGOC(mgr)->QueueTeleporterReachedMsg(mgr);
      mTellTeleporter = kTT_No;
    }
    mTime = 0.f;
    mState = kS_UncoverScreen;
    break;
  }
  case kS_UncoverScreen:
    if (mKind != kK_RoomTeleport && instance->GetTransitionState().IsInTransition()) {
      instance->TransitionRequests().CloseCurrentTransition(false);
    }
    CAudioManager::SetListenerFrozen(false);
    mListenerFrozen = false;
    mAudioFadedIn = false;
    QueueScriptMsgs(skSE_ScreenUncovering, mgr);
    mTime = 0.f;
    mState = kS_WaitForUncover;
    break;
  case kS_WaitForUncover: {
    mTime += dt;
    bool done = mKind == kK_RoomTeleport || !(instance->GetTransitionState().GetCurrent() == GetRespawnTransitionId());
    if (Properties< SLdrPlayerRespawn >().x4c_) {
      if (mTime < Properties< SLdrPlayerRespawn >().x48_) {
        done = false;
      } else {
        PlayerUnfreeze(mgr);
      }
    }
    if ((mKind == kK_RoomTeleport && mTime < mUncoverDelay) || !done || !mAudioFadedIn) {
      return;
    }
    if (mTellTeleporter == kTT_AtEnd) {
      GetDestTeleporterGOC(mgr)->QueueTeleporterReachedMsg(mgr);
      mTellTeleporter = kTT_No;
      return; // the rest in the next frame
    }
    if (mPauseHeld) {
      mgr.GameInstanceState()->PauseState().ReleasePause();
      mPauseHeld = false;
    }
    mgr.GameData()->SetInSpawnSequence(false);
    QueueScriptMsgs(skSE_Finished, mgr);
    mTime = 0.f;
    mDemoLevel = false;
    mState = kS_None;
    break;
  }
  default:
    break;
  }
}

void CPlayerRespawnGOC::BeginFrameNotifyHandler(CStateManager& mgr, float dt) {
  static const CGameAreaManager::TRoomTypes skReloadTypes(0x383);
  static const CGameAreaManager::TRoomTypes skOtherTypes(0x381);
  CGameAreaManager::TRoomTypes types = mKind == kK_Reload ? skReloadTypes : skOtherTypes;
  if (mUnloadRooms) {
    types.Set(NGameArea::ERoomType(1), true);
  }
  if (!mUnloadAnything) {
    types = CGameAreaManager::TRoomTypes();
  }
  switch (mAreaState) {
  case kAS_BeginUnload: {
    CGameAreaManager& areas = *mgr.AreaManager();
    if (areas.HasAnyLoadingAreaByType(CGameAreaManager::TRoomTypes(~0u)) ||
        areas.HasAnyUnloadingAreasByType(CGameAreaManager::TRoomTypes(~0u))) {
      return;
    }
    if (mKind == kK_Reload) {
      mArea = mgr.GameData()->GetRespawnPoint().mArea;
      mSpawnPoint = mgr.GameData()->GetRespawnPoint().mId;
    } else {
      mArea = mTeleportArea;
      mSpawnPoint = CGuid::skInvalidGuidBase;
    }
    if (mArea == gkInvalidAssetId) {
      mArea = areas.GetCurrentAreaAssetId();
    }
    if (mUnloadAnything) {
      const rstl::ncrc_ptr< const CGameArea > global =
          areas.GetLoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
      areas.SetCurrentArea(mgr, global->GetId());
    }
    areas.BeginUnloadAreasByType(types, rstl::growable_reserved_vector< CObjectId, 4 >(), CGameAreaManager::kIP_No);
    mAreaState = kAS_Unload;
    break;
  }
  case kAS_Unload:
    if (mgr.ObjectManager().UpdateUnloadtimeProcessQueue(mgr, dt) ||
        mgr.AreaManager()->HasAnyActiveAreasByType(types, CGameAreaManager::kIP_No)) {
      return;
    }
    mUnloadRooms = false;
    mUnloadAnything = true;
    mAreaState = kAS_BeginLoad;
    break;
  case kAS_BeginLoad: {
    CGameAreaManager& areas = *mgr.AreaManager();
    if (areas.GetLoadedAreaByAssetId(mArea).get() == nullptr) {
      areas.BeginAreaLoad(mArea, EAreaLoadType(1));
    }
    mAreaState = kAS_Load;
    break;
  }
  case kAS_Load: {
    CGameAreaManager& areas = *mgr.AreaManager();
    const rstl::ncrc_ptr< CGameArea > area = areas.LoadedAreaByAssetId(mArea);
    if (area.get() != nullptr) {
      areas.SetCurrentArea(mgr, area->GetId());
      mAreaState = kAS_Neighbors;
    }
    break;
  }
  case kAS_Neighbors: {
    CGameAreaManager& areas = *mgr.AreaManager();
    if (areas.IsAreaAndNeighborAreaLoaded(areas.GetCurrentAreaId())) {
      QueueScriptMsgs(skSE_AreasLoaded, mgr);
      mAreaState = kAS_None;
    }
    if (mKind != kK_RoomTeleport) {
      return;
    }
    const CStateManagerObject& objects = mgr.GetObjectManager();
    const TUniqueId id =
        GetDestTeleporterGOC(mgr)->FindLinkedObject(objects, CPlayerSpawnTeleporterGOC::GetSpawnPointLink());
    if (id == TUniqueId(~0u)) {
      return;
    }
    if (const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(objects.GetComponentById(id))) {
      if (const CSpawnPointGOC* const spawnPoint = CSpawnPointGOC::CastToConstPtr(
              objects.GetComponentById(entity->GetFirstComponentByComponentType(skSpawnPoint)))) {
        mSpawnPoint = spawnPoint->GetInstanceData().mEditorId;
      }
    }
    break;
  }
  default:
    break;
  }
}

COMPONENT_CONSTRUCT(CPlayerRespawnGOC)
COMPONENT_SIZE(CPlayerRespawnGOC)

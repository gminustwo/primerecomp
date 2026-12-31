#include "MetroidPrime/CStateManagerGameData.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "MetroidPrime/CBGMManager.hpp"
#include "MetroidPrime/CCombatStateManager.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/CLightHintManager.hpp"
#include "MetroidPrime/CPerformanceHintManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CVolumetricFogManager.hpp"
#include "MetroidPrime/CWindManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Components/CPlayerDeathFallGOC.hpp"
#include "MetroidPrime/Components/CPlayerRespawnGOC.hpp"
#include "MetroidPrime/Components/CSpawnPointGOC.hpp"
#include "MetroidPrime/Components/CToneSelectorHintGOC.hpp"
#include "MetroidPrime/IStateManagerGameLogic.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGraphicalTransition.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/SLdrToneSelectorHint.hpp"
#include "rstl/algorithm.hpp"

CStateManagerGameData::CCinematicSkipOptions::CCinematicSkipOptions()
: mMinTime(2.f)
, mConfirmTime(0.f)
, mTellInstanceState(false)
, mAskFirst(false)
, mAskEvent(NScriptMsg::skNoEvent)
, mNotConfirmedEvent(NScriptMsg::skNoEvent)
, mSkippedEvent(NScriptMsg::skNoEvent) {}

CStateManagerGameData::CCinematicSkipOptions::CCinematicSkipOptions(
    float minTime, EUseGraphicalTransition transition, EDisplayPrompt prompt, float confirmTime,
    NScriptMsg::EScriptEvent askEvent, NScriptMsg::EScriptEvent notConfirmedEvent,
    NScriptMsg::EScriptEvent skippedEvent)
: mMinTime(minTime > 0.f ? minTime : 2.f)
, mConfirmTime(confirmTime)
, mTellInstanceState(transition == kUGT_Yes)
, mAskFirst(prompt == kDP_Yes)
, mAskEvent(askEvent)
, mNotConfirmedEvent(notConfirmedEvent)
, mSkippedEvent(skippedEvent) {}

CStateManagerGameData::CStateManagerGameData(CStateManager& mgr)
: mPlayer(nullptr)
, x20_(kInvalidUniqueId)
, mGibManagerId(kInvalidUniqueId)
, mRuleSetManagerId(kInvalidUniqueId)
, mBuddyId(kInvalidUniqueId)
, mCreaturePositioningManagerId(kInvalidUniqueId)
, mCollisionAvoidanceManagerId(kInvalidUniqueId)
, mSurfaceTime(0.f)
, mRenderTime(0.f)
, x80_(0.f)
, mTimeWithoutInput(0.f)
, mLevelStartTime(0.f)
, mPausedTimeWithoutInput(0.f)
, mGlobalSpinTime(0.f)
, mInSpawnSequence(false)
, mCheckpointId(kInvalidUniqueId)
, mCheckpointIndex(-1)
, mRespawnBreaks(0)
, mPlayerDeathFallId(kInvalidUniqueId)
, mPlayerRespawnId(kInvalidUniqueId)
, mRespawnPoint{kInvalidEditorId, CObjectId::Invalid()}
, mDeathFallSpawnPoint{kInvalidEditorId, CObjectId::Invalid()}
, mDeathFallOverrideSpawnPoint{kInvalidEditorId, CObjectId::Invalid()}
, mBuddyRespawnPoint(kInvalidEditorId)
, mDeathFallDamage(0.f)
, mCinematicSkipObjectId(kInvalidUniqueId)
, mCombatStateManager(NEW CCombatStateManager)
, mWindManager(NEW CWindManager(mgr))
, mBGMManager(NEW CBGMManager)
, mLightHintManager(NEW CLightHintManager)
, mComponentSpatialLookupManager(NEW CComponentSpatialLookupManager(*mgr.AreaManager())) {
  typedef TFunctorR< void, CStateManager&, const float > TUpdate;
  mUpdateSlot = mgr.Signals().mBeginFrame.Connect(TUpdate(this, &CStateManagerGameData::Update));
  mAfterAllUpdatesSlot = mgr.Signals().mFrameEnded.Connect(TUpdate(this, &CStateManagerGameData::AfterAllUpdates));
  mAfterDisplayManagerUpdateSlot =
      mgr.Signals().mDisplayUpdated.Connect(TUpdate(this, &CStateManagerGameData::AfterDisplayManagerUpdate));
  mExternalData.SetupProxyWithoutGOC(mgr);
  for (int i = 0; i < 21; ++i) {
    mMusicChannelSlots[i] = CAudioManager::ConnectMusicChannelPlayed(
        i, TFunctorR< void, CAxalHandle& >(&mRetronomeRecorders[i], &CRetronomeRecorder::ListenToAxalHandle));
  }
}

void CStateManagerGameData::Update(CStateManager& mgr, float dt) {
  mSurfaceTime += dt;
  if (mSurfaceTime >= 5040.f) {
    mSurfaceTime -= 5040.f;
  }
  UpdateGlobalSpinTime(dt);
  for (int i = 0; i < 21; ++i) {
    mRetronomeRecorders[i].Update(mgr);
  }
  mCombatStateManager->Update(mgr, dt);
  mWindManager->Update(mgr, dt);
  mComponentSpatialLookupManager->Update(mgr);
  mBGMManager->Update(mgr, dt);
  if (mPerformanceHintManager.get() != nullptr) {
    mPerformanceHintManager->Update(mgr);
  }
}

void CStateManagerGameData::AfterAllUpdates(CStateManager& mgr, float dt) { mWindManager->AfterAllUpdates(mgr, dt); }

void CStateManagerGameData::AfterDisplayManagerUpdate(CStateManager& mgr, float dt) {
  if (mVolumetricFogManager.get() != nullptr) {
    mVolumetricFogManager->Update(mgr, dt);
  }
}

CStateManagerGameData::~CStateManagerGameData() {}

void CStateManagerGameData::UpdateGlobalSpinTime(float dt) {
  mGlobalSpinTime += dt;
  mGlobalSpinTime -= float(int(mGlobalSpinTime * 0.01f)) * 100.f;
}

void CStateManagerGameData::BeforeThink(CStateManager& mgr, float dt, float gameDt) {
  mRenderTime += dt;
  x80_ += gameDt;
  const CFinalInput& input = mgr.GetFinalInput();
  const bool anyInput = input.GetController() != nullptr && input.GetController()->CheckForInput(input.GetControllerIndex());
  if (ShouldTestForNoInput() && mgr.IsPaused()) {
    if (anyInput) {
      mPausedTimeWithoutInput = 0.f;
    } else {
      mPausedTimeWithoutInput += dt;
    }
  }
  CGameState& gameState = mgr.GameState();
  if (ShouldUpdateLevelPlayTime(mgr)) {
    gameState.SetTotalPlayTime(gameState.GetTotalPlayTime() + double(gameDt));
    if (ShouldTestForNoInput()) {
      if (anyInput) {
        mTimeWithoutInput = 0.f;
      } else {
        mTimeWithoutInput += dt;
      }
    }
  }
  UpdateDemoTimeouts(gameState);
  if (mLightHintManager.get() != nullptr) {
    mLightHintManager->BeforeThink(mgr);
  }
}

bool CStateManagerGameData::ShouldTestForNoInput() const {
  return RProductionFlags::gIsDemoVersion && RProductionFlags::gDemoVersion_NoInputResetTimeInSeconds > 0;
}

bool CStateManagerGameData::ShouldUpdateLevelPlayTime(const CStateManager& mgr) const {
  if (mgr.GetInitPhase() != CStateManager::kIP_Done || mgr.IsPaused()) {
    return false;
  }
  const CCameraManager& cameras = *mgr.DisplayManager()->GetCameraManager();
  if (!cameras.IsInCinematicCamera() || !cameras.GetCinematicCamera()->GetFlags().x0_) {
    cameras.GetGameCamera(mgr);
    const NGameInstanceState::CGraphicalTransitionState& transition = mgr.GetGameInstanceState()->GetTransitionState();
    if (!transition.IsOpen() && !(transition.GetCurrent() == NGraphicalTransition::get_deathrespawn_id())) {
      return mgr.GameLogic()->IsPlayerAlive(mgr);
    }
  }
  return false;
}

void CStateManagerGameData::UpdateDemoTimeouts(CGameState& gameState) {
  if ((ShouldTestForLevelTimeout() && int(gameState.GetTotalPlayTime() - double(mLevelStartTime)) >=
                                          RProductionFlags::gDemoVersion_InLevelResetTimeInSeconds) ||
      (ShouldTestForGameTimeout() &&
       int(gameState.GetTotalPlayTime()) >= RProductionFlags::gDemoVersion_InGameResetTimeInSeconds) ||
      (ShouldTestForNoInput() && int(mTimeWithoutInput) >= RProductionFlags::gDemoVersion_NoInputResetTimeInSeconds)) {
    gameState.GameInstanceState()->QuitGame(NGameInstanceState::kQR_Unknown4);
  }
}

void CStateManagerGameData::UpdateRenderState(CStateManager& mgr) {
  if (mVolumetricFogManager.get() != nullptr) {
    mVolumetricFogManager->UpdateRenderState(mgr);
  }
}

void CStateManagerGameData::Shutdown(CStateManager& mgr) {
  mComponentSpatialLookupManager->Shutdown(*mgr.AreaManager());
  mWindManager->Shutdown();
  mVolumetricFogManager.reset();
  mPerformanceHintManager.reset();
}

bool CStateManagerGameData::ShouldTestForLevelTimeout() const {
  return RProductionFlags::gIsDemoVersion && RProductionFlags::gDemoVersion_InLevelResetTimeInSeconds > 0;
}

bool CStateManagerGameData::ShouldTestForGameTimeout() const {
  return RProductionFlags::gIsDemoVersion && RProductionFlags::gDemoVersion_InGameResetTimeInSeconds > 0;
}

void CStateManagerGameData::SetAiTargetManagerId(TUniqueId id) { mAiTargetManagerIds.push_front(id); }

TUniqueId CStateManagerGameData::GetAiTargetManagerId() const { return mAiTargetManagerIds[0]; }

void CStateManagerGameData::RemoveAiTargetManagerId(const CStateManager& mgr, TUniqueId id) {
  const rstl::deque< TUniqueId >::iterator it =
      rstl::find(mAiTargetManagerIds.begin(), mAiTargetManagerIds.end(), id);
  if (it != mAiTargetManagerIds.end()) {
    mAiTargetManagerIds.erase(it);
  }
}

void CStateManagerGameData::SetFactionManagerId(TUniqueId id) { mFactionManagerIds.push_front(id); }

TUniqueId CStateManagerGameData::GetFactionManagerId() const { return mFactionManagerIds[0]; }

void CStateManagerGameData::RemoveFactionManagerId(const CStateManager& mgr, TUniqueId id) {
  const rstl::deque< TUniqueId >::iterator it = rstl::find(mFactionManagerIds.begin(), mFactionManagerIds.end(), id);
  if (it != mFactionManagerIds.end()) {
    mFactionManagerIds.erase(it);
  }
}

void CStateManagerGameData::SetLevelStartTimestamp(CStateManager& mgr) {
  mLevelStartTime = float(mgr.GameState().GetTotalPlayTime());
}

bool CStateManagerGameData::SetCurrentCheckpointId(TUniqueId id, int index) {
  if (mCheckpointIndex >= index) {
    return false;
  }
  mCheckpointId = id;
  mCheckpointIndex = index;
  return true;
}

void CStateManagerGameData::ClearCheckpointId(TUniqueId id) {
  if (mCheckpointId == id) {
    mCheckpointId = kInvalidUniqueId;
    mCheckpointIndex = -1;
  }
}

CPlayerDeathFallGOC* CStateManagerGameData::GetPlayerDeathFallGOC(CStateManager& mgr) {
  return CPlayerDeathFallGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPlayerDeathFallId));
}

CPlayerRespawnGOC* CStateManagerGameData::GetPlayerRespawnGOC(CStateManager& mgr) {
  return CPlayerRespawnGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPlayerRespawnId));
}

void CStateManagerGameData::SetPlayerRespawnPoint(const CSpawnPointGOC& spawnPoint) {
  SetPlayerRespawnPoint(spawnPoint.GetInstanceData().mEditorId, spawnPoint.EntityGOC()->GetAreaAssetId());
}

void CStateManagerGameData::SetPlayerRespawnPoint(const CGuid& spawnPoint, const CObjectId& area) {
  mRespawnPoint.mId = spawnPoint;
  mRespawnPoint.mArea = area;
}

void CStateManagerGameData::ClearPlayerRespawnPoint() { SetPlayerRespawnPoint(kInvalidEditorId, CObjectId::Invalid()); }

void CStateManagerGameData::SetPlayerDeathFallSpawnPoint(const CSpawnPointGOC& spawnPoint) {
  SetPlayerDeathFallSpawnPoint(spawnPoint.GetInstanceData().mEditorId, spawnPoint.EntityGOC()->GetAreaAssetId());
}

void CStateManagerGameData::SetPlayerDeathFallSpawnPoint(const CGuid& spawnPoint, const CObjectId& area) {
  mDeathFallSpawnPoint.mId = spawnPoint;
  mDeathFallSpawnPoint.mArea = area;
}

void CStateManagerGameData::ClearPlayerDeathFallSpawnPoint() {
  SetPlayerDeathFallSpawnPoint(kInvalidEditorId, CObjectId::Invalid());
}

void CStateManagerGameData::SetPlayerDeathFallOverrideSpawnPoint(const CStateManager& mgr,
                                                                 const CSpawnPointGOC& spawnPoint) {
  mDeathFallOverrideSpawnPoint.mId = spawnPoint.GetInstanceData().mEditorId;
  mDeathFallOverrideSpawnPoint.mArea = spawnPoint.EntityGOC()->GetAreaAssetId();
}

void CStateManagerGameData::ClearPlayerDeathFallOverrideSpawnPoint() {
  mDeathFallOverrideSpawnPoint.mId = kInvalidEditorId;
  mDeathFallOverrideSpawnPoint.mArea = CObjectId::Invalid();
}

void CStateManagerGameData::SetBuddyRespawnPoint(const CGuid& spawnPoint) { mBuddyRespawnPoint = spawnPoint; }

void CStateManagerGameData::AddPlayerRespawnBreak() { ++mRespawnBreaks; }

void CStateManagerGameData::RemovePlayerRespawnBreak() { --mRespawnBreaks; }

void CStateManagerGameData::SetCinematicSkipObject(TUniqueId id, const CCinematicSkipOptions& options) {
  mCinematicSkipObjectId = id;
  mCinematicSkipOptions = options;
}

void CStateManagerGameData::ClearCinematicSkipObject() {
  mCinematicSkipObjectId = kInvalidUniqueId;
  mCinematicSkipOptions = CCinematicSkipOptions();
}

rstl::single_ptr< ISlot > CStateManagerGameData::ConnectToDefaultRetronomeSignal(FRetronomeCallback callback,
                                                                                 float offset, ulong eventTypes) {
  return ConnectToMusicChannelRetronomeSignal(callback, NMusicManager::ERetronomeTrack(0), offset, eventTypes);
}

rstl::single_ptr< ISlot > CStateManagerGameData::ConnectToMusicChannelRetronomeSignal(
    FRetronomeCallback callback, NMusicManager::ERetronomeTrack track, float offset, ulong eventTypes) {
  if (track == NMusicManager::ERetronomeTrack(-1)) {
    return rstl::single_ptr< ISlot >();
  }
  return mRetronomeRecorders[track].ConnectListener(callback, offset, eventTypes);
}

void CStateManagerGameData::AddToneSelectorHint(const CToneSelectorHintGOC& hint) {
  rstl::vector< TUniqueId >& ids = mToneSelectorHints[static_cast< const SLdrToneSelectorHint& >(hint.GetProperties()).x8_];
  const TUniqueId id = hint.GetUniqueId();
  const rstl::vector< TUniqueId >::iterator it =
      rstl::lower_bound(ids.begin(), ids.end(), id, rstl::less< TUniqueId >());
  if (it == ids.end() || id < *it) {
    ids.insert(it, id);
  }
}

static inline bool EraseSorted(rstl::vector< TUniqueId >& ids, const TUniqueId& id) {
  const rstl::vector< TUniqueId >::iterator it =
      rstl::lower_bound(ids.begin(), ids.end(), id, rstl::less< TUniqueId >());
  if (it != ids.end() && !(id < *it)) {
    ids.erase(it);
    return true;
  }
  return false;
}

void CStateManagerGameData::RemoveToneSelectorHint(const CToneSelectorHintGOC& hint) {
  typedef rstl::map< rstl::string, rstl::vector< TUniqueId > > THints;
  const THints::iterator it = mToneSelectorHints.find(static_cast< const SLdrToneSelectorHint& >(hint.GetProperties()).x8_);
  if (it != mToneSelectorHints.end()) {
    EraseSorted(it->second, hint.GetUniqueId());
    if (it->second.empty()) {
      mToneSelectorHints.erase(it);
    }
  }
}

void CStateManagerGameData::RemoveToneSelectorHintById(const CToneSelectorHintGOC& hint) {
  typedef rstl::map< rstl::string, rstl::vector< TUniqueId > > THints;
  for (THints::iterator it = mToneSelectorHints.begin(); it != mToneSelectorHints.end(); ++it) {
    if (EraseSorted(it->second, hint.GetUniqueId())) {
      return;
    }
  }
}

CVolumetricFogManager& CStateManagerGameData::VolumetricFogManager() {
  if (mVolumetricFogManager.get() == nullptr) {
    mVolumetricFogManager.reset(NEW CVolumetricFogManager);
  }
  return *mVolumetricFogManager;
}

CPerformanceHintManager& CStateManagerGameData::PerformanceHintManager() {
  if (mPerformanceHintManager.get() == nullptr) {
    mPerformanceHintManager.reset(NEW CPerformanceHintManager);
  }
  return *mPerformanceHintManager;
}

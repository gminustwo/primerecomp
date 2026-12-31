#pragma once

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CRetronomeRecorder.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/NMusicManager.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "rstl/array.hpp"
#include "rstl/deque.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/map.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBGMManager;
class CCombatStateManager;
class CComponentSpatialLookupManager;
class CEntityGOC;
class CGameState;
class CLightHintManager;
class CParticleExternalData;
class CPerformanceHintManager;
class CPlayerDeathFallGOC;
class CPlayerRespawnGOC;
class CWindManager;
class CSpawnPointGOC;
class CVolumetricFogManager;
class CStateManager;
class CToneSelectorHintGOC;

// What the game keeps for all of its modes.
class CStateManagerGameData {
public:
  // How the player gets out of a cinematic. The names of the fields are guesses.
  struct CCinematicSkipOptions {
    enum EUseGraphicalTransition { kUGT_No, kUGT_Yes };
    enum EDisplayPrompt { kDP_No, kDP_Yes };

    CCinematicSkipOptions();
    CCinematicSkipOptions(float minTime, EUseGraphicalTransition transition, EDisplayPrompt prompt, float confirmTime,
                          NScriptMsg::EScriptEvent askEvent, NScriptMsg::EScriptEvent notConfirmedEvent,
                          NScriptMsg::EScriptEvent skippedEvent);

    float mMinTime;     // before the player can
    float mConfirmTime; // to press the button once more
    bool mTellInstanceState;
    bool mAskFirst;
    NScriptMsg::EScriptEvent mAskEvent;
    NScriptMsg::EScriptEvent mNotConfirmedEvent;
    NScriptMsg::EScriptEvent mSkippedEvent;
  };

  CStateManagerGameData(CStateManager& mgr);
  ~CStateManagerGameData();

  void Update(CStateManager& mgr, float dt);
  void AfterAllUpdates(CStateManager& mgr, float dt);
  void AfterDisplayManagerUpdate(CStateManager& mgr, float dt);
  void UpdateGlobalSpinTime(float dt);
  void BeforeThink(CStateManager& mgr, float dt, float gameDt);
  void UpdateRenderState(CStateManager& mgr);
  void Shutdown(CStateManager& mgr);
  bool ShouldTestForNoInput() const;
  bool ShouldTestForLevelTimeout() const;
  bool ShouldTestForGameTimeout() const;
  bool ShouldUpdateLevelPlayTime(const CStateManager& mgr) const;
  void UpdateDemoTimeouts(CGameState& gameState); // ends a demo version's game when its time is up
  void SetLevelStartTimestamp(CStateManager& mgr);

  void SetCinematicSkipObject(TUniqueId id, const CCinematicSkipOptions& options);
  void ClearCinematicSkipObject();
  CVolumetricFogManager& VolumetricFogManager(); // made when it is first asked for
  inline const CVolumetricFogManager* GetVolumetricFogManager() const { return mVolumetricFogManager.get(); } // the name is a guess

  void AddToneSelectorHint(const CToneSelectorHintGOC& hint);
  void RemoveToneSelectorHint(const CToneSelectorHintGOC& hint);
  void RemoveToneSelectorHintById(const CToneSelectorHintGOC& hint); // whatever its name is
  CPlayerDeathFallGOC* GetPlayerDeathFallGOC(CStateManager& mgr); // the result is a guess
  void SetPlayerDeathFallOverrideSpawnPoint(const CStateManager& mgr, const CSpawnPointGOC& spawnPoint);
  void SetAiTargetManagerId(TUniqueId id);
  TUniqueId GetAiTargetManagerId() const;
  void RemoveAiTargetManagerId(const CStateManager& mgr, TUniqueId id);
  void SetFactionManagerId(TUniqueId id);
  TUniqueId GetFactionManagerId() const;
  void RemoveFactionManagerId(const CStateManager& mgr, TUniqueId id);
  CPlayerRespawnGOC* GetPlayerRespawnGOC(CStateManager& mgr);
  bool SetCurrentCheckpointId(TUniqueId id, int index); // no if it was at that one or a later one
  void ClearCheckpointId(TUniqueId id);
  void SetPlayerRespawnPoint(const CSpawnPointGOC& spawnPoint);
  void SetPlayerRespawnPoint(const CGuid& spawnPoint, const CObjectId& area);
  void ClearPlayerRespawnPoint();
  void SetPlayerDeathFallSpawnPoint(const CSpawnPointGOC& spawnPoint);
  void SetPlayerDeathFallSpawnPoint(const CGuid& spawnPoint, const CObjectId& area);
  void ClearPlayerDeathFallSpawnPoint();
  void SetBuddyRespawnPoint(const CGuid& spawnPoint);
  void ClearPlayerDeathFallOverrideSpawnPoint();
  void AddPlayerRespawnBreak();
  void RemovePlayerRespawnBreak();
  rstl::single_ptr< ISlot > ConnectToDefaultRetronomeSignal(FRetronomeCallback callback, float offset,
                                                            ulong eventTypes);
  rstl::single_ptr< ISlot > ConnectToMusicChannelRetronomeSignal(FRetronomeCallback callback,
                                                                 NMusicManager::ERetronomeTrack track, float offset,
                                                                 ulong eventTypes);
  CPerformanceHintManager& PerformanceHintManager(); // made when it is first asked for
  inline void SetPlayerRespawnId(TUniqueId id) { mPlayerRespawnId = id; }

  // The game inlines these; the names are guesses.
  inline const CEntityGOC* GetPlayer() const { return mPlayer; }
  inline CEntityGOC* Player() { return mPlayer; }
  inline void SetPlayer(CEntityGOC* player) { mPlayer = player; }
  inline const CCombatStateManager* GetCombatStateManager() const { return mCombatStateManager.get(); }
  inline TUniqueId& CollisionAvoidanceManagerId() { return mCollisionAvoidanceManagerId; }
  inline CCombatStateManager* CombatStateManager() const { return mCombatStateManager.get(); }
  inline CComponentSpatialLookupManager* GetComponentSpatialLookupManager() const {
    return mComponentSpatialLookupManager.get();
  }
  inline CBGMManager* GetBGMManager() const { return mBGMManager.get(); }
  inline TUniqueId GetCinematicSkipObjectId() const { return mCinematicSkipObjectId; }
  inline const CCinematicSkipOptions& GetCinematicSkipOptions() const { return mCinematicSkipOptions; }
  inline CLightHintManager* GetLightHintManager() const { return mLightHintManager.get(); }
  inline TUniqueId GetRuleSetManagerId() const { return mRuleSetManagerId; }
  inline void SetRuleSetManagerId(TUniqueId id) { mRuleSetManagerId = id; }
  inline TUniqueId GetCurrentCheckpointId() const { return mCheckpointId; }
  inline TUniqueId GetCreaturePositioningManagerId() const { return mCreaturePositioningManagerId; }
  inline void SetCreaturePositioningManagerId(TUniqueId id) { mCreaturePositioningManagerId = id; }
  inline bool IsPlayerOnRespawnBreak() const { return mRespawnBreaks > 0; }
  inline void SetInSpawnSequence(bool in) { mInSpawnSequence = in; }
  struct SDeathFallSpawnPoint {
    CGuid mId;
    CObjectId mArea;
  };
  inline CWindManager* WindManager() { return mWindManager.get(); }
  inline bool IsInSpawnSequence() const { return mInSpawnSequence; }
  inline const SDeathFallSpawnPoint& GetRespawnPoint() const { return mRespawnPoint; }
  inline void SetPlayerDeathFallId(TUniqueId id) { mPlayerDeathFallId = id; }
  inline const SDeathFallSpawnPoint& GetDeathFallSpawnPoint() const { return mDeathFallSpawnPoint; }
  inline const SDeathFallSpawnPoint& GetDeathFallOverrideSpawnPoint() const { return mDeathFallOverrideSpawnPoint; }
  inline float GetDeathFallDamage() const { return mDeathFallDamage; }
  inline void SetDeathFallDamage(float damage) { mDeathFallDamage = damage; }
  inline float GetRenderTime() const { return mRenderTime; }
  inline float GetSurfaceTime() const { return mSurfaceTime; } // that of lava; the name is a guess
  inline TUniqueId GetBuddyId() const { return mBuddyId; }
  inline TUniqueId GetGibManagerId() const { return mGibManagerId; }
  inline void SetGibManagerId(TUniqueId id) { mGibManagerId = id; }
  // For effects that aren't on an object.
  inline const rstl::intrusive_ptr< CParticleExternalData >& GetParticleExternalData() const {
    return mExternalData.mData;
  }

private:
  rstl::single_ptr< ISlot > mUpdateSlot;
  rstl::single_ptr< ISlot > mAfterAllUpdatesSlot;
  rstl::single_ptr< ISlot > mAfterDisplayManagerUpdateSlot;
  CEntityGOC* mPlayer;
  TUniqueId x20_;
  TUniqueId mGibManagerId;
  TUniqueId mRuleSetManagerId;
  TUniqueId mBuddyId; // the creature that a cover point can be forced on; the name is a guess
  TUniqueId mCreaturePositioningManagerId;
  TUniqueId mCollisionAvoidanceManagerId;
  rstl::deque< TUniqueId > mAiTargetManagerIds; // the last one set comes first
  rstl::deque< TUniqueId > mFactionManagerIds;
  float mSurfaceTime;
  float mRenderTime;
  float x80_;                // the same in game time
  float mTimeWithoutInput;   // the names of these four are guesses
  float mLevelStartTime;
  float mPausedTimeWithoutInput;
  float mGlobalSpinTime;
  bool mInSpawnSequence; // guess
  TUniqueId mCheckpointId;
  int mCheckpointIndex;
  int mRespawnBreaks;
  TUniqueId mPlayerDeathFallId;
  TUniqueId mPlayerRespawnId; // the component that brings the player back
  SDeathFallSpawnPoint mRespawnPoint;
  SDeathFallSpawnPoint mDeathFallSpawnPoint;
  SDeathFallSpawnPoint mDeathFallOverrideSpawnPoint; // goes first when it is there
  CGuid mBuddyRespawnPoint;
  float mDeathFallDamage;
  TUniqueId mCinematicSkipObjectId;
  CCinematicSkipOptions mCinematicSkipOptions;
  rstl::array< CRetronomeRecorder, 21 > mRetronomeRecorders; // one for each music channel
  rstl::array< rstl::single_ptr< ISlot >, 21 > mMusicChannelSlots;
  rstl::map< rstl::string, rstl::vector< TUniqueId > > mToneSelectorHints; // sorted
  rstl::single_ptr< CCombatStateManager > mCombatStateManager;
  rstl::single_ptr< CWindManager > mWindManager;
  rstl::single_ptr< CBGMManager > mBGMManager;
  rstl::single_ptr< CVolumetricFogManager > mVolumetricFogManager;
  rstl::single_ptr< CLightHintManager > mLightHintManager;
  rstl::single_ptr< CPerformanceHintManager > mPerformanceHintManager;
  rstl::single_ptr< CComponentSpatialLookupManager > mComponentSpatialLookupManager;
  NEffectUtils::SExternalDataHelper mExternalData;

  friend struct SStateManagerGameDataLayout;
};

struct SStateManagerGameDataLayout {
  CHECK_OFFSETOF(CStateManagerGameData, mPlayer, 0x18);
  CHECK_OFFSETOF(CStateManagerGameData, mRuleSetManagerId, 0x28);
  CHECK_OFFSETOF(CStateManagerGameData, mRenderTime, 0x7c);
  CHECK_OFFSETOF(CStateManagerGameData, mDeathFallSpawnPoint, 0xcc);
  CHECK_OFFSETOF(CStateManagerGameData, mDeathFallDamage, 0x11c);
  CHECK_OFFSETOF(CStateManagerGameData, mCinematicSkipObjectId, 0x120);
  CHECK_OFFSETOF(CStateManagerGameData, mCinematicSkipOptions, 0x124);
  CHECK_OFFSETOF(CStateManagerGameData, mCombatStateManager, 0x748);
  CHECK_OFFSETOF(CStateManagerGameData, mBGMManager, 0x758);
  CHECK_OFFSETOF(CStateManagerGameData, mLightHintManager, 0x768);
  CHECK_OFFSETOF(CStateManagerGameData, mRetronomeRecorders, 0x140);
  CHECK_OFFSETOF(CStateManagerGameData, mToneSelectorHints, 0x728);
  CHECK_OFFSETOF(CStateManagerGameData, mComponentSpatialLookupManager, 0x778);
  CHECK_SIZEOF(CStateManagerGameData, 0x7b8);
  CHECK_OFFSETOF(CStateManagerGameData, mExternalData, 0x780);
};

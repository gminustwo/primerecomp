#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRespawn.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/ActorModuleData/CFSMData.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CGroupSpawnGOC;
class CStateManagerObject;
struct SLdrSpawnOverride;

// Makes an object come back after it is gone, away from the player, alone or with its group: a state machine asks all
// this. The names of the fields are guesses, most from the questions they answer.
class CRespawnGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRespawnGOC);

  CRespawnGOC(SGOComponentInfo& info);
  ~CRespawnGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_IsDead(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetFSM(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyLeashEnded(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceDespawn(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableGroupDespawn(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableGroupDespawn(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  bool SetSpawnGroup(TUniqueId group);

  void OverrideData(CStateManagerObject& objects, const SLdrSpawnOverride& data);

  void InitializeData(CStateManager& mgr);

  void SetUpFSM(CFiniteStateMachineInstance& machine);

  void ClearGroupState(CStateManager& mgr);

  bool ShouldUpdateFSM(const CStateManager& mgr) const;

  void NotifyDespawnedUpdate(CStateManager& mgr);

  void ConnectDespawnedUpdate(const TFunctorR< void, CStateManager& >& callback);

  void RequestTimeAtDespawn(const CStateManager& mgr, TUniqueId id);

  bool UseEncounterSystem(CStateManager& mgr, const CFSMProperties& properties) const;

  bool UseSpawn(CStateManager& mgr, const CFSMProperties& properties) const;

  bool UseDespawn(CStateManager& mgr, const CFSMProperties& properties) const;

  bool CanSpawnOnScreen(CStateManager& mgr, const CFSMProperties& properties) const;

  bool CanInitiallySpawnOnScreen(CStateManager& mgr, const CFSMProperties& properties) const;

  bool PlayerSpawnDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const;

  bool IsDead(CStateManager& mgr, const CFSMProperties& properties) const;

  bool RespawnTimeGood(CStateManager& mgr, const CFSMProperties& properties) const;

  bool DespawnDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const;

  bool FarDespawnDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const;

  bool DespawnTimeGood(CStateManager& mgr, const CFSMProperties& properties) const;

  bool RespawnAfterDespawn(CStateManager& mgr, const CFSMProperties& properties) const;

  bool RespawnAfterDeath(CStateManager& mgr, const CFSMProperties& properties) const;

  bool WaitForDespawnAfterDeath(CStateManager& mgr, const CFSMProperties& properties) const;

  bool RespectPlayerRespawnBreak(CStateManager& mgr, const CFSMProperties& properties) const;

  bool PlayerOnRespawnBreak(CStateManager& mgr, const CFSMProperties& properties) const;

  bool WaitForChildren(CStateManager& mgr, const CFSMProperties& properties) const;

  bool HasActiveChild(CStateManager& mgr, const CFSMProperties& properties) const;

  bool UseGroupSpawn(CStateManager& mgr, const CFSMProperties& properties) const;

  bool UseGroupDespawn(CStateManager& mgr, const CFSMProperties& properties) const;

  bool GroupSpawnAllowed(CStateManager& mgr, const CFSMProperties& properties) const;

  bool GroupDespawnAllowed(CStateManager& mgr, const CFSMProperties& properties) const;

  bool DespawnForced(CStateManager& mgr, const CFSMProperties& properties) const;

  bool DespawnFinished(CStateManager& mgr, const CFSMProperties& properties) const;

  bool IsPlayerAlive(CStateManager& mgr, const CFSMProperties& properties) const;

  bool IsOnScreen(CStateManager& mgr, const CFSMProperties& properties) const;

  bool IsInBonusRoom(CStateManager& mgr, const CFSMProperties& properties) const;

  bool WasRecentlyGenerated(CStateManager& mgr, const CFSMProperties& properties) const;

  bool PlayDespawnAnimationOffscreen(CStateManager& mgr, const CFSMProperties& properties) const;

  bool LeashDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const;

  bool FarLeashDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const;

  bool LeashTimeGood(CStateManager& mgr, const CFSMProperties& properties) const;

  bool CanLeash(CStateManager& mgr, const CFSMProperties& properties) const;

  bool PlayerInSameArea(CStateManager& mgr, const CFSMProperties& properties) const;

  bool LeashWhenPlayerLeavesArea(CStateManager& mgr, const CFSMProperties& properties) const;

  bool UsingMultiAreaPathFind(CStateManager& mgr, const CFSMProperties& properties) const;

  void ResetDespawnTimer(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void IncrementDespawnTimer(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void ResetRespawnTimer(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void IncrementRespawnTimer(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Deactivate(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Dead(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Activate(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Reset(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Delete(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void RequestGroupSpawn(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void RequestGroupDespawn(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void CancelGroupRequest(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void ClearGroupState(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Leash(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void IncrementLeashTimer(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void ResetLeashTimer(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Despawn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);

  const CVector3f& GetTranslationForDistanceChecks(const CStateManager& mgr, bool ofGroup) const;

  CAABox GetBoxForFrustumCheck(const CStateManager& mgr, bool ofGroup) const;

  float GetDistanceFromPlayerSquared(CStateManager& mgr) const;

  bool IsOnScreenAndVisible(const CStateManager& mgr) const;

  void Reset(CStateManager& mgr);

  void LeaveGroup(CStateManager& mgr);

  void DoneWithRespawn(TUniqueId id);

  static NScriptMsg::EScriptEvent GetDeActivateScriptEvent();

  static NScriptMsg::EScriptEvent GetActivateScriptEvent();
  inline void SetGroupDespawnAllowed(bool allowed) { mGroupDespawnAllowed = allowed; }
  inline void SetGroupSpawnAllowed(bool allowed) { mGroupSpawnAllowed = allowed; }
  inline bool IsSpawned() const { return mState == kS_Active; }
  inline const SLdrRespawn& GetData() const { return mData; }

  inline bool IsActive() const { return mState == kS_Active; }

private:
  TFrameSignal::slot mThinkSlot;

  enum EState { kS_Waiting, kS_Active, kS_Despawned, kS_Dead, kS_Deleted };

  // The game inlines these; the names are guesses.
  inline CGroupSpawnGOC* Group(CStateManager& mgr) const;
  inline float GetDistanceSquared(const CVector3f& from, const CVector3f& to) const;
  inline void SetOthersActive(CStateManager& mgr, NScriptMsg::EScriptAction action);

  SLdrRespawn mData; // its own copy, for whoever makes it can change some of it
  rstl::auto_ptr< CFSMData > mFSM;
  rstl::single_ptr< CFSMController > mController;
  rstl::vector< TFunctorR< void, CStateManager& > > mDespawnedCallbacks;
  rstl::vector< TUniqueId > mBusy; // those that still need time to go
  CVector3f mSpawnPosition;
  CVector3f mLeashPoint;
  CVector3f mLeashPosition;
  TUniqueId mGroup;
  TUniqueId mTouch;
  float mDespawnTimer;
  float mRespawnTimer;
  float mLeashTimer;
  EState mState;
  bool mIsDead;
  bool mGroupSpawnAllowed;
  bool mGroupDespawnAllowed;
  bool mDespawnForced;
  bool mDespawnFinished;
  bool mUseGroupSpawn;
  bool mUseGroupDespawn;
  bool mGroupDespawnEnabled;
  bool mHasPadding;
  bool mGenerated;
  bool mUseGroupPosition;
  bool mWasDespawned;
  bool mLeashing;
  bool mDespawning;
  bool mLeashToGroup;
};
CHECK_SIZEOF(CRespawnGOC, 0x180);

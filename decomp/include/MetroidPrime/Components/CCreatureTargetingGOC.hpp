#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/CContactResult.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NCreature.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/map.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class ITargetPriorityCriterion;
class ITargetSelector;
class CContactResult;
class CDamageInfo;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CLineOfSightGOC;
class CStateManagerObject;
class CSteeringGOC;
class CVector3f;
struct SLdrDataEnumValueActionPayload;
struct SLdrIntActionPayload;

class CCreatureTargetingGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureTargetingGOC);

  CCreatureTargetingGOC(SGOComponentInfo& info);
  ~CCreatureTargetingGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_EnableTargetingPlayer(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableTargeting(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceTargetPlayer(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableTargetingEnemyAI(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestoreDefaultTargetPrioritizationCriteria(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableTargeting(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableTargetingPlayer(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableTargetingEnemyAI(CStateManager& mgr, const CScriptMsg& msg);

  void ConnectOnTargetChanged(const TFunctorR< void, CStateManager&, const TUniqueId >& callback);
  const CEntityGOC* GetTargetEntityGOC(const CStateManager& mgr) const;
  bool HasFactionResponseToTarget(const CStateManager& mgr, NFaction::EResponse response) const;
  inline bool GetXc79() const { return mHasTarget; }   // the name is from before its meaning was known
  int GetScriptedOverridePriority(TUniqueId id) const; // what the numbers mean is unknown

  // The game inlines these; the names are guesses.
  inline TUniqueId GetTargetId() const { return mTargetId; }
  inline const rstl::vector< TUniqueId >& GetLinkedTargets() const { return mLinkedTargets; } // the game inlines it
  inline TUniqueId GetLastAttackerId() const { return mLastAttackerId; }
  inline float GetTimeSinceDamaged() const { return mTimeSinceDamaged; }
  inline float GetTimeSinceAttacked() const { return mTimeSinceAttacked; }
  inline float GetTimeInCombat() const { return mTimeInCombat; }
  inline float GetTimeWithoutTarget() const { return mTimeWithoutTarget; }
  inline bool IsPathObstructed(TUniqueId target) const {
    return mObstructedTargets.find(target) != mObstructedTargets.end();
  }

  void FindLinkedTargetObjects(const CStateManagerObject& objects, rstl::vector< TUniqueId >& found) const;
  void ConnectCanSelectNewTarget(const TFunctorR< const bool, const CStateManager& >& callback);
  bool TargetIsPlayer(const CStateManager& mgr) const;

  struct SBroadcast { // what another creature said it does
    NCreature::EBroadcastAction mAction;
    TUniqueId mEntityId;
  };
  static const TContactTypes skAlertingContactTypes;

  // The game inlines these too.
  inline const rstl::reserved_vector< SBroadcast, 5 >& GetBroadcasts() const { return mBroadcasts; }
  inline const CDataEnumBitField& GetTargetTypes() const { return mTargetTypes; }
  inline const rstl::reserved_vector< CContactResult, 5 >& GetContacts() const { return mContacts; }
  void OnAction_EnableTargetingType(CStateManager& mgr, const CScriptMsg& msg,
                                    const SLdrDataEnumValueActionPayload& payload);
  void OnAction_DisableTargetingType(CStateManager& mgr, const CScriptMsg& msg,
                                     const SLdrDataEnumValueActionPayload& payload);
  void OnAction_UseAlternateTargetPrioritizationCriteria(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrIntActionPayload& payload);
  void Think(CStateManager& mgr, float dt);
  void CacheOptionalComponents(const CStateManager& mgr);
  void ConnectCreatureFunctors(CStateManager& mgr);
  void HandlePlayerDeathfallRespawn(CStateManager& mgr, const CVector3f& position);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void HandleOtherCreatureAction(CStateManager& mgr, TUniqueId id, NCreature::EBroadcastAction action);
  void HandleDamaged(CStateManager& mgr, const rstl::array< float, 5 >& damage, float x3, TUniqueId attacker,
                     const CDamageInfo& info, TUniqueId x6);
  void HandleNotDamagedByHit(CStateManager& mgr);
  void HandleNotDamagedByPlayerHit(CStateManager& mgr);
  void ProcessContact(CStateManager& mgr, const CContactResult& contact);
  const CEntityGOC* const GetHeadTrackingTarget(const CStateManager& mgr) const;
  const TUniqueId GetTargetEntityGOCId(const CStateManager& mgr) const;
  bool HasAcquiredTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsLosingTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasLostTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasPotentialTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool TargetIsInLiquid(CStateManager& mgr, const CFSMProperties& properties) const;
  bool TargetIsPlayer(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsTargetingEnabled(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsTargetDistanceWithin(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasSightOfTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasSightOfTarget(const CStateManager& mgr, float time) const;
  bool HasLostSightOfTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool RecentlyAttackedByTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  void ForgetTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ForgetTarget(CStateManager& mgr);
  void SetTargetingEnabled(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetTargetingEnabled(CStateManager& mgr, bool enabled);
  void ForceTargetPlayer(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ForceTargetPlayer(CStateManager& mgr);
  void ForceSwitchToBestTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ForceSwitchToBestTarget(CStateManager& mgr);
  void OverrideTargetLockTimer(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetPathToTargetObstructed(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetPathToTargetObstructed(CStateManager& mgr);
  void SetPathToTargetClear(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetPathToTargetClear();
  void ConnectLineOfSightFunctor(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DisconnectLineOfSightFunctor(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetCanTargetPlayer(CStateManager& mgr, bool can);
  void UpdateCanTargetFlags(CStateManager& mgr);
  void UseAlternateTargetPrioritizationCriteria(CStateManager& mgr, uint index);
  void RestoreDefaultTargetPrioritizationCriteria(CStateManager& mgr);
  void CancelFindBestTargetRequest(CStateManager& mgr);
  void CancelUpdateTargetIsTargetableRequest(CStateManager& mgr);
  void NotifyOnTargetChanged(CStateManager& mgr);
  void ResetFrameVariables();
  void UpdateScriptedOverrides(const CStateManager& mgr);
  bool IsInValidState(const CStateManager& mgr, const CEntityGOC& entity) const;
  bool IsTargetable(const CStateManager& mgr, const CEntityGOC& entity) const;
  bool IsTargetable(const CStateManager& mgr, const ITargetSelector& selector, const CEntityGOC& entity) const;
  void UpdateForgetTimer(const CStateManager& mgr, bool targetable, float dt);
  void UpdateLockTimer(float dt);
  TUniqueId GetTargetIdForPlayerTarget(const CStateManager& mgr, const CEntityGOC& player) const;
  void SetTarget(CStateManager& mgr, const TUniqueId& id);
  bool CanSelectNewTarget(const CStateManager& mgr) const;
  bool CanExecuteFindBestTargetRequest(const CStateManager& mgr) const;
  TUniqueId FindBestTarget(const CStateManager& mgr);
  bool HasTargetEntityGOC(const CStateManager& mgr) const;
  CEntityGOC* TargetEntityGOC(CStateManager& mgr) const;
  const CEntityGOC* GetBaseTargetForNavigationEntityGOC(const CStateManager& mgr) const;
  CEntityGOC* BaseTargetForNavigationEntityGOC(CStateManager& mgr) const;
  bool CanTargetPlayer() const;
  bool IsTargetable_SimpleConditions(const CStateManager& mgr, const CEntityGOC& entity) const;
  bool HasAnyFaction(const CStateManager& mgr, const CEntityGOC& entity) const;
  bool IsTargetable_TargetSelectors(const CStateManager& mgr, const CEntityGOC& entity) const;
  const NActorTargeting::TPossibleTargets& CalculatePossibleTargetsList(const CStateManager& mgr);
  void BuildPossibleTargetList(const CStateManager& mgr, NActorTargeting::TPossibleTargets& targets) const;
  void PrunePossibleTargetList(const CStateManager& mgr, NActorTargeting::TPossibleTargets& targets) const;
  void PrioritizeTargets(const CStateManager& mgr, NActorTargeting::TPossibleTargets& targets) const;
  void PrioritizeTarget(const CStateManager& mgr, NActorTargeting::SPossibleTarget& target) const;
  void ForceSetTarget(CStateManager& mgr, const TUniqueId& id);
  void ResetAllScriptedOverrides();
  void SetScriptedOverridePriority(TUniqueId id, NActorTargeting::EScriptedOverridePriority priority);
  void GatherTargetsForLineOfSight(const CStateManager& mgr,
                                   rstl::growable_reserved_vector< TUniqueId, 32 >& targets) const;
  const CLineOfSightGOC* GetLineOfSightGOC(const CStateManager& mgr) const;
  void SendTargetingScriptEvents(CStateManager& mgr);
  const rstl::vector< rstl::ncrc_ptr< ITargetPriorityCriterion > >*
  GetAlternateTargetPriorityCriteria(uint index) const;
  void HandleLockOnTargetChanged(CStateManager& mgr, rstl::optional_object< TUniqueId > target,
                                 rstl::optional_object< TUniqueId > previous);
  void OnPlayerMountedStateChanged(CStateManager& mgr, bool mounted);
  void RememberRecentTarget(const CStateManager& mgr, TUniqueId id);
  bool IsTargetAlive(const CStateManager& mgr) const;
  TUniqueId GetMostRecentTargetEntityGOCId(float time) const;
  void ConnectDefaultLineOfSightFunctor(CStateManager& mgr);
  void DisconnectDefaultLineOfSightFunctor(CStateManager& mgr);
  const CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;

private:
  typedef rstl::vector< rstl::ncrc_ptr< ITargetPriorityCriterion > > TCriteria;
  struct SRecentTargetInfo { // the names of the fields are guesses
    CVector3f mPosition;
    float mTime; // since it was the target
  };
  struct SScriptedOverride { // as well
    TUniqueId mId;
    NActorTargeting::EScriptedOverridePriority mPriority;
  };
  typedef rstl::fixed_allocator< 5, 40 > TObstructedAllocator;
  typedef rstl::map< TUniqueId, uint, rstl::less< TUniqueId >, TObstructedAllocator > TObstructedTargets;
  typedef rstl::fixed_allocator< 5, 48 > TRecentAllocator;
  typedef rstl::map< TUniqueId, SRecentTargetInfo, rstl::less< TUniqueId >, TRecentAllocator > TRecentTargets;

  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< ISlot > mPlayerRespawnConnection;
  TUniqueId mLineOfSightId;
  TUniqueId mSteeringId;
  rstl::vector< rstl::ncrc_ptr< ITargetSelector > > mSelectors;
  TCriteria mDefaultCriteria;
  rstl::vector< TCriteria > mAlternateCriteria;
  const TCriteria* mCriteria; // those in use
  TUniqueId mTargetId;
  TUniqueId mLockOnTargetId; // what the player who rides it has locked on to
  TUniqueId mLastAttackerId;
  rstl::reserved_vector< SBroadcast, 5 > mBroadcasts;
  rstl::vector< TFunctorR< void, CStateManager&, const TUniqueId > > mTargetChanged;
  rstl::vector< TFunctorR< const bool, const CStateManager& > > mCanSelectNewTarget;
  NActorTargeting::TPossibleTargets mPossibleTargets;
  TObstructedTargets mObstructedTargets; // and in which frame that was found
  TObstructedAllocator::memory mObstructedMemory;
  TRecentTargets mRecentTargets;
  TRecentAllocator::memory mRecentMemory;
  rstl::vector< TUniqueId > mLinkedTargets;
  CDataEnumBitField mTargetTypes;
  CDataEnumBitField mFactions;
  NScriptMsg::EScriptEvent mTargetLostEvent; // tells what kind of target it was
  rstl::optional_object< CAITaskRequest > mFindRequest;
  rstl::optional_object< CAITaskRequest > mUpdateRequest;
  rstl::reserved_vector< CContactResult, 5 > mContacts;
  rstl::vector< SScriptedOverride > mScriptedOverrides;
  float mLockTimer;   // it stays with its target for so long
  float mForgetTimer; // and forgets one that it can't have after so long
  float mTimeWithoutTarget;
  float mTimeSinceDamaged;
  float mTimeSinceAttacked; // also when it did no damage
  float mTimeInCombat;
  bool mEnabled;
  bool mHasTarget;
  bool mTargetIsTargetable;
  bool mAcquiredTarget;
  bool mLostTarget;
  bool mTargetIsHostile;
  bool mCanTargetPlayer;
  bool mCanTargetAI;
  bool mCanTargetProjectiles;
  char xc84_[0x3c];
};
CHECK_SIZEOF(CCreatureTargetingGOC, 0xcc0);

#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CSortedFunctor.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCreatureDamageHook.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCommonFunctors.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CDamageVulnerability.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureHealth.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/map.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDamageInfo;
class CAnimUserNotify;
class CContactResult;
class CDamageDescriptor;
class CFSMProperties;
class CFiniteStateMachineInstance;

namespace NCommonFunctors {
enum EChainResult : int;
}

namespace NResetObject {
class SResetContext;
}

class CAnimationControllerGOC;
class CCollisionLogicGOC;
class CColor4f;
class CCreatureMovementGOC;
class CDamageResult;
class CTakeDamageGOC;
struct SLdrDataEnumValueActionPayload;

class CCreatureHealthGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureHealthGOC);

  static const NScriptMsg::EScriptEvent skSE_Dead;

  CCreatureHealthGOC(SGOComponentInfo& info);
  ~CCreatureHealthGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DisableInvulnerability(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DieInstantly(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Die(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableInvulnerability(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestoreDefaultVulnerability(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  int GetMaxHealth() const;
  int GetHealthAsInt() const;
  bool IsDying() const;
  bool InstantKill(CStateManager& mgr);
  // The game inlines both; the names are guesses.
  inline void RestoreDefaultVulnerability() {
    mDamageVulnerability.RecalculateData(Properties< SLdrCreatureHealth >().mDamageVulnerability,
                                         CDamageVulnerability::kI_Reset);
  }
  inline CDamageVulnerability& DamageVulnerability() { return mDamageVulnerability; }
  void SetHealth(CStateManager& mgr, float health, bool notify);
  void UpdateIsDead();
  inline bool IsDead() const { return mDead; } // the name is a guess
  inline void SetInKnockback(bool on) { mInKnockback = on; }
  // What the rules ask about; the names are guesses.
  inline bool IsInKnockback() const { return mInKnockback; }
  inline bool GetX102c() const { return x102c_; }
  inline bool GetX102d() const { return x102d_; }
  inline bool GetX1032() const { return x1032_; }

  static const NScriptMsg::EScriptLink skSL_HealthPhases;
  void OnAction_UseAlternateVulnerability(CStateManager& mgr, const CScriptMsg& msg,
                                          const SLdrDataEnumValueActionPayload& payload);
  bool ApplyDamage(CStateManager& mgr, TUniqueId attacker, const CDamageInfo& damage, TUniqueId hit,
                   const rstl::optional_object< CDamageResult >& result); // whether it was applied

  CDamageResult GetDamageResult(const CStateManager& mgr, const CDamageInfo& damage,
                                const rstl::optional_object< CDamageResult >& result) const;

  enum EAdjustDamageResultPriority : int { kADRP_Unknown0 };

  typedef TFunctorR< const NCommonFunctors::EChainResult, const CStateManager&, CDamageResult& >
      TAdjustDamageResultCallback;

  typedef TFunctorR< const bool, const CDamageDescriptor& > TIsHurtByFunctorToDamageHookCallback;

  inline bool IsAlive() const; // the game inlines it, the name is a guess, as are those below

  const bool CanEvade() const;

  inline float GetHealth() const { return mHealth; }

  typedef rstl::fixed_allocator< 64, 40 > THitEffectAllocator;

  typedef rstl::map< CDataEnumValue, int, rstl::less< CDataEnumValue >, THitEffectAllocator > THitEffects;

  inline void UseVulnerability(uint index);

  inline void FindActionOnDeath(CStateManager& mgr);

  typedef TFunctorR< void, CStateManager&, const rstl::array< float, 5 >&, const float, const TUniqueId,
                     const CDamageInfo&, const TUniqueId >
      TDamagedCallback;

  typedef TFunctorR< void, CStateManager& > TNotDamagedByContactCallback;

  typedef TFunctorR< void, CStateManager& > TNotDamagedByPlayerContactCallback;

  typedef TFunctorR< void, CStateManager& > TDyingCallback;

  typedef TFunctorR< void, CStateManager& > TDeadCallback;

  typedef TFunctorR< void, CStateManager& > TDieScriptActionCallback;

  typedef TFunctorR< void, CStateManager& > TDieInstantlyScriptActionCallback;

  typedef TFunctorR< void, CStateManager& > TGenerateDeathEffectsCallback;

  typedef TFunctorR< void, CStateManager& > TKilledByPlayerCallback;
  bool CacheRequiredComponentIds(CStateManager& mgr);
  void CacheOptionalComponentIds();
  void InitializeHitEffectTables();
  void ConnectCreatureFunctors(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectDamaged(const TDamagedCallback& callback);
  void ConnectNotDamagedByContact(const TNotDamagedByContactCallback& callback);
  void ConnectNotDamagedByPlayerContact(const TNotDamagedByPlayerContactCallback& callback);
  void ConnectDying(const TDyingCallback& callback);
  void ConnectDead(const TDeadCallback& callback);
  void ConnectDieScriptAction(const TDieScriptActionCallback& callback);
  void ConnectDieInstantlyScriptAction(const TDieInstantlyScriptActionCallback& callback);
  void ConnectGenerateDeathEffects(const TGenerateDeathEffectsCallback& callback);
  void ConnectKilledByPlayer(const TKilledByPlayerCallback& callback);
  void ConnectAdjustDamageResult(const TAdjustDamageResultCallback& callback, EAdjustDamageResultPriority priority);
  void ResetModelColor(CStateManager& mgr);
  void SetIsDead(const bool dead);
  float GetDamageAmount(const CStateManager& mgr, const CDamageInfo& damage) const;
  void StartColorAdditive(CStateManager& mgr, const CColor4f& color, const float duration);
  void NotifyDamaged(CStateManager& mgr, const float health, const float before, const TUniqueId attacker,
                     const CDamageInfo& damage, const TUniqueId hit);
  void NotifyDying(CStateManager& mgr);
  bool GetKilledByPlayer(const CStateManager& mgr, const TUniqueId attacker, const CDamageInfo& damage) const;
  void NotifyKilledByPlayer(CStateManager& mgr);
  void StartHitEffect(CStateManager& mgr, const CDamageInfo& damage, const bool applied);
  void ApplyContactDamage(CStateManager& mgr, const CContactResult& contact, const CContactResult& other);
  bool IsDying(CStateManager& mgr, const CFSMProperties& properties) const;
  bool Die(CStateManager& mgr);
  bool IsHurtBy(const CDamageDescriptor& damage) const;
  bool CanReflect(const CDamageDescriptor& damage) const;
  void DeflectDamage(CStateManager& mgr, const CDamageInfo& damage);
  void UpdateIsDead(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void Dying(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void RequestCallbackFromGibManager(CStateManager& mgr, const TFunctorR< void, CStateManager& >& callback);
  void StartGib(CStateManager& mgr);
  void FinalizeDeath(CStateManager& mgr);
  void FinalizeDeath(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void NotifyDead(CStateManager& mgr);
  void NotifyGenerateDeathEffects(CStateManager& mgr);
  void Revive(CStateManager& mgr);
  void MakeVisible(CStateManager& mgr);
  void StartDeathEffect(CStateManager& mgr);
  void UpdateModelColor(CStateManager& mgr);
  void StartDamageFlash(CStateManager& mgr);
  void StartNoDamageFlash(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void SetAlternateDamageVulnerability(const uint index);
  void SetAlternateDamageVulnerability(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool IsDeadOrDying(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsDead(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsShielded(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInstantKill(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldStartGibs(CStateManager& mgr, const CFSMProperties& properties) const;
  void InstantKillSelf(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void DisableDeathEffects(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void RestoreScriptDataDamageVulnerability(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void Dead(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  const CTakeDamageGOC* GetTakeDamageGOC(const CStateManager& mgr) const;
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetCreatureMovementGOC(const CStateManager& mgr) const;
  const CCollisionLogicGOC* GetCollisionLogicGOC(const CStateManager& mgr) const;
  void HandleDie(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleUseAlternateDamageVulnerabilities(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleStopUsingAlternateDamageVulnerabilities(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleShieldEvents(CStateManager& mgr, const CAnimUserNotify& notify);
  void ConnectIsHurtByFunctorToDamageHook(const TIsHurtByFunctorToDamageHookCallback& callback);

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< TDamagedCallback > mDamagedCallbacks;
  rstl::vector< TNotDamagedByContactCallback > mNotDamagedByContactCallbacks;
  rstl::vector< TNotDamagedByPlayerContactCallback > mNotDamagedByPlayerContactCallbacks;
  rstl::vector< TDyingCallback > mDyingCallbacks;
  rstl::vector< TDeadCallback > mDeadCallbacks;
  rstl::vector< TDieScriptActionCallback > mDieScriptActionCallbacks;
  rstl::vector< TDieInstantlyScriptActionCallback > mDieInstantlyScriptActionCallbacks;
  rstl::vector< TGenerateDeathEffectsCallback > mGenerateDeathEffectsCallbacks;
  rstl::vector< TKilledByPlayerCallback > mKilledByPlayerCallbacks;
  rstl::vector< CSortedFunctor< TAdjustDamageResultCallback > > mAdjustDamageResultCallbacks;
  TUniqueId mAnimationControllerId;
  TUniqueId mTakeDamageId;
  TUniqueId mMovementId;
  TUniqueId mGibManagerId;
  TUniqueId mCollisionLogicId;
  rstl::strong_ptr< CCreatureDamageHook > mDamageHook;
  CDamageVulnerability mDamageVulnerability;
  rstl::optional_object< CVector3f > mDyingPosition;
  THitEffects mHitEffects;
  THitEffectAllocator::memory mHitEffectMemory;
  rstl::array< int, 5 > mDamageTypeEffects;
  rstl::vector< TUniqueId > mDamageResponders;
  float mDamageMultiplier;
  CColor4f mFlashColor;
  float mFlashTime;
  float mHealth;
  int mLastDamageFrame;
  int mActionOnDeath;
  int x1014_;
  int mDeathEffect;
  int mDeflectEffect;
  int x1020_;
  bool mDead;
  bool x1025_;
  bool mInKnockback;
  bool mFlashes;
  bool mDeathEffectsEnabled;
  bool mNeedsPlayer;
  bool mOncePerFrame;
  bool mInvulnerable;
  bool x102c_;
  bool x102d_;
  bool mInstantKill;
  bool mStartGibs;
  bool x1030_;
  bool x1031_;
  bool x1032_;
  bool mShielded;
  char x1034_[0xc];
};
CHECK_SIZEOF(CCreatureHealthGOC, 0x1040);

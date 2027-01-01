#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CProjectileBouncer.hpp"
#include "MetroidPrime/CTerrainAlignment.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectile.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CApplyDamageGOC;
class CCollisionInfoList;
class CDynamicActorCollisionGOC;
class CPhysicsMotionState;
class ITouchableGOC;
struct SLdrDataEnumValueActionPayload;
struct SLdrRealActionPayload;

// What a weapon shoots: flies the way its motion says until it hits something or its time is up.
class CProjectileGOC final : public IProjectileGOC {
public:
  static const NScriptMsg::EScriptEvent skSE_BounceOriginatorIsOther;

  COMPONENT_CASTS(CProjectileGOC);

  CProjectileGOC(SGOComponentInfo& info);
  ~CProjectileGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  const CDynamicActorCollisionGOC* GetPhysicsGOC() const override;
  CDynamicActorCollisionGOC* PhysicsGOC() override;
  void ClearMover() override;
  rstl::rc_ptr< IProjectileMotion >& Mover() override;
  const rstl::rc_ptr< IProjectileMotion >& GetMover() const override;
  void AddIgnoreId(TUniqueId id) override;
  bool IsIgnoringEntity(TUniqueId id) const override;
  void ApplyDamage(CStateManager& mgr, TUniqueId id) override;
  const SDamagedEntities& GetDamagedEntities() const override;
  SDamagedEntities& DamagedEntities() override;
  void Explode(CStateManager& mgr) override;
  void EnteredLiquid(CStateManager& mgr, TUniqueId liquid) override;
  CVector3f GetOriginatorVelocity(NProjectile::EOriginatorVelocityOptions options, CVector3f direction) const override;
  CVector3f GetLinkedObjectVelocity(NProjectile::EOriginatorVelocityOptions options,
                                    CVector3f direction) const override;
  TUniqueId GetOriginatorEntityId() const override;
  const CVector3f& GetOriginatorPositionWR() const override;
  const CTransform4f& GetOriginatorRotation() const override;
  const CDamageInfo* GetDamageInfo() const override;
  const CApplyDamageGOC* GetTouchDamageGOC(const CStateManager& mgr) const override;
  CApplyDamageGOC* TouchDamageGOC(CStateManager& mgr) override;
  void Crash(CStateManager& mgr, TUniqueId id, const CCollisionMaterial* material,
             rstl::optional_object< CTransform4f > xf, NProjectile::EProjectileCollisionEntityTypeFilter filter,
             rstl::optional_object< CVector3f > point, rstl::optional_object< CUnitVector3f > normal) override;
  NScriptMsg::EScriptLink GetTargetLink() const override;
  NScriptMsg::EScriptLink GetMultiShotProjectilesLink() const override;
  float GetCurrentTime() const override;
  void SetRemainingLifetime(float time) override;
  bool CanBeEvaded() const override;
  bool IsWaitingForEndOfFlightEffect() const override;
  void EnableAutoRotation(bool enable) override;
  void OnAction_Explode(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestSecondaryMotion(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TeleportToOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearMover(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QuietDeath(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines this; the name is a guess.
  inline TUniqueId GetOriginatorId() const { return mOriginatorId; }
  void OnAction_SwitchToMotionType(CStateManager& mgr, const CScriptMsg& msg,
                                   const SLdrDataEnumValueActionPayload& payload);
  void OnAction_ModifyLifetimeByAmount(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);

  void Think(CStateManager& mgr, float dt);
  void UpdateEffect(const CStateManager& mgr, float dt);
  void AfterUpdatePhysics(CStateManager& mgr, float dt);
  void OnCinematicStart(CStateManager& mgr);
  void SwitchToMotionType(CStateManager& mgr, const CDataEnumValue& type);
  bool ShouldThink() const;
  void CollidedWith(CStateManager& mgr, CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list);
  void Touch(CStateManager& mgr, ITouchableGOC& own, ITouchableGOC& other);
  void SetCollisionMaterialsAndFilters(CStateManager& mgr);
  void CollisionResultCallback(const TPhysicsObjectId& id, const CCollisionInfoList& list, CCollisionInfoList& out,
                               const CPhysicsMotionState& state, void* const user);
  bool ShouldIgnoreContact(const CStateManager& mgr, TUniqueId id) const;
  void DamageResultCallback_Touch(CStateManager& mgr, const CDamageResult& result);
  void CollideDeath(CStateManager& mgr, TUniqueId id, const CCollisionMaterial* material,
                    NProjectile::EProjectileCollisionEntityTypeFilter filter, rstl::optional_object< CVector3f > point,
                    rstl::optional_object< CUnitVector3f > normal);
  CVector3f GetReferenceVelocity(NProjectile::EOriginatorVelocityOptions options, CVector3f direction,
                                 const CVector3f& velocity) const;
  void UpdateRidingPlatform(CStateManager& mgr);
  void EndFlight(CStateManager& mgr);
  void CreateFlightEffects(CStateManager& mgr);
  void UpdateColorFade(CStateManager& mgr);
  void SetColorEffect(CStateManager& mgr, IRenderMethod::EColorEffect effect, const CColor4f& color);
  void UpdateFlightEffectTransforms(const CTransform4f& xf, const CVector3f& scale);
  void BuildIgnoreIdList(CStateManager& mgr);
  void Create_SharedWithGenerationReset(CStateManager& mgr, TUniqueId originator);
  void SetupOriginator(CStateManager& mgr, TUniqueId id);
  void SetupLinkedObject(CStateManager& mgr);
  CVector3f CalculateReferenceVelocity(CStateManager& mgr, TUniqueId id) const;
  void EntityLoaded_SharedWithGenerationReset(CStateManager& mgr);
  void CreateTerrainAlignment(CStateManager& mgr);
  void SetLifetime(float time);
  void AreaEntitiesLoaded_SharedWithGenerationReset(CStateManager& mgr);
  void CreateInitialEffects(CStateManager& mgr);
  rstl::optional_object< CModelLightingData > GetLightingDataForExplosion(const CStateManager& mgr,
                                                                          const SLdrExplosionData& data) const;
  rstl::optional_object< CModelLightingData > GetLightingDataForFlightEffects(const CStateManager& mgr) const;
  void ModifyLifetimeByAmount(float amount);
  void UpdateEntityRotation(CStateManager& mgr);
  void CheckForCollidedWithMaterialType(CStateManager& mgr, const CDynamicActorCollisionGOC& collision,
                                        const CCollisionInfoList& list);
  void CheckForCollidedWithFilterPass(CStateManager& mgr, const CDynamicActorCollisionGOC& collision,
                                      const CCollisionInfoList& list);
  const SLdrProjectileCollisionResponseData*
  GetCollisionResponseData(NProjectile::EProjectileCollisionEntityTypeFilter filter) const;
  bool ShouldWaitForEndOfFlightEffect();
  void SetWaitForEndOfFlightEffect(CStateManager& mgr);
  void StopPhysics(CStateManager& mgr);
  void DamageResultCallback_Collision(CStateManager& mgr, const CDamageResult& result);
  float GetRemainingLifetime() const;
  void ModifyMaxTravelDistanceByAmount(float amount);
  void SetMaxTravelDistance(float distance);
  float GetRemainingTravelDistance() const;
  void SetRemainingTravelDistance(float distance);
  void DecrementLifetimeProtectionCount();

  inline const CVector3f& GetVelocity() const { return mVelocity; } // the name is a guess

private:
  typedef rstl::vector< rstl::single_ptr< CParticleGen > > TEffects;

  TFrameSignal::slot mThinkSlot;
  TRenderFrameSignal::slot mUpdateEffectSlot;
  rstl::single_ptr< ISlot > mTouchSlot;
  rstl::single_ptr< ISlot > mCollidedWithSlot;
  TFrameSignal::slot mAfterUpdatePhysicsSlot;
  TStateSignal::slot mCinematicStartSlot;
  TUniqueId x1c0_; // told to stop when it crashes
  CDynamicActorCollisionGOC* mPhysics;
  ITouchableGOC* mTouch;
  CApplyDamageGOC* mDamage;
  CDamageResult mDamageResult; // of the last collision
  SDamagedEntities mDamagedEntities;
  bool mWasActive;
  rstl::single_ptr< CProjectileBouncer > mBouncer;
  rstl::single_ptr< CProjectileBouncer > mNoDamageBouncer; // off what it can't hurt
  rstl::rc_ptr< IProjectileMotion > mMover;
  rstl::vector< rstl::rc_ptr< IProjectileMotion > > mMotions; // that it can switch to
  rstl::rc_ptr< IPhysicsMoverCollider > mMoverCollider;
  bool mMoverStarted;
  bool mWaitingForEndOfFlightEffect;
  bool mEnded;
  bool mIgnoresOriginator;
  CVector3f mVelocity;
  NEffectUtils::SExternalDataHelper mExternalData;
  TEffects mFlightEffects;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mFlightSound;
  CAudioHandle mFlightSoundHandle;
  float mFlightEffectDelay;
  bool mWaitsForLaunchEffect;
  TUniqueId mLaunchEffectId;
  float mCollisionDelay;
  float mCurrentTime;
  float mLifetime;
  float mLifetimeScale; // one by it
  bool mLimitsLifetimeChange;
  float mMaxLifetimeExtension;
  int mFrameCount;
  float mRotationTime;
  bool mRotates;
  bool mAutoRotation;
  bool mLimitsTravelDistance;
  float mTravelDistance;
  float mMaxTravelDistance;
  bool mLimitsTravelDistanceChange;
  float mMaxTravelDistanceExtension;
  int mLifetimeProtectionCount;
  CQuaternion mRotation;
  CVector3f mRotationSpeed; // degrees
  TUniqueId mOriginatorId;
  CVector3f mOriginatorVelocity;
  CVector3f mOriginatorPosition;
  CTransform4f mOriginatorRotation;
  CVector3f mLinkedObjectVelocity;
  float mScaleStart; // the part of its time before the size changes
  CVector3f mStartScale;
  CVector3f mEndScale;
  float mColorFadeInEnd;
  float mColorFadeInScale; // one by it
  float mColorFadeOutStart;
  rstl::vector< TUniqueId > mIgnoredIds; // sorted
  rstl::rc_ptr< ICollisionFilter > mCollisionFilter;
  rstl::rc_ptr< ICollisionFilter > mCollidedWithFilter;
  rstl::rc_ptr< ICollisionFilter > mTerrainFilter;
  rstl::single_ptr< CTerrainAlignment > mTerrainAlignment;
};
CHECK_SIZEOF(CProjectileGOC, 0x480);

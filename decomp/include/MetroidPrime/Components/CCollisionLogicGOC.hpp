#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CSortedFunctor.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CContactResultsManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CCharacterPrimitiveSet.hpp"
#include "MetroidPrime/CRuleStack.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NActorCollision.hpp"
#include "MetroidPrime/SClippingAvoidanceVolume.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CIncludeExcludeCollisionFilter;
class CAnimUserNotify;
class CAnimationControllerGOC;
class CCollisionInfoList;
class CCreatureMovementGOC;
class CDynamicActorCollisionGOC;
class CDamageInfo;
class CDamageResult;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CLiquidVolumeDataWrapper;
class CPhysicsMotionState;
class CPhysicsObject;
class CRuleSet;
class ICollisionFilter;
class ITouchableGOC;

namespace NDamageUtil {
struct SDamageParameters;
}
namespace NResetObject {
class SResetContext;
}

class CCollisionLogicGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCollisionLogicGOC);

  CCollisionLogicGOC(SGOComponentInfo& info);
  ~CCollisionLogicGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterThink(CStateManager& mgr, float dt);

  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void Reset(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void PostPhysicsUpdate(CStateManager& mgr, CDynamicActorCollisionGOC& collision, float dt);
  void CollidedWith(CStateManager& mgr, CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list);
  void SetFunctorsActive(bool active);
  void SelectContactRuleSet(CStateManager& mgr, uint index);
  void AddToCompositeCollisionBounds(CStateManager& mgr, const CAABox& bounds);
  void SetEnableCollisionHitEffect(const CStringCRC32& name, bool enable);
  bool ShouldTouch(const CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other);
  bool IsInIgnoreEntityIdList(TUniqueId id) const;
  void ResolveCollisionContact(CStateManager& mgr, const TPhysicsObjectId& id, ITouchableGOC& self,
                               const CCollisionInfoList& list, const CRuleSet& rules);
  CContactResultsManager::SRuleResults Touch(CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other,
                                             const CRuleSet& rules);
  bool ShouldUseContactZoneResult(const ITouchableGOC& other);
  bool ContactIsValid(const TUniqueId& id) const;

  void ConnectSetCollisionState(
      const TFunctorR< void, CStateManager&, const NActorCollision::ECollisionState >& callback);
  void SetCollisionState(CStateManager& mgr, NActorCollision::ECollisionState state);
  void SetBaseCollisionState(CStateManager& mgr, NActorCollision::ECollisionState state);
  void SetCollisionAndTouchState(CStateManager& mgr, NActorCollision::ECollisionState state);
  void SetSolidToNone(CStateManager& mgr);
  void RestoreCollisionMaterial(CStateManager& mgr);
  void RestoreDefaultCollisionFilter(CStateManager& mgr);
  void SetSingleIncludeFilter(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter);
  void ClearSingleIncludeFilter(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter);
  void SetSingleExcludeFilter(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter);
  void ClearSingleExcludeFilter(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter);
  void ConnectIsAllCollisionEnabled(const TFunctorR< const bool >& callback);
  bool IsAllCollisionEnabled() const;
  bool IsBaseCollisionEnabled() const;
  void DisableAvoidance(CStateManager& mgr);
  void EnableAvoidance(CStateManager& mgr);
  bool GetAvoidanceDisabled(CStateManager& mgr) const;
  void DisableInteraction(CStateManager& mgr);
  void DisableAllCollision(CStateManager& mgr);
  void EnableAllCollision(CStateManager& mgr);
  rstl::single_ptr< ISlot >
  ConnectForceObjectCallback(TFunctorR< void, CStateManager&, const TUniqueId& > callback);
  void NotifyForceObject(CStateManager& mgr, TUniqueId id) const;
  void SetCanInteractWithPlayers(CStateManager& mgr, bool can);
  void SetCanInteractWithAI(CStateManager& mgr, bool can);
  void SetCanInteractWithProjectiles(CStateManager& mgr, bool can);
  void AddMaterial(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter);
  void RemoveMaterial(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter);
  // Who gets to handle damage first. The names of the values are guesses.
  enum EApplyDamagePriority : int { kADP_First, kADP_Normal };
  typedef TFunctorR< const bool, CStateManager&, const NDamageUtil::SDamageParameters&, const CDamageInfo&,
                     CDamageResult&,
                     rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 >& >
      TApplyDamageCallback;
  void ConnectApplyDamage(const TApplyDamageCallback& callback, EApplyDamagePriority priority);
  void ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                   CDamageResult& result,
                   rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 >& ids);
  void ApplyDamageDirectly(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                           CDamageResult& result);
  void ConnectBuildExternalClippingAvoidanceVolume(
      const TFunctorR< rstl::vector< SClippingAvoidanceVolume >&, CStateManager& >& callback);

  // For the state machine.
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool IsOnGround(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasBumpedWall(CStateManager& mgr, const CFSMProperties& properties) const;
  bool DesiredMovementIsObstructed(CStateManager& mgr, const CFSMProperties& properties) const;
  void DisableCollision(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void EnableCollision(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DisableBaseCollision(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void EnableBaseCollision(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DisableInteraction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetIncludeFilter(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ClearIncludeFilter(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetCanReactOnWorldContact(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetDesiredMovementThresholdCosine(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ResetDesiredMovementThresholdCosine(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ResetDesiredMovementThresholdCosine();

  // For the animations' events.
  void HandleAllowCollisionHitEffect(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableCollisionClippingAvoidance(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableAllCollision(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableCollision(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableCollisionAndTouch(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableInteractionsWithPlayer(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableInteractionsWithAI(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableInteractionsWithProjectiles(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableBaseCollision(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleUseAlternateContactRule(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleRestoreDefaultContactRule(CStateManager& mgr, const CAnimUserNotify& notify);

  inline bool DesiredMovementIsObstructed() const { return mDesiredMovementIsObstructed; } // the name is a guess
  inline const rstl::optional_object< TLockedToken< CRuleSet > >& GetContactRuleSet() const { return mContactRuleSet; }
  inline bool IsTouchDisabled() const { return mTouchDisabled; } // these two as well

  // A push away from something that the object would end up in.
  struct SClippingAvoidanceContribution {
    CVector3f mImpulse;
    CVector3f mPoint; // the names of the rest are guesses
    TPhysicsObjectId mPhysicsObjectId;
    CCollisionMaterial mMaterial;
    bool x30_;

    static const SClippingAvoidanceContribution& None();
  };
  CHECK_SIZEOF(SClippingAvoidanceContribution, 0x34);

private:
  bool CacheRequiredComponents(const CStateManager& mgr);
  void CacheOptionalComponents();
  CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  CCreatureRulesGOC* GetCreatureRulesGOC(const CStateManager& mgr) const;
  CCreatureMovementGOC* GetMovementComponent(const CStateManager& mgr) const;
  CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  void SetInitialCollisionMaterials(CStateManager& mgr);
  void ConnectFunctors(CStateManager& mgr);
  void InitializeCollisionResultFilter(CStateManager& mgr);
  void UpdateEntitiesInCompositeBounds(CStateManager& mgr);
  void AvoidCollisionClipping(CStateManager& mgr, float dt);
  void AvoidCollisionClipping(CStateManager& mgr, float dt, CDynamicActorCollisionGOC& collision,
                              CAnimationControllerGOC& animation, const CVector3f& movement,
                              rstl::vector< SClippingAvoidanceVolume >& volumes);
  CContactResultsManager::SRuleResults ResolveContact(CStateManager& mgr, const CRuleSet& rules,
                                                      const CCreatureRulesGOC::SRuleParameters& parameters);
  void AddToInsideCompositeBoundsList(const CStateManager& mgr, const TUniqueId& id);
  void SetCollisionMaterials(CStateManager& mgr, const CDynamicActorCollisionGOC& collision,
                             const CCollisionInfoList& list);
  void InLiquidStateChange(CStateManager& mgr, const CLiquidVolumeDataWrapper& liquid, bool entered);
  void HandleDie(CStateManager& mgr);
  void HandleDieInstantly(CStateManager& mgr);
  void TryAddAvoidClippingImpulseContribution(const SClippingAvoidanceContribution& contribution);
  void NotifyHitCollisionEffect(CStateManager& mgr, uint effect, const CTransform4f& transform);
  void CollisionResultCallback(const TPhysicsObjectId& id, const CCollisionInfoList& in, CCollisionInfoList& out,
                               const CPhysicsMotionState& state, void* user);

  // The game inlines these; the names are guesses.
  inline void NotifySetCollisionState(CStateManager& mgr, NActorCollision::ECollisionState state);
  inline void ReplaceCollisionFilter(CStateManager& mgr, CDynamicActorCollisionGOC& collision, uint include,
                                     uint exclude);
  inline CPhysicsObject* PhysicsObject(CStateManager& mgr) const;

  typedef TFunctorR< void, CStateManager&, const NActorCollision::ECollisionState > TSetCollisionStateCallback;
  typedef TFunctorR< const bool > TIsAllCollisionEnabledCallback;
  typedef TFunctorR< rstl::vector< SClippingAvoidanceVolume >&, CStateManager& > TBuildVolumeCallback;

  TFrameSignal::slot mAfterThinkSlot;
  rstl::single_ptr< ISlot > mPostPhysicsUpdateSlot;
  rstl::single_ptr< ISlot > mCollidedWithSlot;
  rstl::single_ptr< ISlot > mInLiquidStateChangeSlot;
  TUniqueId mPhysicsComponentId;
  TUniqueId mCreatureRulesId;
  TUniqueId mAnimationControllerId;
  TUniqueId mMovementId;
  rstl::vector< TSetCollisionStateCallback > mSetCollisionState;
  rstl::vector< TIsAllCollisionEnabledCallback > mIsAllCollisionEnabled;
  rstl::vector< CSortedFunctor< TApplyDamageCallback > > mApplyDamage;
  TSignalR< void, CStateManager&, const TUniqueId& > mForceObject;
  CCollisionMaterial mCollisionMaterial;
  rstl::ncrc_ptr< CIncludeExcludeCollisionFilter > mCollisionFilter;
  rstl::ncrc_ptr< CIncludeExcludeCollisionFilter > mBaseCollisionFilter; // the one in use, unless all is disabled
  rstl::rc_ptr< ICollisionFilter > mSavedCollisionFilter;
  rstl::optional_object< TLockedToken< CRuleSet > > mContactRuleSet;
  CRuleStack mRuleStack;
  rstl::vector< TUniqueId > mEntitiesInCompositeBounds;
  CAABox mCompositeBounds;
  rstl::vector< TUniqueId > mIgnoredEntities;
  int mScaleNodeId;
  int mAvoidanceDisabledCount;
  rstl::rc_ptr< ICollisionFilter > mClippingAvoidanceFilter;
  rstl::vector< SClippingAvoidanceVolume > mClippingAvoidanceVolumes;
  rstl::reserved_vector< SClippingAvoidanceContribution, 10 > mClippingAvoidanceContributions;
  rstl::vector< TBuildVolumeCallback > mBuildExternalClippingAvoidanceVolumes;
  SClippingAvoidanceContribution mClippingAvoidance;
  float x44c_;
  float mDesiredMovementThresholdCosine;
  bool mTouchDisabled;
  bool mHasBumpedWall;
  bool mDesiredMovementIsObstructed;
  bool x457_;
  bool mCanInteractWithPlayers;
  bool mCanInteractWithAI;
  bool mCanInteractWithProjectiles;
  bool mCanReactOnWorldContact;
  bool x45c_;
  bool mAvoidanceEnabled;

  friend struct SCollisionLogicGOCLayout;
};
CHECK_SIZEOF(CCollisionLogicGOC, 0x480);
struct SCollisionLogicGOCLayout {
  CHECK_OFFSETOF(CCollisionLogicGOC, mPhysicsComponentId, 0x98);
  CHECK_OFFSETOF(CCollisionLogicGOC, mForceObject, 0xd8);
  CHECK_OFFSETOF(CCollisionLogicGOC, mCollisionFilter, 0x118);
  CHECK_OFFSETOF(CCollisionLogicGOC, mContactRuleSet, 0x148);
  CHECK_OFFSETOF(CCollisionLogicGOC, mRuleStack, 0x168);
  CHECK_OFFSETOF(CCollisionLogicGOC, mCompositeBounds, 0x1a8);
  CHECK_OFFSETOF(CCollisionLogicGOC, mScaleNodeId, 0x1d0);
  CHECK_OFFSETOF(CCollisionLogicGOC, mClippingAvoidanceContributions, 0x1f8);
  CHECK_OFFSETOF(CCollisionLogicGOC, mClippingAvoidance, 0x418);
  CHECK_OFFSETOF(CCollisionLogicGOC, mAvoidanceEnabled, 0x45d);
};

#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/NCommonFunctors.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/Typedefs/HitReactionLogic/IHitReactionLogic.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCreatureMovementGOC;
class CDamageDescriptor;
class IHitReactionLogic;
class CAnimationControllerGOC;
class CCreatureHealthGOC;
class CCreatureProneBehaviorGOC;
class CDamageInfo;
class CDynamicActorCollisionGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CVector3f;

class CCreatureHitReactionBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureHitReactionBehaviorGOC);

  CCreatureHitReactionBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureHitReactionBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  inline bool IsInKnockback() const { return mInKnockback; } // the name is a guess
  typedef TFunctorR< const bool > TAllowProceduralKnockbackCallback;
  bool CacheRequiredComponents();
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CCreatureHealthGOC* GetCreatureHealthGOC(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetCreatureMovementGOC(const CStateManager& mgr) const;
  const CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  const CCreatureProneBehaviorGOC* GetCreatureProneBehaviorGOC(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void CacheKnockbackInfo(const CStateManager& mgr, const CVector3f& direction, const TUniqueId id,
                          const NContactUtils::EContactZone zone, const CDamageInfo& damage);
  const NContactUtils::EContactZone CalculateContactZone(const CStateManager& mgr, const TUniqueId id,
                                                         const NContactUtils::EContactZone zone,
                                                         const CDamageDescriptor& damage) const;
  void MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement,
                              const NActorMovement::EContext context);
  bool WillHitWall(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsOnGround(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldKnockback(CStateManager& mgr, const CFSMProperties& properties) const;
  void HitReaction(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void KnockbackReactionLaunch(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void KnockbackReactionArc(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void KnockbackReactionLoop(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void KnockbackReactionLand(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void KnockbackReactionWallLaunch(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void KnockbackReactionWallArc(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void KnockbackReactionWallLoop(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void KnockbackReactionWallLand(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void CommonFSMStateHandler(CStateManager& mgr, EFSMStateMsg msg, float dt);
  bool ShouldUseProceduralKnockback() const;
  const NCommonFunctors::EUpdateResult ProcessSteeringHandler(CStateManager& mgr, const float dt);
  void ConnectAllowProceduralKnockback(const TAllowProceduralKnockbackCallback& callback);

  inline int Getx228() const { return x228_; }

  inline void AddX228() { ++x228_; } // the name is a guess

private:
  TUniqueId mAnimationControllerId;
  TUniqueId mHealthId;
  TUniqueId mMovementId;
  TUniqueId mPhysicsId;
  TUniqueId mProneBehaviorId;
  rstl::optional_object< CDamageInfo > mDamageInfo;
  TFunctorR< void, const CDamageInfo& > mSetDamageInfo;
  rstl::vector< TFunctorR< const bool > > mAllowProceduralKnockback;
  CVector3f mKnockbackDirection;
  CTransform4f mAttackerTransform;
  NContactUtils::EContactZone mContactZone;
  CVector3f mProceduralDirection;
  float mProceduralDistance;
  int x228_;
  bool mInHitReaction;
  bool mInKnockback;
  rstl::auto_ptr< IHitReactionLogic > mLogic;
  uint mOldMovementFlags;
};
CHECK_SIZEOF(CCreatureHitReactionBehaviorGOC, 0x280);

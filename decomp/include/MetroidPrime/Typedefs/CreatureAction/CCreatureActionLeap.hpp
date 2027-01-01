#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActionCommon.hpp"
#include "MetroidPrime/CJumpCalculations.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionLeap.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CCreatureTargetingGOC;
class CSteeringGOC;

// Jumps to a place near the target.
class CCreatureActionLeap : public ICreatureAction {
public:
  CCreatureActionLeap(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionLeap() override;

  TYPEDEF_CLASS(CreatureActionLeap);

  bool InitializeAction(CStateManager& mgr, CEntityGOC& entity) override;
  bool CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const override;
  bool CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                    const CUseConditionTarget& target) const override;
  bool CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const override;
  int GetActionAnimSet() const override;
  ELdrActionAnimationChannel GetAnimationChannel() const override;
  bool IsActionOver() const override;
  void Update(CStateManager& mgr, float dt) override;
  void Reset() override;
  void SetActionEnabled(bool enabled) override;
  bool IsActionEnabled() const override;
  ICreatureAction* TrySelectFollowUpAction(CStateManager& mgr, uint candidates, const IConditionEvaluator& evaluator,
                                           const CUseConditionTarget& target) const override;
  ICreatureActionSelector* FollowUpActionSelector() override;
  void OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                         const CUseConditionTarget& target) override;
  void OnStartedAction(const CStateManager& mgr) override;
  void OnEndedUsedAction(const CStateManager& mgr) override;
  void OnEndedAction(const CStateManager& mgr) override;
  float GetTimeSinceAttemptedAction() const override;
  float GetTimeSinceStartedAction() const override;
  float GetTimeSinceEndedUsedAction() const override;
  float GetIdealDistance() const override;
  int GetPriority() const override;
  const SLdrCommonActionData& GetCommonActionData() const override;

  enum EIncludeLaunchTime { kILT_Exclude, kILT_Include }; // the names of the values are guesses

  static const CCreatureActionLeap* CastToConstPtr(const ICreatureAction* action);
  bool SetupRequiredComponents(const CStateManager& mgr, CEntityGOC& entity); // false when one is missing
  // Where to land: at the right distance from where the target is or will be.
  CVector3f CalculateJumpTargetPos(const CStateManager& mgr, const CDynamicActorCollisionGOC& collision,
                                   EIncludeLaunchTime includeLaunchTime, const CEntityGOC& target) const;
  CJumpParameters GetJumpParameters(const CDynamicActorCollisionGOC& collision) const;
  void IssueJumpRequest(CStateManager& mgr);
  void AdjustVelocityPostLaunchAnim(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                    CDynamicActorCollisionGOC& collision, const CEntityGOC& target);
  void LeapActionJump(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void OnJumpAnimStateLaunchCallback(CStateManager& mgr);
  CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  CAnimationControllerGOC* GetPrimaryAnimationControllerComponent(const CStateManager& mgr) const;
  CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;

private:
  const SLdrCreatureActionLeap& GetData() const { return static_cast< const SLdrCreatureActionLeap& >(*mProperties); }

  // The game inlines this; the name is a guess.
  inline CJumpParameters MakeJumpParameters(const CDynamicActorCollisionGOC& collision) const {
    return GetData().mUseJumpTime
               ? CJumpParameters(GetData().mJumpHeight, collision.GetGravitationalAcceleration(), GetData().mJumpTime)
               : CJumpParameters(GetData().mJumpHeight, collision.GetGravitationalAcceleration());
  }

  rstl::single_ptr< ISlot > mOnLaunchSlot;
  TUniqueId mAnimationControllerId;
  TUniqueId mTargetingId;
  TUniqueId mCollisionId;
  TUniqueId mSteeringId;
  TUniqueId mEntityId;
  rstl::auto_ptr< ICreatureActionSelector > mFollowUpActionSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mFollowUpActions;
  CActionCommon mCommon;
  CVector3f mJumpTarget;
  rstl::rc_ptr< ICollisionFilter > mCollisionFilter;
  bool mIsOver;
};
CHECK_SIZEOF(CCreatureActionLeap, 0xd8);

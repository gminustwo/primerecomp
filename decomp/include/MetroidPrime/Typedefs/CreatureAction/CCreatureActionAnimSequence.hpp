#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CActionCommon.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureSecondaryAnimationGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionAnimSequence.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"

class CAnimPlaybackParms;
class CCreatureDeployActionBehaviorGOC;
class CCreatureTargetingGOC;
class CPathFindGOC;

// Plays animations one after another.
class CCreatureActionAnimSequence : public ICreatureAction {
public:
  CCreatureActionAnimSequence(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionAnimSequence() override;

  TYPEDEF_CLASS(CreatureActionAnimSequence);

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

  static const CCreatureActionAnimSequence* CastToConstPtr(const ICreatureAction* action);
  bool SetupRequiredComponents(const CStateManager& mgr, CEntityGOC& entity); // false when one is missing
  ELdrActionSequenceAnim GetCurrentActionSequenceAnimType() const;            // -1 without one
  bool CurrentAnimIsLooping(const CCreatureDeployActionBehaviorGOC& behavior) const;
  void ChooseNextAnim();
  void SequenceAnimOneShot(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                           const float dt);
  void SequenceAnimLooping(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                           const float dt);
  // Lengthens or shortens its movement, to end at the right distance from the target.
  void UpdateDistanceAssistAnimPlaybackParms(CStateManager& mgr, CAnimPlaybackParms& parms);
  CAnimationControllerGOC& GetPrimaryAnimationControllerComponent(const CStateManager& mgr) const;
  CCreatureTargetingGOC& GetTargetingComponent(const CStateManager& mgr) const;
  CAnimationControllerProxy*
  GetAnimationControllerProxy(const CStateManager& mgr) const; // the primary or the secondary one's
  CPathFindGOC* GetPathFindComponent(const CStateManager& mgr) const;
  CAnimationController& GetAnimationController(const CStateManager& mgr) const;

  // The game inlines this; the name is a guess.
  inline void BreakLoop() { mBreakLoop = true; }

private:
  const SLdrCreatureActionAnimSequence& GetData() const {
    return static_cast< const SLdrCreatureActionAnimSequence& >(*mProperties);
  }

  // The game inlines these; the names are guesses.
  inline const SLdrCreatureActionSequenceAnimation& GetCurrentAnimation() const {
    return GetData().mAnimations[uint(mCurrentAnimation)];
  }
  inline void ResetAnimations() {
    mCurrentAnimation = -1;
    mLoopCount = 0;
    mTimeInAnimation = 0.f;
    mBreakLoop = false;
  }
  inline CAnimationControllerProxy* FindProxy(const CStateManager& mgr) const {
    if (GetAnimationChannel() == ELdrActionAnimationChannel(1)) {
      if (const CCreatureSecondaryAnimationGOC* secondary = CCreatureSecondaryAnimationGOC::CastToConstPtr(
              mgr.GetObjectManager().GetComponentById(mSecondaryAnimationId))) {
        return secondary->GetProxy();
      }
    }
    return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
        ->GetProxy();
  }
  inline void MultiplyPlaybackRate(CStateManager& mgr) const {
    const float rate = GetCurrentAnimation().mPlaybackRate;
    if (!(__builtin_fabsf(rate - 1.f) < 0.00001f)) {
      FindProxy(mgr)->GetController().MultiplyPlaybackRateForPrototyping(rate);
    }
  }
  inline bool HasLoopedEnough(CStateManager& mgr) const {
    if (mLoopCount <= 0) {
      return false;
    }
    const rstl::optional_object< double > phase =
        FindProxy(mgr)->GetController().GetChar().GetRightMostAnimationCyclePhase();
    return phase.valid() && *phase >= mLoopCount;
  }

  TUniqueId mAnimationControllerId;
  TUniqueId mSecondaryAnimationId;
  TUniqueId mTargetingId;
  TUniqueId mPathFindId;
  TUniqueId mEntityId;
  rstl::auto_ptr< ICreatureActionSelector > mFollowUpActionSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mFollowUpActions;
  CActionCommon mCommon;
  int mCurrentAnimation; // -1 before the first
  int mLoopCount;
  float mTimeInAnimation;
  bool mBreakLoop;
};
CHECK_SIZEOF(CCreatureActionAnimSequence, 0xb8);

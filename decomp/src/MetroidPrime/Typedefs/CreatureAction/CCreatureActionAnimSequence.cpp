#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionAnimSequence.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"

CCreatureActionAnimSequence::CCreatureActionAnimSequence(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureAction(properties)
, mAnimationControllerId(kInvalidUniqueId)
, mSecondaryAnimationId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mEntityId(kInvalidUniqueId)
, mFollowUpActionSelector(ICreatureActionSelector::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICreatureActionSelector >& >(GetData().mFollowUpActionSelector)))
, mCommon(GetData().mCommonActionData)
, mCurrentAnimation(-1)
, mLoopCount(0)
, mTimeInAnimation(0.f)
, mBreakLoop(false) {
  mFollowUpActions.reserve(GetData().mFollowUpActions.size());
  for (rstl::rc_ptr< SLdrICreatureAction > ldr : GetData().mFollowUpActions) {
    const rstl::auto_ptr< ICreatureAction > action = ICreatureAction::BuildFromScriptData(ldr);
    mFollowUpActions.push_back(action.owns() ? rstl::ncrc_ptr< ICreatureAction >(action.release())
                                             : rstl::ncrc_ptr< ICreatureAction >());
  }
}

CCreatureActionAnimSequence::~CCreatureActionAnimSequence() {}

TYPEDEF_CLASS_SOURCE(CreatureActionAnimSequence, 0x81faf6e0)
TYPEDEF_CLASS_BUILDS(CreatureActionAnimSequence, CreatureAction)

bool CCreatureActionAnimSequence::InitializeAction(CStateManager& mgr, CEntityGOC& entity) {
  mCommon.Initialize(mgr, entity);
  NCreatureAction::InitializeActionList(mgr, entity, mFollowUpActions);
  if (!SetupRequiredComponents(mgr, entity)) {
    return false;
  }
  mPathFindId = entity.GetFirstComponentByComponentType(EGOComponentType(0xd0368513)); // CPathFindGOC
  return true;
}

bool CCreatureActionAnimSequence::CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                  const CUseConditionTarget& target) const {
  return mCommon.CanSelectAction(mgr, *this, evaluator, target);
}

bool CCreatureActionAnimSequence::CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                               const CUseConditionTarget& target) const {
  return mCommon.CanUseAction(mgr, *this, evaluator, target);
}

bool CCreatureActionAnimSequence::CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                  const CUseConditionTarget& target) const {
  return mCommon.CanCancelAction(mgr, *this, evaluator, target);
}

int CCreatureActionAnimSequence::GetActionAnimSet() const { return GetData().mActionAnimSet; }

ELdrActionAnimationChannel CCreatureActionAnimSequence::GetAnimationChannel() const {
  return GetData().mActionAnimationChannel;
}

bool CCreatureActionAnimSequence::IsActionOver() const { return mCurrentAnimation >= GetData().mAnimations.size(); }

void CCreatureActionAnimSequence::Update(CStateManager& mgr, float dt) {
  mCommon.Update(dt);
  if (mFollowUpActionSelector.get()) {
    mFollowUpActionSelector->Update(dt);
  }
  for (rstl::ncrc_ptr< ICreatureAction > action : mFollowUpActions) {
    if (action) {
      action->Update(mgr, dt);
    }
  }
}

void CCreatureActionAnimSequence::Reset() {
  if (mFollowUpActionSelector.get()) {
    mFollowUpActionSelector->Reset();
  }
  for (rstl::ncrc_ptr< ICreatureAction > action : mFollowUpActions) {
    if (action) {
      action->Reset();
    }
  }
  mCommon.Reset();
  ResetAnimations();
}

void CCreatureActionAnimSequence::SetActionEnabled(bool enabled) { mCommon.SetEnabled(enabled); }

bool CCreatureActionAnimSequence::IsActionEnabled() const { return mCommon.IsEnabled(); }

ICreatureAction* CCreatureActionAnimSequence::TrySelectFollowUpAction(CStateManager& mgr, uint candidates,
                                                                      const IConditionEvaluator& evaluator,
                                                                      const CUseConditionTarget& target) const {
  return mFollowUpActionSelector.get()
             ? mFollowUpActionSelector->TrySelectAction(mgr, mFollowUpActions, candidates, evaluator, target)
             : nullptr;
}

ICreatureActionSelector* CCreatureActionAnimSequence::FollowUpActionSelector() { return mFollowUpActionSelector.get(); }

void CCreatureActionAnimSequence::OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                    const CUseConditionTarget& target) {
  mCommon.OnAttemptedAction(mgr);
}

void CCreatureActionAnimSequence::OnStartedAction(const CStateManager& mgr) {
  mCommon.OnStartedAction(mgr);
  ResetAnimations();
}

void CCreatureActionAnimSequence::OnEndedUsedAction(const CStateManager& mgr) { mCommon.OnEndedUsedAction(mgr); }

void CCreatureActionAnimSequence::OnEndedAction(const CStateManager& mgr) {}

float CCreatureActionAnimSequence::GetTimeSinceAttemptedAction() const { return mCommon.GetTimeSinceAttempted(); }

float CCreatureActionAnimSequence::GetTimeSinceStartedAction() const { return mCommon.GetTimeSinceStarted(); }

float CCreatureActionAnimSequence::GetTimeSinceEndedUsedAction() const { return mCommon.GetTimeSinceEndedUsed(); }

float CCreatureActionAnimSequence::GetIdealDistance() const { return GetData().mCommonActionData.mIdealDistance; }

int CCreatureActionAnimSequence::GetPriority() const { return GetData().mCommonActionData.mPriority; }

const SLdrCommonActionData& CCreatureActionAnimSequence::GetCommonActionData() const {
  return GetData().mCommonActionData;
}

bool CCreatureActionAnimSequence::SetupRequiredComponents(const CStateManager& mgr, CEntityGOC& entity) {
  mEntityId = entity.GetUniqueId();
  mAnimationControllerId =
      entity.GetFirstComponentByComponentType(EGOComponentType(0xbca078f7)); // CAnimationControllerGOC
  const bool hasController = mAnimationControllerId != kInvalidUniqueId;
  mTargetingId = entity.GetFirstComponentByComponentType(EGOComponentType(0x2095a979)); // CCreatureTargetingGOC
  const bool hasTargeting = mTargetingId != kInvalidUniqueId;
  mSecondaryAnimationId =
      entity.GetFirstComponentByComponentType(EGOComponentType(0x16169aea)); // CCreatureSecondaryAnimationGOC
  return hasController && hasTargeting;
}

const CCreatureActionAnimSequence* CCreatureActionAnimSequence::CastToConstPtr(const ICreatureAction* action) {
  const ICreatureAction* const leaf = NCreatureAction::GetLeafCreatureAction(action);
  return leaf && uint(leaf->GetTypedefInterfaceType()) == 0x81faf6e0
             ? static_cast< const CCreatureActionAnimSequence* >(leaf)
             : nullptr;
}

ELdrActionSequenceAnim CCreatureActionAnimSequence::GetCurrentActionSequenceAnimType() const {
  return mCurrentAnimation >= 0 && mCurrentAnimation < GetData().mAnimations.size()
             ? GetCurrentAnimation().mActionSequenceAnim
             : ELdrActionSequenceAnim(-1);
}

bool CCreatureActionAnimSequence::CurrentAnimIsLooping(const CCreatureDeployActionBehaviorGOC& behavior) const {
  const SLdrCreatureActionSequenceAnimation& animation = GetCurrentAnimation();
  return animation.mDuration > 0.f || animation.mUseRandomLoopCount || animation.mLoopCount > 0;
}

void CCreatureActionAnimSequence::ChooseNextAnim() { ++mCurrentAnimation; }

void CCreatureActionAnimSequence::SequenceAnimOneShot(CStateManager& mgr, const EFSMStateMsg msg,
                                                      const CFSMProperties& properties, const float dt) {
  if (msg == kFSM_Deactivate) {
    if (GetAnimationChannel() != ELdrActionAnimationChannel(1)) {
      GetPrimaryAnimationControllerComponent(mgr).MovementHandler().SetScale(CVector3f::skOneVector);
    }
    FindProxy(mgr)->AnimPlaybackParmsFunctorUpdate(kFSM_Deactivate,
                                                   TFunctorR< void, CStateManager&, CAnimPlaybackParms& >());
  } else {
    if (msg == kFSM_Update) {
      MultiplyPlaybackRate(mgr);
    }
    if (GetAnimationChannel() == ELdrActionAnimationChannel(0) && mCurrentAnimation != -1 &&
        GetCurrentAnimation().mAssistDistance) {
      const TFunctorR< void, CStateManager&, CAnimPlaybackParms& > update(
          this, &CCreatureActionAnimSequence::UpdateDistanceAssistAnimPlaybackParms);
      FindProxy(mgr)->AnimPlaybackParmsFunctorUpdate(msg, update);
    }
  }
  FindProxy(mgr)->PASMasterSlaveOneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureActionAnimSequence::UpdateDistanceAssistAnimPlaybackParms(CStateManager& mgr, CAnimPlaybackParms& parms) {
  if (parms.GetAnim() == uint(-1)) {
    return;
  }
  const CChar& chr = FindProxy(mgr)->GetController().GetChar();
  CCoordsNoScale storage;
  const CCoordsNoScale* const movement = chr.GetAverageMovement(parms.GetAnim(), &storage);
  if (!movement) {
    return;
  }
  const CEntityGOC* const target = GetTargetingComponent(mgr).GetTargetEntityGOC(mgr);
  if (!target || mCurrentAnimation == -1) {
    return;
  }
  const SLdrCreatureActionSequenceAnimation& animation = GetCurrentAnimation();
  const float radius = NActorTargeting::GetEntityRadius(mgr, *target);
  CVector3f position =
      animation.mPredictTarget
          ? NPlayerUtils::PredictTargetPosition(mgr, *target, chr.GetAnimationDuration(parms.GetAnim(), nullptr))
          : target->Placement().mTranslation;
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mEntityId);
  const CEntityGOC* const entity = component ? component->EntityGOC() : nullptr;
  if (animation.mStayOnNavMesh) {
    if (const CPathFindGOC* pathFind = GetPathFindComponent(mgr)) {
      CVector3f direction = position - entity->Placement().mTranslation;
      const float distance = direction.NormalizeOrZeroWithMagnitude();
      if (distance > 0.f) {
        const uint flags = NPathFind::build_region_flags(animation.mPathFindRegionFlags);
        const CPathFindSearch::SRayCastResult hit = pathFind->GetSearch()->NavMeshRayCast(
            entity->Placement().mTranslation, CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()),
            distance, 1.f, flags);
        if (hit.mHit) {
          position = CVector3f(hit.mPoint.GetX(), position.GetY(), hit.mPoint.GetZ());
        }
      }
    }
  }
  const CVector2f delta(position.GetX() - entity->Placement().mTranslation.GetX(),
                        position.GetZ() - entity->Placement().mTranslation.GetZ());
  const float wanted = CMath::FastMax(0.f, delta.Magnitude() - radius - animation.mTargetDistance);
  const float scale =
      CMath::Clamp(animation.mMinMovementScale, wanted / CMath::FastMax(movement->GetTranslation().Magnitude(), 0.01f),
                   animation.mMaxMovementScale);
  GetPrimaryAnimationControllerComponent(mgr).MovementHandler().SetScale(CVector3f::skOneVector * scale);
}

void CCreatureActionAnimSequence::SequenceAnimLooping(CStateManager& mgr, const EFSMStateMsg msg,
                                                      const CFSMProperties& properties, const float dt) {
  if (msg == kFSM_Activate) {
    mTimeInAnimation = 0.f;
    const SLdrCreatureActionSequenceAnimation& animation = GetCurrentAnimation();
    if (animation.mUseRandomLoopCount) {
      const rstl::ncrc_ptr< CGameArea > area =
          mgr.AreaManager()->Area(GetPrimaryAnimationControllerComponent(mgr).EntityGOC()->GetArea()->GetId());
      if (area) {
        mLoopCount = area->Random().RangeI(animation.mMinMaxInteger.mMin, animation.mMinMaxInteger.mMax);
      }
    } else {
      mLoopCount = animation.mLoopCount;
    }
  } else if (msg == kFSM_Update) {
    mTimeInAnimation += dt;
    MultiplyPlaybackRate(mgr);
    const SLdrCreatureActionSequenceAnimation& animation = GetCurrentAnimation();
    if ((animation.mDuration > 0.f && mTimeInAnimation >= animation.mDuration) || HasLoopedEnough(mgr)) {
      FindProxy(mgr)->GetController().BreakLoop();
    } else if ((animation.mDuration > 60.f || mLoopCount > 100) && !GetTargetingComponent(mgr).GetXc79()) {
      FindProxy(mgr)->GetController().BreakLoop(); // it won't wait that long for nobody
    } else if (uint(animation.mActionSequenceAnim) - 12 < 3 && !GetTargetingComponent(mgr).GetXc79()) {
      FindProxy(mgr)->GetController().BreakLoop();
    } else if (mBreakLoop) {
      mBreakLoop = false;
      FindProxy(mgr)->GetController().BreakLoop();
    }
  }
  FindProxy(mgr)->PASMasterSlaveLoopingAnimation(mgr, msg, properties, dt);
}

CAnimationControllerGOC&
CCreatureActionAnimSequence::GetPrimaryAnimationControllerComponent(const CStateManager& mgr) const {
  return const_cast< CAnimationControllerGOC& >(
      *CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId)));
}

CCreatureTargetingGOC& CCreatureActionAnimSequence::GetTargetingComponent(const CStateManager& mgr) const {
  return const_cast< CCreatureTargetingGOC& >(
      *CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId)));
}

CAnimationControllerProxy* CCreatureActionAnimSequence::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return FindProxy(mgr);
}

CPathFindGOC* CCreatureActionAnimSequence::GetPathFindComponent(const CStateManager& mgr) const {
  return const_cast< CPathFindGOC* >(
      CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId)));
}

CAnimationController& CCreatureActionAnimSequence::GetAnimationController(const CStateManager& mgr) const {
  return FindProxy(mgr)->GetController();
}

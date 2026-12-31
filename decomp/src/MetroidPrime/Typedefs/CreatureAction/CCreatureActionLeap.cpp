#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionLeap.hpp"

#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CCreatureAccess.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"
#include "float.h"

CCreatureActionLeap::CCreatureActionLeap(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureAction(properties)
, mAnimationControllerId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mCollisionId(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mEntityId(kInvalidUniqueId)
, mFollowUpActionSelector(ICreatureActionSelector::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICreatureActionSelector >& >(GetData().mFollowUpActionSelector)))
, mCommon(GetData().mCommonActionData)
, mJumpTarget(0.f, 0.f, 0.f)
, mIsOver(false) {
  mFollowUpActions.reserve(GetData().mFollowUpActions.size());
  for (rstl::rc_ptr< SLdrICreatureAction > ldr : GetData().mFollowUpActions) {
    const rstl::auto_ptr< ICreatureAction > action = ICreatureAction::BuildFromScriptData(ldr);
    mFollowUpActions.push_back(action.owns() ? rstl::ncrc_ptr< ICreatureAction >(action.release())
                                             : rstl::ncrc_ptr< ICreatureAction >());
  }
  if (GetData().mCollisionFilter.get()) {
    const rstl::auto_ptr< ICollisionFilterType > type = ICollisionFilterType::BuildFromScriptData(
        reinterpret_cast< const rstl::rc_ptr< SLdrICollisionFilterType >& >(GetData().mCollisionFilter));
    mCollisionFilter = type->BuildFilter();
  } else {
    mCollisionFilter = rstl::make_ncrc_ptr< CPassAllCollisionFilter >();
  }
}

CCreatureActionLeap::~CCreatureActionLeap() {}

TYPEDEF_CLASS_SOURCE(CreatureActionLeap, 0x14127d89)
TYPEDEF_CLASS_BUILDS(CreatureActionLeap, CreatureAction)

bool CCreatureActionLeap::InitializeAction(CStateManager& mgr, CEntityGOC& entity) {
  mCommon.Initialize(mgr, entity);
  NCreatureAction::InitializeActionList(mgr, entity, mFollowUpActions);
  return SetupRequiredComponents(mgr, entity);
}

bool CCreatureActionLeap::CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                          const CUseConditionTarget& target) const {
  return mCommon.CanSelectAction(mgr, *this, evaluator, target);
}

bool CCreatureActionLeap::CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                       const CUseConditionTarget& target) const {
  if (!evaluator.HasPathFindSearch()) {
    return false;
  }
  if (GetAnimationControllerProxy(mgr)->GetController().IsBelowFullPlaybackRate() ||
      !mCommon.CanUseAction(mgr, *this, evaluator, target)) {
    return false;
  }
  const CDynamicActorCollisionGOC* const collision = evaluator.GetPhysicsComponent(mgr);
  if (!collision || !collision->IsOnGroundCollision(mgr)) {
    return false;
  }
  const CPhysicsObject* const physics = collision->GetPhysicsObject(mgr);
  if (!physics) {
    return false;
  }
  const CVector3f jumpTarget = CalculateJumpTargetPos(mgr, *collision, kILT_Include, *target.GetEntityGOC());
  if (const CPathFindSearch* search = evaluator.GetPathFindSearch(mgr)) {
    float height = 0.f;
    if (search->GetHeightOfPointAboveMesh(jumpTarget, height, 0.f, 1, 0) != 0) {
      return false;
    }
  }
  // Nothing may be in the way of the box around it, up to the highest point and from there to the end.
  const CJumpParameters parameters = MakeJumpParameters(*collision);
  const CJumpCalculations jump(parameters, physics->GetState().GetTranslation(), jumpTarget);
  const CVector3f toApex = jump.mTimeToApex * jump.mVelocity;
  const CAABox bounds = physics->GetTransformedCollisionBounds();
  const CAABox apex = bounds.GetTranslatedAABox(toApex);
  const CAABox end = bounds.GetTranslatedAABox(jumpTarget - physics->GetState().GetTranslation());
  const CFixedLengthRay rays[] = {
      CFixedLengthRay(bounds.GetMaxPoint() + CVector3f::skUpVector * FLT_EPSILON, apex.GetMaxPoint()),
      CFixedLengthRay(bounds.GetMinPoint() + CVector3f::skUpVector * FLT_EPSILON, apex.GetMinPoint()),
      CFixedLengthRay(apex.GetMaxPoint(), end.GetMaxPoint() + CVector3f::skUpVector * 0.5f),
      CFixedLengthRay(apex.GetMinPoint(), end.GetMinPoint() + CVector3f::skUpVector * 0.5f),
  };
  NPhysicsCollision::SRayResult result;
  for (const CFixedLengthRay& ray : rays) {
    if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *mCollisionFilter, result) != 0) {
      return false;
    }
  }
  return true;
}

bool CCreatureActionLeap::CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                          const CUseConditionTarget& target) const {
  return mCommon.CanCancelAction(mgr, *this, evaluator, target);
}

int CCreatureActionLeap::GetActionAnimSet() const { return GetData().mActionAnimSet; }

ELdrActionAnimationChannel CCreatureActionLeap::GetAnimationChannel() const { return ELdrActionAnimationChannel(0); }

bool CCreatureActionLeap::IsActionOver() const { return mIsOver; }

void CCreatureActionLeap::Update(CStateManager& mgr, float dt) {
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

void CCreatureActionLeap::Reset() {
  if (mFollowUpActionSelector.get()) {
    mFollowUpActionSelector->Reset();
  }
  for (rstl::ncrc_ptr< ICreatureAction > action : mFollowUpActions) {
    if (action) {
      action->Reset();
    }
  }
  mJumpTarget = CVector3f(0.f, 0.f, 0.f);
  mCommon.Reset();
  mIsOver = false;
}

void CCreatureActionLeap::SetActionEnabled(bool enabled) { mCommon.SetEnabled(enabled); }

bool CCreatureActionLeap::IsActionEnabled() const { return mCommon.IsEnabled(); }

ICreatureAction* CCreatureActionLeap::TrySelectFollowUpAction(CStateManager& mgr, uint candidates,
                                                              const IConditionEvaluator& evaluator,
                                                              const CUseConditionTarget& target) const {
  return mFollowUpActionSelector.get()
             ? mFollowUpActionSelector->TrySelectAction(mgr, mFollowUpActions, candidates, evaluator, target)
             : nullptr;
}

ICreatureActionSelector* CCreatureActionLeap::FollowUpActionSelector() { return mFollowUpActionSelector.get(); }

void CCreatureActionLeap::OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                            const CUseConditionTarget& target) {
  mCommon.OnAttemptedAction(mgr);
}

void CCreatureActionLeap::OnStartedAction(const CStateManager& mgr) {
  mCommon.OnStartedAction(mgr);
  mIsOver = false;
}

void CCreatureActionLeap::OnEndedUsedAction(const CStateManager& mgr) { mCommon.OnEndedUsedAction(mgr); }

void CCreatureActionLeap::OnEndedAction(const CStateManager& mgr) {}

float CCreatureActionLeap::GetTimeSinceAttemptedAction() const { return mCommon.GetTimeSinceAttempted(); }

float CCreatureActionLeap::GetTimeSinceStartedAction() const { return mCommon.GetTimeSinceStarted(); }

float CCreatureActionLeap::GetTimeSinceEndedUsedAction() const { return mCommon.GetTimeSinceEndedUsed(); }

float CCreatureActionLeap::GetIdealDistance() const { return GetData().mCommonActionData.mIdealDistance; }

int CCreatureActionLeap::GetPriority() const { return GetData().mCommonActionData.mPriority; }

const SLdrCommonActionData& CCreatureActionLeap::GetCommonActionData() const { return GetData().mCommonActionData; }

bool CCreatureActionLeap::SetupRequiredComponents(const CStateManager& mgr, CEntityGOC& entity) {
  mEntityId = entity.GetUniqueId();
  mAnimationControllerId =
      entity.GetFirstComponentByComponentType(EGOComponentType(0xbca078f7)); // CAnimationControllerGOC
  const bool hasController = mAnimationControllerId != kInvalidUniqueId;
  mTargetingId = entity.GetFirstComponentByComponentType(EGOComponentType(0x2095a979)); // CCreatureTargetingGOC
  const bool hasTargeting = mTargetingId != kInvalidUniqueId;
  mCollisionId = entity.GetFirstComponentByComponentType(EGOComponentType(0x21c57d2b)); // CDynamicActorCollisionGOC
  const bool hasCollision = mCollisionId != kInvalidUniqueId;
  mSteeringId = entity.GetFirstComponentByComponentType(EGOComponentType(0x02c9d30b)); // CSteeringGOC
  return hasController && hasTargeting && hasCollision;
}

const CCreatureActionLeap* CCreatureActionLeap::CastToConstPtr(const ICreatureAction* action) {
  const ICreatureAction* const leaf = NCreatureAction::GetLeafCreatureAction(action);
  return leaf && uint(leaf->GetTypedefInterfaceType()) == 0x14127d89 ? static_cast< const CCreatureActionLeap* >(leaf)
                                                                     : nullptr;
}

CVector3f CCreatureActionLeap::CalculateJumpTargetPos(const CStateManager& mgr,
                                                      const CDynamicActorCollisionGOC& collision,
                                                      EIncludeLaunchTime includeLaunchTime,
                                                      const CEntityGOC& target) const {
  CVector3f position = target.Placement().mTranslation;
  if (GetData().mPredictTarget) {
    float time = 0.f;
    if (includeLaunchTime == kILT_Include) {
      time += GetData().mLaunchTime;
    }
    time += GetData().mPredictionTime;
    const CJumpCalculations jump(MakeJumpParameters(collision), collision.EntityGOC()->Placement().mTranslation,
                                 target.Placement().mTranslation);
    time += jump.mTimeToApex;
    time += jump.mTimeFromApex;
    position = NProjectile::PredictTargetPosition(mgr, target, time);
  }
  const CVector3f own = collision.EntityGOC()->Placement().mTranslation;
  const CVector3f delta(position.GetX() - own.GetX(), 0.f, position.GetZ() - own.GetZ());
  const float length = delta.Magnitude();
  float x;
  float z;
  if (length > 0.f) {
    const float scale = 1.f / length;
    x = scale * delta.GetX();
    z = scale * delta.GetZ();
  } else { // as it faces
    const CTransform4f& transform = collision.EntityGOC()->Placement().mTransform;
    x = transform.Get(0, 2);
    z = transform.Get(2, 2);
  }
  const float radius = NActorTargeting::GetEntityRadius(mgr, target);
  const float distance = CMath::FastMax(GetData().mMinDistance, length - radius - GetData().mTargetDistance);
  const float height =
      CMath::FastMin(target.Placement().mTranslation.GetY() - own.GetY(), GetData().mMaxHeightDifference);
  return CVector3f(own.GetX() + x * distance, own.GetY() + height, own.GetZ() + z * distance);
}

CJumpParameters CCreatureActionLeap::GetJumpParameters(const CDynamicActorCollisionGOC& collision) const {
  return MakeJumpParameters(collision);
}

void CCreatureActionLeap::IssueJumpRequest(CStateManager& mgr) {
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (!target) {
    return;
  }
  const CDynamicActorCollisionGOC& collision = *GetPhysicsComponent(mgr);
  const CVector3f jumpTarget = CalculateJumpTargetPos(mgr, collision, kILT_Include, *target);
  const CJumpParameters parameters = MakeJumpParameters(collision);
  GetAnimationControllerProxy(mgr)->GetController().JumpState().RequestJump(
      CAnimCtrlState_Jump::CJumpData(jumpTarget, parameters, CAnimCtrlState_Jump::kJS_Launch, 1));
  mJumpTarget = jumpTarget;
}

void CCreatureActionLeap::AdjustVelocityPostLaunchAnim(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                       CDynamicActorCollisionGOC& collision, const CEntityGOC& target) {
  if (!evaluator.HasPathFindSearch()) {
    return;
  }
  CPhysicsObject* const physics = collision.PhysicsObject(mgr);
  if (!physics) {
    return;
  }
  const CVector3f jumpTarget = CalculateJumpTargetPos(mgr, collision, kILT_Exclude, target);
  if (const CPathFindSearch* search = evaluator.GetPathFindSearch(mgr)) {
    float height = 0.f;
    if (search->GetHeightOfPointAboveMesh(jumpTarget, height, 0.f, 1, 0) != 0) {
      return;
    }
  }
  const CJumpCalculations jump(MakeJumpParameters(collision), collision.EntityGOC()->Placement().mTranslation,
                               jumpTarget);
  physics->State().SetVelocity(jump.mVelocity);
  mJumpTarget = jumpTarget;
}

void CCreatureActionLeap::LeapActionJump(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                         const float dt) {
  if (msg == kFSM_Activate) {
    GetPrimaryAnimationControllerComponent(mgr)->MovementHandler().SetFlags(
        CAnimationMovementHandler::skMovementFlagsStopTranslation);
    mOnLaunchSlot = GetAnimationControllerProxy(mgr)->GetController().JumpState().ConnectOnLaunchSignal(
        TFunctorR< void, CStateManager& >(this, &CCreatureActionLeap::OnJumpAnimStateLaunchCallback));
  } else if (msg == kFSM_Update) {
    CAnimationController& controller = GetAnimationControllerProxy(mgr)->GetController();
    CAnimationControllerGOC* const primary = GetPrimaryAnimationControllerComponent(mgr);
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mEntityId);
    const CEntityGOC* const entity = component ? component->EntityGOC() : nullptr;
    const CSteeringGOC* const steering = GetSteeringComponent(mgr);
    const bool rotates = steering && steering->GetFaceTargetMode() == CSteeringGOC::kFTM_Rotate;
    if (uint(controller.JumpState().GetState()) <= CAnimCtrlState_Jump::kJS_Loop && !rotates) {
      const CVector3f& own = entity->Placement().mTranslation;
      CVector3f facing(mJumpTarget.GetX() - own.GetX(), 0.f, mJumpTarget.GetZ() - own.GetZ());
      if (facing.IsNormalizable()) {
        facing.NormalizeOrZero();
        primary->AnimationController().SetTargetFacing(facing);
      }
    }
    const CAnimCtrlState_Jump::EJumpState state = controller.JumpState().GetState();
    if ((state == CAnimCtrlState_Jump::kJS_Land || state == CAnimCtrlState_Jump::kJS_4) &&
        CAnimationMovementHandler::skMovementFlagsNone.GetBits() != primary->MovementHandler().GetFlags().GetBits()) {
      primary->MovementHandler().SetFlags(CAnimationMovementHandler::skMovementFlagsNone);
    }
  } else if (msg == kFSM_Deactivate) {
    GetPrimaryAnimationControllerComponent(mgr)->MovementHandler().SetFlags(
        CAnimationMovementHandler::skMovementFlagsNone);
    mOnLaunchSlot.reset();
    mIsOver = true;
  }
  GetAnimationControllerProxy(mgr)->JumpAnimation(mgr, msg, properties, dt);
}

void CCreatureActionLeap::OnJumpAnimStateLaunchCallback(CStateManager& mgr) {
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (!target) {
    return;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mEntityId);
  if (const CEntityGOC* entity = component ? component->EntityGOC() : nullptr) {
    const CCreatureAccess access(*entity);
    AdjustVelocityPostLaunchAnim(mgr, access, *GetPhysicsComponent(mgr), *target);
  }
}

CAnimationControllerProxy* CCreatureActionLeap::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
      ->GetProxy();
}

CCreatureTargetingGOC* CCreatureActionLeap::GetTargetingComponent(const CStateManager& mgr) const {
  return const_cast< CCreatureTargetingGOC* >(
      CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId)));
}

CSteeringGOC* CCreatureActionLeap::GetSteeringComponent(const CStateManager& mgr) const {
  return const_cast< CSteeringGOC* >(
      CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId)));
}

CAnimationControllerGOC* CCreatureActionLeap::GetPrimaryAnimationControllerComponent(const CStateManager& mgr) const {
  return const_cast< CAnimationControllerGOC* >(
      CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId)));
}

CDynamicActorCollisionGOC* CCreatureActionLeap::GetPhysicsComponent(const CStateManager& mgr) const {
  return const_cast< CDynamicActorCollisionGOC* >(
      CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCollisionId)));
}

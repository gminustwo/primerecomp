#include "MetroidPrime/Components/CCreatureHitReactionBehaviorGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CAnimationMovementHandler.hpp"
#include "MetroidPrime/CDamageDescriptor.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureProneBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/NJumpUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureHitReactionBehavior.hpp"
#include "rstl/reserve_more.hpp"

static const float skProbeDepth = 0.5f;

static inline void KeepOnlyVerticalVelocity(CStateManager& mgr, CCreatureMovementGOC& movement) {
  movement.SetVelocityWR(mgr, movement.GetVelocityWR(mgr).GetY() * CVector3f(0.f, 1.f, 0.f));
}

COMPONENT_CASTS_SOURCE(CCreatureHitReactionBehaviorGOC, 0xcdb24fad)

COMPONENT_TYPE_SOURCE(CCreatureHitReactionBehaviorGOC, 0xcdb24fad)

void CCreatureHitReactionBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  }
}

void CCreatureHitReactionBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureHitReactionBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CCreatureHitReactionBehaviorGOC::CCreatureHitReactionBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mHealthId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mPhysicsId(kInvalidUniqueId)
, mProneBehaviorId(kInvalidUniqueId)
, mKnockbackDirection(0.f, 0.f, 0.f)
, mSetDamageInfo()
, mAttackerTransform(CTransform4f::skIdentity)
, mContactZone(NContactUtils::EContactZone(-1))
, mProceduralDirection(0.f, 0.f, 0.f)
, mProceduralDistance(0.f)
, x228_(0)
, mInHitReaction(false)
, mInKnockback(false)
, mLogic(IHitReactionLogic::BuildFromScriptData(
      InterfaceOf< SLdrIHitReactionLogic >(Properties< SLdrCreatureHitReactionBehavior >().x8_)))
, mOldMovementFlags(0) {}

CCreatureHitReactionBehaviorGOC::~CCreatureHitReactionBehaviorGOC() {}

void CCreatureHitReactionBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CacheRequiredComponents()) {
    mProneBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureProneBehavior));
    ConnectFunctors(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreatureHitReactionBehaviorGOC::CacheRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mHealthId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureHealth));
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  mPhysicsId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
  const TUniqueId rules = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureRules));
  return mAnimationControllerId != kInvalidUniqueId && mHealthId != kInvalidUniqueId &&
         mMovementId != kInvalidUniqueId && mPhysicsId != kInvalidUniqueId && rules != kInvalidUniqueId;
}

void CCreatureHitReactionBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureHitReactionBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CCreatureRulesGOC* const rules = FindComponent< CCreatureRulesGOC >(mgr, entity, kGOC_CreatureRules)) {
    rules->ConnectKnockbackReaction({this, &CCreatureHitReactionBehaviorGOC::CacheKnockbackInfo});
    rules->ConnectCalculateHitReactContactZone({this, &CCreatureHitReactionBehaviorGOC::CalculateContactZone});
    rules->ConnectCalculateKnockBackContactZone({this, &CCreatureHitReactionBehaviorGOC::CalculateContactZone});
    mSetDamageInfo = {rules, &CCreatureRulesGOC::OverrideDamageInfo};
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureHitReactionBehaviorGOC::Reset});
  }
  const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr))
      ->ConnectMovementContextChanged({this, &CCreatureHitReactionBehaviorGOC::MovementContextChanged});
}

NGeneration::EResetResult
CCreatureHitReactionBehaviorGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  if (CacheRequiredComponents()) {
    mProneBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureProneBehavior));
    Reset(mgr, NResetObject::SResetContext(0));
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

void CCreatureHitReactionBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mKnockbackDirection = CVector3f(0.f, 0.f, 0.f);
  mAttackerTransform = CTransform4f::skIdentity;
  mContactZone = NContactUtils::EContactZone(-1);
  mInHitReaction = false;
  mInKnockback = false;
  mDamageInfo.clear();
  mProceduralDirection = CVector3f(0.f, 0.f, 0.f);
  mProceduralDistance = 0.f;
  x228_ = 0;
  mOldMovementFlags = 0;
}

const CAnimationControllerGOC*
CCreatureHitReactionBehaviorGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CCreatureHealthGOC* CCreatureHitReactionBehaviorGOC::GetCreatureHealthGOC(const CStateManager& mgr) const {
  return CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHealthId));
}

const CCreatureMovementGOC* CCreatureHitReactionBehaviorGOC::GetCreatureMovementGOC(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

const CDynamicActorCollisionGOC* CCreatureHitReactionBehaviorGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId));
}

const CCreatureProneBehaviorGOC*
CCreatureHitReactionBehaviorGOC::GetCreatureProneBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureProneBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mProneBehaviorId));
}

void CCreatureHitReactionBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("HitReaction_WillHitWall"), {this, &CCreatureHitReactionBehaviorGOC::WillHitWall}},
      {FSM_NAME("HitReaction_IsOnGround"), {this, &CCreatureHitReactionBehaviorGOC::IsOnGround}},
      {FSM_NAME("HitReaction_ShouldKnockback"), {this, &CCreatureHitReactionBehaviorGOC::ShouldKnockback}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("HitReaction"), {this, &CCreatureHitReactionBehaviorGOC::HitReaction}},
      {FSM_NAME("KnockbackReactionLaunch"), {this, &CCreatureHitReactionBehaviorGOC::KnockbackReactionLaunch}},
      {FSM_NAME("KnockbackReactionArc"), {this, &CCreatureHitReactionBehaviorGOC::KnockbackReactionArc}},
      {FSM_NAME("KnockbackReactionLoop"), {this, &CCreatureHitReactionBehaviorGOC::KnockbackReactionLoop}},
      {FSM_NAME("KnockbackReactionLand"), {this, &CCreatureHitReactionBehaviorGOC::KnockbackReactionLand}},
      {FSM_NAME("KnockbackReactionWallLaunch"), {this, &CCreatureHitReactionBehaviorGOC::KnockbackReactionWallLaunch}},
      {FSM_NAME("KnockbackReactionWallArc"), {this, &CCreatureHitReactionBehaviorGOC::KnockbackReactionWallArc}},
      {FSM_NAME("KnockbackReactionWallLoop"), {this, &CCreatureHitReactionBehaviorGOC::KnockbackReactionWallLoop}},
      {FSM_NAME("KnockbackReactionWallLand"), {this, &CCreatureHitReactionBehaviorGOC::KnockbackReactionWallLand}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

void CCreatureHitReactionBehaviorGOC::CacheKnockbackInfo(const CStateManager& mgr, const CVector3f& direction,
                                                         const TUniqueId id, const NContactUtils::EContactZone zone,
                                                         const CDamageInfo& damage) {
  mKnockbackDirection = direction;
  mContactZone = zone;
  mDamageInfo = damage;
  const CGameObjectComponent* const attacker = mgr.GetObjectManager().GetComponentByIdEvenIfInLimbo(id);
  mAttackerTransform = attacker != nullptr && attacker->EntityGOC() != nullptr
                           ? attacker->EntityGOC()->Placement().mTransform
                           : CTransform4f::skIdentity;
}

const NContactUtils::EContactZone
CCreatureHitReactionBehaviorGOC::CalculateContactZone(const CStateManager& mgr, const TUniqueId id,
                                                      const NContactUtils::EContactZone zone,
                                                      const CDamageDescriptor& damage) const {
  if (const IHitReactionLogic* const logic = mLogic.get()) {
    return logic->CalculateContactZone(*GetAnimationControllerGOC(mgr)->GetProxy(), *GetCreatureMovementGOC(mgr), mgr,
                                       id, zone, damage);
  }
  return NContactUtils::kCZ_Unknown3;
}

void CCreatureHitReactionBehaviorGOC::MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement,
                                                             const NActorMovement::EContext context) {
  if ((mInHitReaction || mInKnockback) && context == NActorMovement::kC_Unknown0) {
    movement.Stop(mgr);
  }
}

bool CCreatureHitReactionBehaviorGOC::WillHitWall(CStateManager& mgr, const CFSMProperties& properties) const {
  if (!mInKnockback) {
    return false;
  }
  const float distance = Properties< SLdrCreatureHitReactionBehavior >().mWallCheckDistance;
  if (close_enough(distance, 0.f)) {
    return NJumpUtils::IsOnWall(mgr, GetAnimationControllerGOC(mgr)->GetAnimationController());
  }
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    const CVector3f direction =
        CVector3f(mKnockbackDirection.GetX(), 0.f, mKnockbackDirection.GetZ()).AsNormalizedOrZero();
    if (!close_enough(direction, CVector3f::skZeroVector, 0.0001f)) {
      const CVector3f& position = EntityGOC()->Placement().mTranslation;
      const CFixedLengthRay ray(position, distance * direction + position);
      return NPhysicsCollision::RayIntersection_Boolean(
                 *mgr.PhysicsWorld(), ray, *physics->GetState().GetCollisionFilter(), physics->GetId()) != 0;
    }
  }
  return false;
}

bool CCreatureHitReactionBehaviorGOC::IsOnGround(CStateManager& mgr, const CFSMProperties& properties) const {
  return NJumpUtils::IsOnGround(mgr, GetAnimationControllerGOC(mgr)->GetAnimationController());
}

// Where the hit animation would end in a wall or past an edge.
bool CCreatureHitReactionBehaviorGOC::ShouldKnockback(CStateManager& mgr, const CFSMProperties& properties) const {
  if (mInHitReaction || mInKnockback || !Properties< SLdrCreatureHitReactionBehavior >().x28_) {
    return false;
  }
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(EntityGOC()->GetArea()->GetId());
  if (!area) {
    return false;
  }
  const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr);
  if (physics == nullptr) {
    return false;
  }
  const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr);
  const CAnimationController& controller = animation->GetAnimationController();
  CPASAnimParmData::Parms wanted(8, CPASAnimParm::NoParameter());
  for (int i = 0; i < 5; ++i) {
    wanted[i] = CPASAnimParm::FromEnum(0);
  }
  const rstl::optional_object< CFSMParameterData > remapped =
      controller.ParameterRemap(mgr, CFSMParameterData(0x7a33b4ff, wanted));
  const CPASAnimParmData parameters(0x7a33b4ff, remapped.valid() ? remapped->GetParms() : wanted);
  const CChar& character = animation->GetProxy()->GetAnimationData();
  const int anim = character.FindBestPASAnimation(parameters, area->Random(), -1).second;
  if (anim == -1) {
    return false;
  }
  CCoordsNoScale buffer;
  const CCoordsNoScale* const movement = character.GetAverageMovement(anim, &buffer);
  if (movement == nullptr) {
    return false;
  }
  CVector3f direction = movement->GetTranslation();
  const float length = direction.NormalizeOrZeroWithMagnitude();
  if (close_enough(length, 0.f)) {
    return false;
  }
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  const CVector3f target = EntityGOC()->Placement().mTransform *
                           (direction * (length + Properties< SLdrCreatureHitReactionBehavior >().x24_));
  const CFixedLengthRay forward(position, target);
  if (NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), forward,
                                                 *physics->GetState().GetCollisionFilter(), physics->GetId()) != 0) {
    return true;
  }
  const CFixedLengthRay down(target, target + CVector3f(0.f, -skProbeDepth, 0.f));
  return NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), down,
                                                    *physics->GetState().GetCollisionFilter(), physics->GetId()) == 0;
}

void CCreatureHitReactionBehaviorGOC::HitReaction(CStateManager& mgr, EFSMStateMsg msg,
                                                  const CFSMProperties& properties, float dt) {
  CommonFSMStateHandler(mgr, msg, dt);
  GetAnimationControllerGOC(mgr)->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::KnockbackReactionLaunch(CStateManager& mgr, EFSMStateMsg msg,
                                                              const CFSMProperties& properties, float dt) {
  const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr);
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const CVector3f position = xf.GetTranslation();
  if (msg == kFSM_Activate) {
    mInKnockback = true;
    if (mDamageInfo.valid()) {
      mSetDamageInfo(*mDamageInfo);
      if (CCreatureProneBehaviorGOC* const prone =
              const_cast< CCreatureProneBehaviorGOC* >(GetCreatureProneBehaviorGOC(mgr))) {
        prone->SetDuration(mDamageInfo->GetProneDuration());
      }
    }
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(true);
    const CVector3f snap = NContactUtils::CalculateSnapVector(mContactZone, mKnockbackDirection, mDamageInfo, xf,
                                                              mAttackerTransform, *this);
    if (snap != CVector3f(0.f, 0.f, 0.f)) {
      const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr))
          ->Teleport(mgr, CTransform4f::LookAt(position, snap + position, CVector3f::skUpVector, 1.9073486e-06f),
                     CPhysicsObject::ERetainPrevious(1));
    }
    if (CPhysicsObject* const physics =
            const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->PhysicsObject(mgr)) {
      physics->State().SetConstantForce(CVector3f::skZeroVector);
    }
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
        ->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
  } else if (msg == kFSM_Deactivate) {
    mInKnockback = false;
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->ResetGravity(mgr);
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(false);
  }
  animation->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::KnockbackReactionArc(CStateManager& mgr, EFSMStateMsg msg,
                                                           const CFSMProperties& properties, float dt) {
  const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr);
  if (msg == kFSM_Activate) {
    mInKnockback = true;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(true);
    if (CPhysicsObject* const physics =
            const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->PhysicsObject(mgr)) {
      physics->State().SetConstantForce(CVector3f::skZeroVector);
    }
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
        ->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
  } else if (msg == kFSM_Deactivate) {
    if (CPhysicsObject* const physics =
            const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->PhysicsObject(mgr)) {
      // It keeps the speed that the animation had.
      const CVector3f moved = EntityGOC()->Placement().mTransform.Rotate(
          GetAnimationControllerGOC(mgr)->GetMovementHandler().GetAdjustedTranslation());
      physics->State().SetVelocity((dt > 0.f ? 1.f / dt : 1.f) * moved);
    }
    mInKnockback = false;
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->ResetGravity(mgr);
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(false);
  }
  animation->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::KnockbackReactionLoop(CStateManager& mgr, EFSMStateMsg msg,
                                                            const CFSMProperties& properties, float dt) {
  const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr);
  if (msg == kFSM_Activate) {
    mInKnockback = true;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(true);
  } else if (msg == kFSM_Deactivate) {
    mInKnockback = false;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(false);
  }
  animation->GetProxy()->LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::KnockbackReactionLand(CStateManager& mgr, EFSMStateMsg msg,
                                                            const CFSMProperties& properties, float dt) {
  const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr);
  if (msg == kFSM_Activate) {
    mInKnockback = true;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(true);
  } else if (msg == kFSM_Deactivate) {
    mInKnockback = false;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(false);
  }
  animation->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::KnockbackReactionWallLaunch(CStateManager& mgr, EFSMStateMsg msg,
                                                                  const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mInKnockback = true;
    KeepOnlyVerticalVelocity(mgr, *const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr)));
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(true);
  } else if (msg == kFSM_Deactivate) {
    mInKnockback = false;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(false);
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::KnockbackReactionWallArc(CStateManager& mgr, EFSMStateMsg msg,
                                                               const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mInKnockback = true;
    KeepOnlyVerticalVelocity(mgr, *const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr)));
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(true);
  } else if (msg == kFSM_Deactivate) {
    mInKnockback = false;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(false);
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::KnockbackReactionWallLoop(CStateManager& mgr, EFSMStateMsg msg,
                                                                const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mInKnockback = true;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(true);
  } else if (msg == kFSM_Deactivate) {
    mInKnockback = false;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(false);
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::KnockbackReactionWallLand(CStateManager& mgr, EFSMStateMsg msg,
                                                                const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mInKnockback = true;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(true);
  } else if (msg == kFSM_Deactivate) {
    mInKnockback = false;
    const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr))->SetInKnockback(false);
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureHitReactionBehaviorGOC::CommonFSMStateHandler(CStateManager& mgr, EFSMStateMsg msg, float dt) {
  CAnimationControllerGOC* const animation = const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr));
  switch (msg) {
  case kFSM_Activate: {
    mInHitReaction = true;
    mProceduralDirection = CVector3f(0.f, 0.f, 0.f);
    mProceduralDistance = 0.f;
    mOldMovementFlags = animation->MovementHandler().GetFlags().GetBits();
    if (mLogic.get() != nullptr && mLogic->ShouldUseProceduralKnockback()) {
      animation->MovementHandler().SetFlags(CAnimationMovementHandler::TMovementFlags(1));
    }
    if (mDamageInfo.valid()) {
      mSetDamageInfo(*mDamageInfo);
    }
    if (mLogic.get() == nullptr) {
      return;
    }
    const bool snaps = mLogic->ShouldSnapBasedOnContactZone(mContactZone);
    if (snaps || ShouldUseProceduralKnockback()) {
      const CTransform4f& xf = EntityGOC()->Placement().mTransform;
      const CVector3f position = xf.GetTranslation();
      if (snaps) {
        const CVector3f snap = NContactUtils::CalculateSnapVector(mContactZone, mKnockbackDirection, mDamageInfo, xf,
                                                                  mAttackerTransform, *this);
        if (snap != CVector3f(0.f, 0.f, 0.f)) {
          const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr))
              ->Teleport(mgr, CTransform4f::LookAt(position, snap + position, CVector3f::skUpVector, 1.9073486e-06f),
                         CPhysicsObject::ERetainPrevious(1));
        }
      }
      if (ShouldUseProceduralKnockback()) {
        const CVector3f away = position - mAttackerTransform.GetTranslation();
        mProceduralDirection = away.IsNormalizable() ? away.AsNormalized() : -xf.GetColumn(2);
        mProceduralDistance = mLogic->ProceduralKnockbackDistance(mDamageInfo);
      }
      mAttackerTransform = CTransform4f::skIdentity;
    }
    break;
  }
  case kFSM_Update: {
    const float rate = Properties< SLdrCreatureHitReactionBehavior >().x18_;
    if (!close_enough(rate, 1.f)) {
      animation->GetProxy()->GetController().MultiplyPlaybackRateForPrototyping(rate);
    }
    if (mProceduralDistance > 0.f && ShouldUseProceduralKnockback()) {
      const CVector3f position = EntityGOC()->Placement().mTransform.GetTranslation();
      const float left = mProceduralDistance;
      const float step = CMath::NeonMin(left, mLogic->ProceduralKnockbackDistance(mDamageInfo) * dt /
                                                  mLogic->ProceduralKnockbackDuration());
      mProceduralDistance -= step;
      const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr))
          ->MoveToWR(mgr, position + step * mProceduralDirection);
      return;
    }
    mProceduralDistance = 0.f;
    break;
  }
  case kFSM_Deactivate:
    mInHitReaction = false;
    if (mOldMovementFlags != animation->MovementHandler().GetFlags().GetBits()) {
      animation->MovementHandler().SetFlags(CAnimationMovementHandler::TMovementFlags(mOldMovementFlags));
    }
    break;
  }
}

bool CCreatureHitReactionBehaviorGOC::ShouldUseProceduralKnockback() const {
  if (mLogic.get() == nullptr || !mLogic->ShouldUseProceduralKnockback()) {
    return false;
  }
  for (const TFunctorR< const bool >& callback : mAllowProceduralKnockback) {
    if (!callback()) {
      return false;
    }
  }
  return true;
}

const NCommonFunctors::EUpdateResult CCreatureHitReactionBehaviorGOC::ProcessSteeringHandler(CStateManager& mgr,
                                                                                             const float dt) {
  return NCommonFunctors::EUpdateResult(mInHitReaction || mInKnockback);
}

void CCreatureHitReactionBehaviorGOC::ConnectAllowProceduralKnockback(
    const TAllowProceduralKnockbackCallback& callback) {
  rstl::reserve_more(mAllowProceduralKnockback, 1);
  mAllowProceduralKnockback.push_back(callback);
}

COMPONENT_CONSTRUCT(CCreatureHitReactionBehaviorGOC)
COMPONENT_SIZE(CCreatureHitReactionBehaviorGOC)

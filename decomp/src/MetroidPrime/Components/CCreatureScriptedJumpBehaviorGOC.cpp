#include "MetroidPrime/Components/CCreatureScriptedJumpBehaviorGOC.hpp"

#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CAnimationMovementHandler.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTerrainAlignment.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTerrainAlignmentGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureScriptedJumpBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedJumpData.hpp"
#include "rstl/vector.hpp"

COMPONENT_CASTS_SOURCE(CCreatureScriptedJumpBehaviorGOC, 0x51422a18)

COMPONENT_TYPE_SOURCE(CCreatureScriptedJumpBehaviorGOC, 0x51422a18)

void CCreatureScriptedJumpBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureScriptedJumpBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureScriptedJumpBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCreatureScriptedJumpBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CCreatureScriptedJumpBehaviorGOC::CCreatureScriptedJumpBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, x40_(-1)
, mData(nullptr)
, mAnimationControllerId(kInvalidUniqueId)
, mPhysicsId(kInvalidUniqueId)
, mTerrainAlignmentId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mSpeed(0.f)
, mWantedLength(0.f)
, mLength(0.f)
, mSplineLength(0.f)
, mAnimation(CDataEnumValue::Invalid())
, mLanded(false)
, mJumping(false) {}

CCreatureScriptedJumpBehaviorGOC::~CCreatureScriptedJumpBehaviorGOC() {}

bool CCreatureScriptedJumpBehaviorGOC::CacheRequiredComponents(const CStateManager& mgr) {
  bool found = true;
  if (const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(
          EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController)))) {
    mAnimationControllerId = component->GetUniqueId();
  } else {
    found = false;
  }
  if (const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(
          EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision)))) {
    mPhysicsId = component->GetUniqueId();
  } else {
    found = false;
  }
  mTerrainAlignmentId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_TerrainAlignment));
  found &= mTerrainAlignmentId != kInvalidUniqueId;
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  found &= mMovementId != kInvalidUniqueId;
  return found;
}

void CCreatureScriptedJumpBehaviorGOC::ConnectCallbacks(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureScriptedJumpBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureScriptedJumpBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

void CCreatureScriptedJumpBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mAnimation = CDataEnumValue::Invalid();
  mData = nullptr;
  mJumping = false;
}

void CCreatureScriptedJumpBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ScriptedJump_ShouldJump"), {this, &CCreatureScriptedJumpBehaviorGOC::ShouldJump}},
      {FSM_NAME("ScriptedJump_ShouldLand"), {this, &CCreatureScriptedJumpBehaviorGOC::ShouldLand}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("ScriptedJump_UpdateLandedState"), {this, &CCreatureScriptedJumpBehaviorGOC::UpdateLandedState}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("ScriptedJump_Launch"), {this, &CCreatureScriptedJumpBehaviorGOC::Launch}},
      {FSM_NAME("ScriptedJump_Arc"), {this, &CCreatureScriptedJumpBehaviorGOC::Arc}},
      {FSM_NAME("ScriptedJump_Fall"), {this, &CCreatureScriptedJumpBehaviorGOC::Fall}},
      {FSM_NAME("ScriptedJump_Land"), {this, &CCreatureScriptedJumpBehaviorGOC::Land}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("ScriptedJump"), {this, &CCreatureScriptedJumpBehaviorGOC::ScriptedJump}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

bool CCreatureScriptedJumpBehaviorGOC::ShouldJump(CStateManager& mgr, const CFSMProperties& properties) const {
  return mAnimation.IsValid();
}

bool CCreatureScriptedJumpBehaviorGOC::ShouldLand(CStateManager& mgr, const CFSMProperties& properties) const {
  return ShouldLand();
}

bool CCreatureScriptedJumpBehaviorGOC::ShouldLand() const {
  static const float skDistanceSquared = 0.25f; // the name is a guess
  return (EntityGOC()->Placement().mTranslation - mTarget).MagSquared() <= skDistanceSquared;
}

void CCreatureScriptedJumpBehaviorGOC::UpdateLandedState(CStateManager& mgr, const CFSMProperties& properties,
                                                         const float dt) {
  Land(mgr, true);
}

void CCreatureScriptedJumpBehaviorGOC::Launch(CStateManager& mgr, const EFSMStateMsg msg,
                                              const CFSMProperties& properties, const float dt) {
  switch (msg) {
  case kFSM_Activate:
    Animation(mgr).MovementHandler().SetFlags(CAnimationMovementHandler::skMovementFlagsStopTranslation);
    break;
  case kFSM_Deactivate:
    Animation(mgr).MovementHandler().SetFlags(CAnimationMovementHandler::skMovementFlagsNone);
    break;
  default:
    break;
  }
  Animation(mgr).GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureScriptedJumpBehaviorGOC::Arc(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                           const float dt) {
  switch (msg) {
  case kFSM_Activate: {
    Movement(mgr).EnableGravity(mgr, false);
    Movement(mgr).SetMovementContext(mgr, NActorMovement::kC_Unknown2);
    Movement(mgr).SetUsesWorldUp(false);
    mSpeed = Properties< SLdrCreatureScriptedJumpBehavior >().x8_ * mData->x14_;
    CTerrainAlignmentGOC& terrain = TerrainAlignment(mgr);
    terrain.SetIsTerrainAlignmentActive(true);
    terrain.Set88(true);
    if (CTerrainAlignment* const alignment = terrain.Alignment()) {
      alignment->Set10F(false);
      const CVector3f way = (EntityGOC()->Placement().mTranslation - mTarget).AsNormalizedOrZero();
      mTargetPlane = alignment->SearchForTerrainAtPosition(mgr, *GetPhysicsGOC(mgr), mTarget, way,
                                                           rstl::optional_object< CVector3f >());
      if (mTargetPlane.valid()) {
        alignment->SetAlignmentMode(CTerrainAlignment::EAlignmentMode(3));
        alignment->SetD8(mTargetPlane->GetNormal());
      }
    }
    BuildJumpSpline();
    break;
  }
  case kFSM_Update:
    if (!PullTowardJumpSpline(mgr, dt)) {
      PullTowardTarget(mgr, dt);
    }
    break;
  default:
    break;
  }
  Animation(mgr).GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureScriptedJumpBehaviorGOC::Fall(CStateManager& mgr, const EFSMStateMsg msg,
                                            const CFSMProperties& properties, const float dt) {
  switch (msg) {
  case kFSM_Activate:
    mWantedLength = mLength;
    mSpeed = 2.f * (Properties< SLdrCreatureScriptedJumpBehavior >().x8_ * mData->x14_);
    break;
  case kFSM_Update:
    if (!PullTowardJumpSpline(mgr, dt)) {
      PullTowardTarget(mgr, dt);
    }
    break;
  default:
    break;
  }
  Animation(mgr).GetProxy()->LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureScriptedJumpBehaviorGOC::Land(CStateManager& mgr, const EFSMStateMsg msg,
                                            const CFSMProperties& properties, const float dt) {
  if (msg == kFSM_Activate) {
    Land(mgr, false);
  }
  Animation(mgr).GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureScriptedJumpBehaviorGOC::Land(CStateManager& mgr, bool force) {
  if ((!force && mLanded) || mgr.GetShutdownPhase() != CStateManager::kSP_Start) {
    return;
  }
  Movement(mgr).Stop(mgr);
  const bool floor = !mTargetPlane.valid() || NCollisionUtils::is_floor_normal(mTargetPlane->GetNormal());
  Movement(mgr).EnableGravity(mgr, floor);
  Movement(mgr).SetUsesWorldUp(floor);
  Movement(mgr).SetMovementContext(mgr, floor ? NActorMovement::kC_Unknown0 : NActorMovement::kC_Unknown5);
  if (CTerrainAlignment* const alignment = TerrainAlignment(mgr).Alignment()) {
    alignment->SetAlignmentMode(CTerrainAlignment::EAlignmentMode(floor ? 2 : 1));
  }
  mTargetPlane.clear();
  mLanded = true;
}

void CCreatureScriptedJumpBehaviorGOC::ScriptedJump(CStateManager& mgr, const EFSMStateMsg msg,
                                                    const CFSMProperties& properties, const float dt) {
  switch (msg) {
  case kFSM_Activate:
    mLanded = false;
    mJumping = true;
    break;
  case kFSM_Deactivate:
    Land(mgr, false);
    mAnimation = CDataEnumValue::Invalid();
    mData = nullptr;
    mJumping = false;
    break;
  default:
    break;
  }
}

void CCreatureScriptedJumpBehaviorGOC::PullTowardTarget(CStateManager& mgr, float dt) {
  const CVector3f& current = EntityGOC()->Placement().mTranslation;
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  const CVector3f way = mTarget - current;
  const CVector3f direction = way.AsNormalizedOrZero();
  const float step = mSpeed * dt;
  if (way.Magnitude() <= step) {
    xf.SetTranslation(mTarget);
  } else {
    xf.SetTranslation(direction * step + current);
  }
  Movement(mgr).Teleport(mgr, xf, CPhysicsObject::ERetainPrevious(1));
}

bool CCreatureScriptedJumpBehaviorGOC::PullTowardJumpSpline(CStateManager& mgr, float dt) {
  if (!(mLength < mSplineLength)) {
    return false;
  }
  const CVector3f& current = EntityGOC()->Placement().mTranslation;
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  mWantedLength += mSpeed * dt;
  if (mWantedLength >= mSplineLength) {
    mLength = mSplineLength;
    return false;
  }
  const CVector3f wanted = mSpline.GetInterpolatedSplinePointByLength(mWantedLength);
  const float covered = (current - mStart).Magnitude();
  const float closest = mSpline.FindClosestLengthOnSpline(mLength, current);
  const CVector3f reached = mSpline.GetInterpolatedSplinePointByLength(CMath::FastMax(covered, closest));
  const float part = AsReal(Properties< SLdrCreatureScriptedJumpBehavior >().xc_);
  const CVector3f position = wanted * part + reached * (1.f - part);
  mLength = mSpline.FindClosestLengthOnSpline(mLength, position);
  xf.SetTranslation(position);
  Movement(mgr).Teleport(mgr, xf, CPhysicsObject::ERetainPrevious(1));
  return true;
}

void CCreatureScriptedJumpBehaviorGOC::BuildJumpSpline() {
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  rstl::vector< CVector3f > points;
  points.resize(3);
  points[0] = position;
  points[2] = mTarget;
  points[1] =
      CVector3f((position.GetX() + mTarget.GetX()) * 0.5f, (position.GetY() + mTarget.GetY()) * 0.5f + mData->x10_,
                (position.GetZ() + mTarget.GetZ()) * 0.5f);
  mSpline.SetType(CMotionSpline::kST_CatmullRom);
  mSpline.Initialise(points);
  mWantedLength = 0.f;
  mLength = 0.f;
  mSplineLength = mSpline.GetLength();
  mStart = position;
}

const CAnimationControllerGOC*
CCreatureScriptedJumpBehaviorGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CDynamicActorCollisionGOC* CCreatureScriptedJumpBehaviorGOC::GetPhysicsGOC(CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId));
}

const CTerrainAlignmentGOC* CCreatureScriptedJumpBehaviorGOC::GetTerrainAlignmentGOC(const CStateManager& mgr) const {
  return CTerrainAlignmentGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTerrainAlignmentId));
}

const CCreatureMovementGOC* CCreatureScriptedJumpBehaviorGOC::GetMovementGOC(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

void CCreatureScriptedJumpBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CacheRequiredComponents(mgr)) {
    ConnectCallbacks(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CCreatureScriptedJumpBehaviorGOC::Jump(const CVector3f& target, const SLdrScriptedJumpData* data) {
  mAnimation = data->x8_;
  mData = data;
  mTarget = target;
}

const CDataEnumValue& CCreatureScriptedJumpBehaviorGOC::GetJumpAnimation() const {
  return mAnimation;
}

inline CAnimationControllerGOC& CCreatureScriptedJumpBehaviorGOC::Animation(const CStateManager& mgr) const {
  return const_cast< CAnimationControllerGOC& >(*GetAnimationControllerGOC(mgr));
}

inline CCreatureMovementGOC& CCreatureScriptedJumpBehaviorGOC::Movement(const CStateManager& mgr) const {
  return const_cast< CCreatureMovementGOC& >(*GetMovementGOC(mgr));
}

inline CTerrainAlignmentGOC& CCreatureScriptedJumpBehaviorGOC::TerrainAlignment(const CStateManager& mgr) const {
  return const_cast< CTerrainAlignmentGOC& >(*GetTerrainAlignmentGOC(mgr));
}

COMPONENT_CONSTRUCT(CCreatureScriptedJumpBehaviorGOC)
COMPONENT_SIZE(CCreatureScriptedJumpBehaviorGOC)

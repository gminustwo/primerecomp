#include "MetroidPrime/CAnimState_Turn.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/InvalidIds.hpp"

CAnimState_Turn::CAnimState_Turn()
: mAnimationControllerId(kInvalidUniqueId), mDirection(0.f, 0.f, 0.f), mTurning(false) {}

CAnimState_Turn::~CAnimState_Turn() {}

void CAnimState_Turn::Configure(CAnimationControllerGOC& controller) {
  mAnimationControllerId = controller.GetUniqueId();
}

void CAnimState_Turn::Reset() {
  mDirection = CVector3f(0.f, 0.f, 0.f);
  mTurning = false;
}

void CAnimState_Turn::ResetForGeneration(CAnimationControllerGOC& controller) {
  Reset();
  Configure(controller);
}

void CAnimState_Turn::SetupTurn(const CVector3f& direction) {
  mDirection = direction;
  mTurning = true;
}

void CAnimState_Turn::Turn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  switch (msg) {
  case kFSM_Activate:
    AnimationController(mgr)->AnimationController().SetTargetFacing(mDirection);
    break;
  case kFSM_Deactivate:
    AnimationController(mgr)->MovementHandler().SetRotationScale(1.f);
    mTurning = false;
    break;
  default:
    break;
  }
  AnimationControllerProxy(mgr)->AnimPlaybackParmsFunctorUpdate(
      msg, {this, &CAnimState_Turn::UpdateTurnAnimPlaybackParms});
  if (properties.IsDataType(0x76e28008)) { // PASMasterSlaveOneShot
    AnimationControllerProxy(mgr)->PASMasterSlaveOneShotAnimation(mgr, msg, properties, dt);
  } else if (properties.IsDataType(0x427b1f08)) { // MasterSlaveOneShot
    AnimationControllerProxy(mgr)->MasterSlaveOneShotAnimation(mgr, msg, properties, dt);
  } else {
    AnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
  }
}

CAnimationControllerGOC* CAnimState_Turn::AnimationController(CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAnimationControllerId));
}

// Turns by as much more or less than the animation does by itself that it ends in the direction.
void CAnimState_Turn::UpdateTurnAnimPlaybackParms(CStateManager& mgr, CAnimPlaybackParms& parms) {
  if (parms.GetAnim() == uint(-1)) {
    return;
  }
  CCoordsNoScale buffer;
  const CCoordsNoScale* const movement =
      AnimationControllerProxy(mgr)->GetController().GetChar().GetAverageMovement(parms.GetAnim(), &buffer);
  if (movement == nullptr) {
    return;
  }
  const float wanted = GetTurnAngle(mgr, mDirection);
  const CTransform4f& xf = AnimationControllerProxy(mgr)->GetEntity().Placement().mTransform;
  const CVector3f forward = xf.GetColumn(2);
  const CQuaternion rotation = CQuaternion::Multiply(CQuaternion::FromMatrix(xf), movement->GetRotation());
  const float angle = CVector3f::GetAngleDiff(forward, rotation.Transform(CVector3f::skForwardVector));
  const float turned = CRelAngle::FromRadians(wanted >= 0.f ? angle : -angle).AsDegrees();
  float scale = 1.f;
  if (!close_enough(turned, 0.f)) {
    scale = (CRelAngle::FromRadians(wanted).AsDegrees() - turned) / turned + 1.f;
  }
  AnimationController(mgr)->MovementHandler().SetRotationScale(scale);
}

CAnimationControllerProxy* CAnimState_Turn::AnimationControllerProxy(CStateManager& mgr) const {
  return AnimationController(mgr)->GetProxy();
}

const CAnimationControllerProxy* CAnimState_Turn::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return GetAnimationController(mgr)->GetProxy();
}

float CAnimState_Turn::GetTurnAngle(const CStateManager& mgr, const CVector3f& direction) const {
  const CTransform4f& xf = GetAnimationControllerProxy(mgr)->GetEntity().Placement().mTransform;
  const CUnitVector3f up(xf.GetColumn(1));
  const CPlane ground(up, CVector3f::Dot(up, CVector3f(0.f, 0.f, 0.f)));
  const CVector3f to = ground.GetClosestPoint(direction);
  if (to.IsNormalizable()) {
    const float angle = CVector3f::GetAngleDiff(to, xf.GetColumn(2));
    return CVector3f::Dot(xf.GetColumn(0), to) >= 0.f ? angle : -angle;
  }
  return 0.f;
}

const CAnimationControllerGOC* CAnimState_Turn::GetAnimationController(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

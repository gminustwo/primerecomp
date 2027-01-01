#include "Kyoto/Physics/CPhysicsEulerIntegrator.hpp"

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CNUQuaternion.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"

static const CFourCC kType('E', 'U', 'L', 'R');

static inline CVector3f get_linear_velocity(const CPhysicsState& state, float dt) {
  const float inverseMass = 1.f / state.GetMass();
  return state.GetVelocity() + (state.GetConstantForce() + state.GetForce()) * inverseMass * dt +
         state.GetImpulse() * inverseMass;
}

static inline CMatrix3f get_inverted_inertia(const CPhysicsState& state) {
  const CVector3f& moment = state.GetMomentOfInertia();
  return CMatrix3f(1.f / moment.GetX(), 0.f, 0.f, 0.f, 1.f / moment.GetY(), 0.f, 0.f, 0.f, 1.f / moment.GetZ());
}

CVector3f CPhysicsEulerIntegrator::CalculateLinearVelocityFromForces(const CPhysicsState& state, float dt) const {
  return get_linear_velocity(state, dt);
}

CAxisAngle CPhysicsEulerIntegrator::CalculateAngularVelocityFromForces(const CPhysicsState& state, float dt) const {
  const CAxisAngle torque(state.GetConstantTorque() + state.GetTorque());
  const CAxisAngle impulse = state.GetAngularImpulse();
  if (close_enough(torque, CAxisAngle::ZeroRotation(), 0.005f) &&
      close_enough(impulse, CAxisAngle::ZeroRotation(), 0.005f)) {
    return state.GetAngularVelocity();
  }
  const CMatrix3f rotation = state.GetRotation().BuildTransform();
  const CMatrix3f inverted = rotation * get_inverted_inertia(state);
  const CVector3f fromTorque = rotation.TransposeMultiply(inverted * torque);
  const CVector3f fromImpulse = rotation.TransposeMultiply(inverted * impulse);
  return CAxisAngle(state.GetAngularVelocity() + fromTorque * dt + fromImpulse);
}

void CPhysicsEulerIntegrator::ApplyForces(const CPhysicsWorld&, CPhysicsState& state, float dt) const {
  state.SetVelocity(get_linear_velocity(state, dt));
  state.SetAngularVelocity(CalculateAngularVelocityFromForces(state, dt));
}

void CPhysicsEulerIntegrator::PreApplyForces(const CPhysicsWorld&, CPhysicsState& state, float dt) const {
  state.SetVelocity(get_linear_velocity(state, dt));
  state.SetAngularVelocity(CalculateAngularVelocityFromForces(state, dt));
}

void CPhysicsEulerIntegrator::PostApplyForces(const CPhysicsWorld&, CPhysicsState&, float) const {}

CPhysicsMotionState CPhysicsEulerIntegrator::PredictMotion(const CPhysicsWorld& world, const CPhysicsState& state,
                                                           float dt, EApplyExtraMotion extra) const {
  const float inverseMass = 1.f / state.GetMass();
  const CVector3f velocity = extra == kAEM_YesWithForces ? get_linear_velocity(state, dt) : state.GetVelocity();
  const CVector3f start = state.GetTranslation();
  const CVector3f move = (velocity + state.GetMomentumlessImpulse() * inverseMass) * dt;
  const CAxisAngle angularImpulse = state.GetMomentumlessAngularImpulse();
  CVector3f extraAngular = extra == kAEM_YesWithForces ? CalculateAngularVelocityFromForces(state, dt)
                                                       : CVector3f(0.f, 0.f, 0.f);
  if (!close_enough(angularImpulse, CAxisAngle::ZeroRotation(), 0.005f)) {
    const CMatrix3f rotation = state.GetRotation().BuildTransform();
    const CMatrix3f inverted = rotation * get_inverted_inertia(state);
    extraAngular = rotation.TransposeMultiply(inverted * angularImpulse);
  }
  CVector3f translation = start + move;
  const CAxisAngle angularVelocity = state.GetAngularVelocity();
  const CNUQuaternion turn = CNUQuaternion::BuildFromAxisAngle(CAxisAngle(extraAngular * dt)) *
                             CNUQuaternion::BuildFromAxisAngle(CAxisAngle(angularVelocity * dt));
  CQuaternion rotation = CQuaternion::Multiply(CQuaternion::FromNUQuaternion(turn), state.GetRotation());

  const TPhysicsObjectId controllerId = state.GetRiderController();
  if ((extra == kAEM_Yes || extra == kAEM_YesWithForces) && controllerId != kInvalidPhysicsObjectId) {
    if (const CPhysicsObject* object = world.GetPhysicsObjectById(controllerId)) {
      // Go where what it rides on goes.
      const CPhysicsState& controller =
          static_cast< const CPhysicsSimulationObject* >(object)->GetSimulationState();
      const CVector3f origin = -state.GetOrigin().AsCVector3f();
      const CVector3f to = controller.GetTranslationWithOffset(origin);
      const CVector3f from = controller.GetPreviousTranslationWithOffset(origin);
      CVector3f turned(0.f, 0.f, 0.f);
      if (!(controller.GetPreviousRotation() == controller.GetRotation())) {
        const CVector3f arm = state.GetTranslation() - from;
        const CQuaternion& previous = controller.GetPreviousRotation();
        const CQuaternion undo(previous.GetScalar(), -previous.GetVector());
        const CQuaternion controllerTurn = CQuaternion::Multiply(controller.GetRotation(), undo);
        if (close_enough(controllerTurn, CQuaternion::sNoRotation, 0.001f)) {
          const CMatrix3d undoMatrix = CAxisAngle::ToMatrix3d(CAxisAngle::FromQuaternion(
              CQuaternion(previous.GetScalar(), -previous.GetVector())));
          const CMatrix3d matrix = CAxisAngle::ToMatrix3d(CAxisAngle::FromQuaternion(controller.GetRotation()));
          const CMatrix3d both = matrix * undoMatrix;
          const CVector3d preciseArm(arm);
          turned = (both * preciseArm - preciseArm).AsCVector3f();
        } else {
          turned = controllerTurn.TransformLocal(arm) - arm;
        }
        // The rider only turns around the vertical axis.
        const CMatrix3f matrix = controllerTurn.BuildTransform();
        const CMatrix3f upright(matrix.Get(0, 0), 0.f, matrix.Get(0, 2), 0.f, 1.f, 0.f, matrix.Get(2, 0), 0.f,
                                matrix.Get(2, 2));
        rotation = CQuaternion::Multiply(rotation, CQuaternion::FromMatrix(upright.Orthonormalized()));
      }
      const CVector3f& riderVelocity = state.GetObjectState() == CPhysicsState::kOS_OnGround
                                           ? object->GetState().GetRiderVelocity()
                                           : CVector3f::skZeroVector;
      translation = translation + (to - from + turned) + riderVelocity * dt;
    }
  }
  return CPhysicsMotionState(translation, rotation.BuildNormalized(), velocity, angularVelocity);
}

void CPhysicsEulerIntegrator::PutTo(COutputStream& out) const { kType.PutTo(out); }

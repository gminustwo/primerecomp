#include "MetroidPrime/NTriggerForceUtils.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"

namespace NTriggerForceUtils {

// The force that lets the object reach the speed along the force's direction, but no more. The name is a guess.
static CVector3f limit_force(const CVector3f& force, const CVector3f& velocity, const CPhysicsObject& object, float speed,
                             float dt) {
  if (__builtin_fabsf(speed) < 0.00001f || !force.IsNormalizable()) {
    return force;
  }
  const CVector3f direction = force.AsNormalized();
  const CPhysicsState& state = object.GetState();
  const float mass = state.GetMass();
  if (!(CVector3f::Dot(direction, velocity + (1.f / mass) * (force * dt)) > speed)) {
    return force;
  }
  const CVector3f needed =
      (1.f / dt) * (mass * (direction * speed - direction * CVector3f::Dot(direction, velocity)));
  const CVector3f result =
      needed - direction * CVector3f::Dot(direction, state.GetConstantForce() + state.GetForce());
  return CVector3f::Dot(direction, result) < 0.f ? CVector3f::skZeroVector : result;
}

void ApplyForceToPhysicsObject(CStateManager& mgr, CDynamicActorCollisionGOC& collision, const CVector3f& force,
                               float x1c, float x20, float dt, TUniqueId trigger) {
  const CPhysicsObject* const object = collision.PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  CVector3f velocity = object->GetState().GetVelocity();
  CVector3f limited = limit_force(force, velocity, *object, x1c, dt);
  if (x20 > 0.f) {
    velocity = object->GetState().GetVelocity();
    const CVector3f other = limit_force(force, velocity, *object, x20, dt);
    limited = limited.MagSquared() < other.MagSquared() ? limited : other;
  }
  if (CVector3f::Dot(limited, CVector3f::skUpVector) > 0.f && collision.GetFramesInAir() == 0) {
    collision.SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
  }
  collision.AddForce(mgr, limited, trigger);
}

} // namespace NTriggerForceUtils

#include "MetroidPrime/NActorMovement.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMovementContextFlags.hpp"

namespace NActorMovement {
static inline CVector3f flat(const CVector3f& v) { return CVector3f(v.GetX(), 0.f, v.GetZ()); }

TContextFlags GetMovementContextFlagsFromScriptData(const SLdrMovementContextFlags& data) {
  return TContextFlags(ulong(data.mContexts[0]) << kC_Unknown0 | ulong(data.mContexts[1]) << kC_Unknown1 |
                       ulong(data.mContexts[2]) << kC_Unknown2 | ulong(data.mContexts[3]) << kC_Unknown3 |
                       ulong(data.mContexts[4]) << kC_Unknown4 | ulong(data.mContexts[5]) << kC_Unknown5);
}

// Without a velocity, what it moved in the last step.
CVector3f GetVelocityFlat(const CStateManager& mgr, const CEntityGOC& entity) {
  CVector3f velocity = CVector3f::skZeroVector;
  if (const CPhysicsObject* const object = NEntityUtils::GetPhysicsObject(mgr, entity)) {
    const CPhysicsState& state = object->GetState();
    velocity = flat(state.GetVelocity());
    if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
      velocity = flat(state.GetPreviousVelocity());
    }
    if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
      velocity = flat(state.GetTranslation() - state.GetPreviousTranslation()) *
                 ReciprocalEstimateF(CGameArchitectureSupport::GetSimulationTimeStep());
      velocity.SetY(0.f);
    }
  }
  return velocity;
}
} // namespace NActorMovement

#include "MetroidPrime/NJumpUtils.hpp"

#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"

namespace NJumpUtils {

// Neither about to rise nor on something that throws it up again.
bool IsOnGround(const CStateManager& mgr, const CAnimationController& controller) {
  const CDynamicActorCollisionGOC* const collision =
      CDynamicActorCollisionGOC::CastToConstPtr(controller.GetPhysics());
  if (collision == nullptr) {
    return false;
  }
  const CPhysicsObject* const object = collision->GetPhysicsObject(mgr);
  if (object == nullptr) {
    return false;
  }
  const CPhysicsMotionState state = object->PredictMotionState(*mgr.PhysicsWorld(), 0.021f);
  if (!(state.GetVelocity().GetY() <= 0.00001f)) {
    return false;
  }
  return collision->GetFramesInAir() == 0 && collision->IsOnAnyFloorCollision(mgr) &&
         !collision->IsOnBouncyFloorCollision(mgr);
}

bool IsPhysicsOnGround(const CStateManager& mgr, const CAnimationController& controller) {
  const CDynamicActorCollisionGOC* const collision =
      CDynamicActorCollisionGOC::CastToConstPtr(controller.GetPhysics());
  return collision != nullptr && collision->GetPhysicsObject(mgr) != nullptr && collision->GetFramesInAir() == 0;
}

bool IsOnWall(const CStateManager& mgr, const CAnimationController& controller) {
  const CDynamicActorCollisionGOC* const collision =
      CDynamicActorCollisionGOC::CastToConstPtr(controller.GetPhysics());
  return collision != nullptr && collision->IsOnAnyWallCollision(mgr);
}

} // namespace NJumpUtils

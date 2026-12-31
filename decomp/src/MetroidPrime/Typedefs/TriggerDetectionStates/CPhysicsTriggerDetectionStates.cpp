#include "MetroidPrime/Typedefs/TriggerDetectionStates/CPhysicsTriggerDetectionStates.hpp"

#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"

static bool CompareFallSpeed(float speed, const SLdrPhysicsLandedThisFrameData& data) {
  switch (int(data.mPhysicsLandedThisFrameComparisonType)) {
  case 0:
    return speed >= data.mFallSpeed;
  case 1:
    return speed > data.mFallSpeed;
  case 2:
    return speed <= data.mFallSpeed;
  case 3:
    return speed < data.mFallSpeed;
  default:
    return false;
  }
}

CPhysicsTriggerDetectionStates::CPhysicsTriggerDetectionStates(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITriggerDetectionStates(properties) {}

CPhysicsTriggerDetectionStates::~CPhysicsTriggerDetectionStates() {}

TYPEDEF_CLASS_SOURCE(PhysicsTriggerDetectionStates, 0xdcdce2d1)
TYPEDEF_CLASS_BUILDS(PhysicsTriggerDetectionStates, TriggerDetectionStates)

bool CPhysicsTriggerDetectionStates::EntityHasAnyDetectionState(const CStateManager& mgr,
                                                                const CEntityGOC& entity) const {
  const TUniqueId id = entity.GetFirstComponentByComponentType(EGOComponentType(0x21c57d2b));
  if (id == kInvalidUniqueId) {
    return false;
  }
  const CGameObjectComponent* component = const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id);
  if (component == nullptr) {
    return false;
  }
  const CDynamicActorCollisionGOC& collision = *static_cast< const CDynamicActorCollisionGOC* >(component);
  if (GetData().mLandedThisFrame && collision.GetFramesInAir() == 0 &&
      collision.GetTimeOnGround() <= CGameArchitectureSupport::GetSimulationTimeStep()) {
    const SLdrPhysicsLandedThisFrameData& landed = GetData().mPhysicsLandedThisFrameData;
    if (!landed.mCompareFallSpeed || CompareFallSpeed(collision.GetCachedFallSpeed(), landed)) {
      return true;
    }
  }
  if (GetData().mOnGround && collision.IsOnGroundCollision(mgr)) {
    return true;
  }
  if (GetData().mOffGround && (GetData().mOnGround || !collision.IsOnGroundCollision(mgr))) {
    return true;
  }
  if (GetData().mMoving) {
    const CPhysicsObject* object = collision.GetPhysicsObject(mgr);
    return object != nullptr && object->GetState().GetVelocity().MagSquared() > 0.0025000002f;
  }
  return false;
}

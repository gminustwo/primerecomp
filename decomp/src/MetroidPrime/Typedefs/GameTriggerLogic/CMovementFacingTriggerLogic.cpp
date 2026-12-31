#include "MetroidPrime/Typedefs/GameTriggerLogic/CMovementFacingTriggerLogic.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/NProjectile.hpp"

extern "C" float cosf(float x);

CMovementFacingTriggerLogic::CMovementFacingTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameTriggerLogic(properties), mTriggerId(kInvalidUniqueId), mCosAngle(cosf(GetData().mAngle)) {}

CMovementFacingTriggerLogic::~CMovementFacingTriggerLogic() {}

TYPEDEF_CLASS_SOURCE(MovementFacingTriggerLogic, 0xdaf279e5)
TYPEDEF_CLASS_BUILDS(MovementFacingTriggerLogic, GameTriggerLogic)

void CMovementFacingTriggerLogic::Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) {
  mTriggerId = trigger.GetEntityUniqueId();
}

NTouchableTriggerUtils::EInhabitantType
CMovementFacingTriggerLogic::PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                              NTouchableTriggerUtils::EInhabitantContext context) const {
  const CVector3f velocity = NProjectile::GetTargetVelocity(mgr, *other.EntityGOC());
  const float minSpeed = GetData().mMinSpeed;
  if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f) && __builtin_fabsf(minSpeed) < 0.00001f) {
    return NTouchableTriggerUtils::kIT_Object;
  }
  if (velocity.MagSquared() < minSpeed * minSpeed) {
    return NTouchableTriggerUtils::kIT_None;
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(mTriggerId);
  const CEntityGOC* trigger = component != nullptr ? component->EntityGOC() : nullptr;
  if (trigger == nullptr) {
    return NTouchableTriggerUtils::kIT_None;
  }
  const CVector3f direction = trigger->Placement().mTranslation - other.EntityGOC()->Placement().mTranslation;
  if (close_enough(direction, CVector3f::skZeroVector, 0.0001f) ||
      direction.MagSquared() < GetData().mMinDistance * GetData().mMinDistance ||
      CVector3f::IsAngleBetweenLessThanUsingCos(velocity, direction, mCosAngle)) {
    return NTouchableTriggerUtils::kIT_Object;
  }
  return NTouchableTriggerUtils::kIT_None;
}

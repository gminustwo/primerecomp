#include "MetroidPrime/Typedefs/GameTriggerLogic/CLineOfSightTriggerLogic.hpp"

#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"
#include "rstl/ncrc_ptr.hpp"

CLineOfSightTriggerLogic::CLineOfSightTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameTriggerLogic(properties), mTriggerId(kInvalidUniqueId) {
  SetupCollisionFilter();
}

CLineOfSightTriggerLogic::~CLineOfSightTriggerLogic() {}

TYPEDEF_CLASS_SOURCE(LineOfSightTriggerLogic, 0xa9c784ae)
TYPEDEF_CLASS_BUILDS(LineOfSightTriggerLogic, GameTriggerLogic)

void CLineOfSightTriggerLogic::Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) {
  mTriggerId = trigger.GetEntityUniqueId();
}

NTouchableTriggerUtils::EInhabitantType
CLineOfSightTriggerLogic::PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                           NTouchableTriggerUtils::EInhabitantContext context) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(mTriggerId);
  const CEntityGOC* trigger = component != nullptr ? component->EntityGOC() : nullptr;
  if (trigger == nullptr) {
    return NTouchableTriggerUtils::kIT_None;
  }
  const CVector3f end = trigger->Placement().mTranslation;
  const CFixedLengthRay ray(other.GetTouchBounds(mgr).GetCenterPoint(), end);
  TPhysicsObjectId ignored = kInvalidPhysicsObjectId;
  if (const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, *other.EntityGOC())) {
    ignored = object->GetId();
  }
  if (NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), ray, *mFilter, ignored) != 0) {
    return NTouchableTriggerUtils::kIT_None;
  }
  return NTouchableTriggerUtils::kIT_Object;
}

void CLineOfSightTriggerLogic::SetupCollisionFilter() {
  const rstl::rc_ptr< SLdrICollisionFilterType >& data =
      reinterpret_cast< const rstl::rc_ptr< SLdrICollisionFilterType >& >(GetData().mCollisionFilter);
  if (data) {
    mFilter = ICollisionFilterType::BuildFromScriptData(data)->BuildFilter();
  } else {
    mFilter = rstl::make_ncrc_ptr< CPassAllCollisionFilter >();
  }
}

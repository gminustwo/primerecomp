#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorOverCollision.hpp"

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"
#include "rstl/ncrc_ptr.hpp"

CTargetSelectorOverCollision::CTargetSelectorOverCollision(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {
  const rstl::rc_ptr< SLdrICollisionFilterType >& type =
      reinterpret_cast< const rstl::rc_ptr< SLdrICollisionFilterType >& >(GetData().mCollisionFilter);
  if (type) {
    mFilter = ICollisionFilterType::BuildFromScriptData(type)->BuildFilter();
  }
}

CTargetSelectorOverCollision::~CTargetSelectorOverCollision() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorOverCollision, 0x31da90fd)
TYPEDEF_CLASS_BUILDS(TargetSelectorOverCollision, TargetSelector)

void CTargetSelectorOverCollision::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                             const CEntityGOC& entity) {}

bool CTargetSelectorOverCollision::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                                const CEntityGOC& entity, const CEntityGOC& target) const {
  const CVector3f from = target.Placement().mTranslation;
  TPhysicsObjectId ignored = kInvalidPhysicsObjectId;
  if (const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, target)) {
    ignored = object->GetId();
  }
  NPhysicsCollision::SRayResult result;
  const CFixedLengthRay ray(from, reinterpret_cast< const CUnitVector3f& >(CVector3f::skDownVector), GetData().mDepth);
  return NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *mFilter, ignored, result) != 0;
}

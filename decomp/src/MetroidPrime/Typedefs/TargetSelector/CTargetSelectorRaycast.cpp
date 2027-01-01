#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorRaycast.hpp"

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "rstl/optional_object.hpp"

CTargetSelectorRaycast::CTargetSelectorRaycast(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties), mDirection(CVector3f::skForwardVector) {
  if (GetData().mDirection.IsNormalizable()) {
    mDirection = GetData().mDirection.AsNormalized();
  }
  mFilter = NCollisionFilterUtils::build_collision_filter(GetData().mIncludeFilters, GetData().mExcludeFilters);
}

CTargetSelectorRaycast::~CTargetSelectorRaycast() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorRaycast, 0x30c95bcf)
TYPEDEF_CLASS_BUILDS(TargetSelectorRaycast, TargetSelector)

void CTargetSelectorRaycast::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                       const CEntityGOC& entity) {}

bool CTargetSelectorRaycast::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                          const CEntityGOC& entity, const CEntityGOC& target) const {
  return target.GetUniqueId() == CalculateFirstPlayerHitId(mgr, entity);
}

TUniqueId CTargetSelectorRaycast::CalculateFirstPlayerHitId(const CStateManager& mgr, const CEntityGOC& entity) const {
  const CVector3f start = entity.Placement().mTransform * GetData().mOffset;
  const CVector3f end = entity.Placement().mTransform * (mDirection * GetData().mLength + GetData().mOffset);
  NPhysicsCollision::SRayResult result;
  const CFixedLengthRay ray(start, end);
  if (const CEntityGOC* player = mgr.GameData()->GetPlayer()) {
    const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(*player, mgr);
    if (bounds.valid() && NCollisionRayCast::AABox(ray, *bounds) != NCollisionRayCast::kRR_Miss) {
      NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *mFilter, result);
      const CPhysicsObject* object = mgr.PhysicsWorld()->GetPhysicsObjectById(result.mObjectId);
      if (object && (object->GetState().GetCollisionMaterial().GetFilters() & 4)) { // the player's
        return object->GetScriptObjectId();
      }
    }
  }
  return kInvalidUniqueId;
}

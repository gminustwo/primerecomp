#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorLineOfSight.hpp"

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NCover.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/optional_object.hpp"

CTargetSelectorLineOfSight::CTargetSelectorLineOfSight(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties), mTargetFilter(GetData().mTargetingFilters), mNode(-1) {
  mFilter = NCollisionFilterUtils::build_collision_filter(GetData().mIncludeFilters, GetData().mExcludeFilters);
}

CTargetSelectorLineOfSight::~CTargetSelectorLineOfSight() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorLineOfSight, 0xb9b839e4)
TYPEDEF_CLASS_BUILDS(TargetSelectorLineOfSight, TargetSelector)

void CTargetSelectorLineOfSight::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                           const CEntityGOC& entity) {
  if (!GetData().mJointName.empty()) {
    if (const CChar* character = NEntityUtils::GetCharacterFromEntity(mgr, entity)) {
      mNode = character->GetNodeId(GetData().mJointName, NAnim::EAttrSpace(3));
    }
  }
}

bool CTargetSelectorLineOfSight::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                              const CEntityGOC& entity, const CEntityGOC& target) const {
  if (!mTargetFilter.Passes(mgr, target)) {
    return false;
  }
  const CTransform4f from = GetRaycastOriginTransform(mgr, entity);
  const CVector3f offset = target.Placement().mTranslation - from.GetTranslation();
  if (GetData().mCheckRangeOnly) { // only how far
    const float range = (targeting.GetTargetId() == target.GetEntityUniqueId() ? GetData().mExtraRangeForTarget : 0.f) +
                        GetData().mRange;
    if (!(offset.GetX() * offset.GetX() + offset.GetY() * offset.GetY() + offset.GetZ() * offset.GetZ() <=
          range * range)) {
      return false;
    }
  } else {
    const CVector3f local = from.TransposeRotate(offset) - GetData().mOffset;
    const float along = CVector3f::Dot(local, CVector3f::skForwardVector);
    const float distance = GetData().mBackward ? -along : along;
    if (!(distance >= 0.f) || !(distance <= GetData().mHalfWidth.GetMaxTime())) {
      return false;
    }
    const float width = GetData().mHalfWidth.EvaluateAt(distance, nullptr);
    if (!(__builtin_fabsf(CVector3f::Dot(local, CVector3f::skLeftVector)) <= width)) {
      return false;
    }
    const float height = GetData().mHalfHeight.EvaluateAt(distance, nullptr);
    if (!(__builtin_fabsf(CVector3f::Dot(local, CVector3f::skUpVector)) <= height)) {
      return false;
    }
  }
  return CanSeeTarget(mgr, from, target, 0.5f) || CanSeeTarget(mgr, from, target, 0.9f);
}

CTransform4f CTargetSelectorLineOfSight::GetRaycastOriginTransform(const CStateManager& mgr,
                                                                   const CEntityGOC& entity) const {
  const CEntityGOC& who = GetData().mFromPlayer ? *mgr.GameData()->GetPlayer() : entity;
  const rstl::optional_object< CTransform4f > fromCover = NCover::GetFiringFromCoverTransformForEntity(mgr, who);
  if (fromCover.valid()) {
    return *fromCover;
  }
  if (mNode != -1) {
    if (const CChar* character = NEntityUtils::GetCharacterFromEntity(mgr, who)) {
      return character->GetTransform(mNode);
    }
  }
  return who.Placement().mTransform;
}

bool CTargetSelectorLineOfSight::CanSeeTarget(const CStateManager& mgr, const CTransform4f& from,
                                              const CEntityGOC& target, float height) const {
  if (!GetData().mCheckObstruction) {
    return true;
  }
  const CVector3f start = from * GetData().mOffset;
  rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(target, mgr);
  if (!bounds.valid()) {
    if (const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, target)) {
      bounds = object->GetTransformedCollisionBounds();
    }
  }
  if (!bounds.valid()) {
    const TUniqueId id = target.GetFirstComponentByInterfaceType(mgr.GetObjectManager(),
                                                                 EComponentInterfaceType(0xdf31ec16)); // CRenderGOC
    const CRenderGOC* render = CRenderGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
    if (render && render->GetRenderMethod()) {
      bounds =
          render->GetRenderMethod()->GetBindPoseRenderModelBounds().GetTransformedAABox(target.Placement().mTransform);
    }
  }
  if (!bounds.valid()) {
    return false;
  }
  const float size = bounds->GetMaxPoint().GetY() - bounds->GetMinPoint().GetY();
  const CVector3f end = bounds->GetCenterBottom() + CVector3f::skUpVector * size * height;
  NPhysicsCollision::SRayResult result;
  const CFixedLengthRay ray(start, end);
  NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *mFilter, result);
  if (result.x0_ == 0) {
    return true;
  }
  const CPhysicsObject* object = mgr.PhysicsWorld()->GetPhysicsObjectById(result.mObjectId);
  if (!object) {
    return false;
  }
  if (object->GetScriptObjectId() == target.GetUniqueId()) {
    return true;
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(object->GetScriptObjectId());
  const CEntityGOC* hit = component ? component->EntityGOC() : nullptr;
  return hit && hit->GetUniqueId() == target.GetUniqueId();
}

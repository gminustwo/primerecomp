#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionCollision.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"
#include "rstl/optional_object.hpp"

// The names are guesses.
static inline bool UseCenter(const CStateManager& mgr, const CEntityGOC& entity, CVector3f& position) {
  rstl::optional_object< CAABox > bounds;
  if (const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, entity)) {
    bounds = object->GetTransformedCollisionBounds();
  } else {
    bounds = NEntityUtils::GetTouchBounds(entity, mgr);
  }
  if (!bounds.valid()) {
    return false;
  }
  position = bounds->GetCenterPoint();
  return true;
}
static inline bool UseCenterIfAtOrigin(const CStateManager& mgr, const CEntityGOC& entity, CVector3f& position) {
  return close_enough(position, entity.Placement().mTranslation, 0.0001f) && UseCenter(mgr, entity, position);
}

CCreatureConditionCollision::CCreatureConditionCollision(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionCollision::~CCreatureConditionCollision() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionCollision, 0x23eec03b)
TYPEDEF_CLASS_BUILDS(CreatureConditionCollision, CreatureCondition)

void CCreatureConditionCollision::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  const rstl::auto_ptr< IPrimitiveShapeData > shape = IPrimitiveShapeData::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrIPrimitiveShapeData >& >(GetData().mShape));
  if (shape.get()) {
    const CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
    switch (uint(shape->GetTypedefInterfaceType())) {
    case 0x6ede23e6: {
      const CSphere bounds = NTouchableUtils::TransformedSphereFromSphereShapeData(
          static_cast< const CSphereShapeData& >(*shape), CTransform4f::skIdentity);
      mShape = rstl::ncrc_ptr< CCollidableObject >(
          NEW CCollidableSphere(kInvalidUniqueId, material, bounds, CCollidableSphere::ETransformationBehavior(0)));
      break;
    }
    case 0x80da4f71: {
      const CAABox bounds = NTouchableUtils::TransformedCAABoxFromCAABoxShapeData(
          static_cast< const CAABoxShapeData& >(*shape), CTransform4f::skIdentity);
      mShape = rstl::ncrc_ptr< CCollidableObject >(NEW CCollidableAABox(kInvalidUniqueId, material, bounds));
      break;
    }
    case 0xcef3fcf1: {
      const COBBox bounds = NTouchableUtils::TransformedCOBBoxFromOBBoxShapeData(
          static_cast< const COBBoxShapeData& >(*shape), CTransform4f::skIdentity);
      mShape = rstl::ncrc_ptr< CCollidableObject >(NEW CCollidableOBBox(kInvalidUniqueId, material, bounds));
      break;
    }
    default:
      break;
    }
  }
  mFilter = NCollisionFilterUtils::build_collision_filter(GetData().mIncludeFilters, GetData().mExcludeFilters);
}

bool CCreatureConditionCollision::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                         const CUseConditionTarget* target) const {
  if (!target || !mShape) {
    return false;
  }
  TPhysicsObjectId ignored = kInvalidPhysicsObjectId;
  if (const CDynamicActorCollisionGOC* physics = evaluator.GetPhysicsComponent(mgr)) {
    if (const CPhysicsObject* object = physics->GetPhysicsObject(mgr)) {
      ignored = object->GetId();
    }
  }
  TUniqueId goal = target->GetEntityGOC()->GetUniqueId();
  CCollisionInfoList list;
  if (!GetData().mSweep) {
    NPhysicsCollision::GetCollisionWithWorld(*mgr.PhysicsWorld(), *mShape, evaluator.GetTransform(), *mFilter,
                                             CPassAllCollisionFilter(), ignored, list);
  } else {
    const int towards = int(GetData().mCreatureCondition_Direction);
    float distance = GetData().mDistance;
    CVector3f direction = CVector3f::skUpVector;
    CTransform4f transform;
    switch (towards) {
    case NCreatureCondition::kD_SelfToTarget:
    case NCreatureCondition::kD_AimToTarget: {
      transform =
          towards == NCreatureCondition::kD_SelfToTarget ? evaluator.GetTransform() : evaluator.GetAimingTransform(mgr);
      const CVector3f center = mShape->GetTransformedAABox(transform).GetCenterPoint();
      if (towards == NCreatureCondition::kD_SelfToTarget) {
        transform.SetTranslation(center);
      }
      CVector3f position = target->HasTransform()
                               ? target->GetTransform().GetTranslation()
                               : NEntityUtils::CalculateAimTargetPosition(mgr, *target->GetEntityGOC(), -1, 0.f);
      UseCenterIfAtOrigin(mgr, *target->GetEntityGOC(), position);
      CVector3f offset = position - center;
      if (!offset.IsNormalizable()) {
        offset = transform.GetColumn(2);
      }
      const float length = offset.Magnitude();
      direction = offset * (1.f / length);
      if (GetData().mUpToTarget) {
        distance = CMath::FastMax(0.f, length - GetData().mDistanceFromTarget);
      }
      break;
    }
    case NCreatureCondition::kD_TargetToSelf: {
      transform = target->GetTransform();
      if (!target->HasTransform()) {
        transform.SetTranslation(NEntityUtils::CalculateAimTargetPosition(mgr, *target->GetEntityGOC(), -1, 0.f));
      }
      CVector3f position = transform.GetTranslation();
      if (UseCenterIfAtOrigin(mgr, *target->GetEntityGOC(), position)) {
        transform.SetTranslation(position);
      }
      const CAABox bounds = mShape->GetTransformedAABox(transform);
      const CVector3f center = bounds.GetCenterPoint();
      CVector3f self = evaluator.GetTransform().GetTranslation();
      UseCenter(mgr, evaluator.GetEntityGOC(), self);
      CVector3f offset = self - center;
      if (!offset.IsNormalizable()) {
        offset = transform.GetColumn(2);
      }
      direction = CUnitVector3f(offset);
      // Begins outside of the target.
      const float radius = CVector2f(bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX(),
                                     bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ())
                               .Magnitude() *
                           0.51f;
      transform.SetTranslation(direction * radius + transform.GetTranslation());
      if (GetData().mUpToTarget) {
        const CVector3f start = mShape->GetTransformedAABox(transform).GetCenterPoint();
        distance = CMath::FastMax(0.f, (self - start).Magnitude() - GetData().mDistanceFromTarget);
      }
      if (const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, *target->GetEntityGOC())) {
        ignored = object->GetId();
      }
      goal = evaluator.GetEntityGOC().GetUniqueId();
      break;
    }
    case NCreatureCondition::kD_SelfDirection:
      transform = evaluator.GetTransform();
      direction = transform.Rotate(GetData().mDirection.AsNormalizedOrZero());
      break;
    case NCreatureCondition::kD_TargetDirection:
      transform = target->GetTransform();
      direction = transform.Rotate(GetData().mDirection.AsNormalizedOrZero());
      goal = evaluator.GetEntityGOC().GetUniqueId();
      break;
    default:
      return false;
    }
    NPhysicsCollision::GetSweptCollision(*mgr.PhysicsWorld(), *mShape, transform, *mFilter, CPassAllCollisionFilter(),
                                         ignored, static_cast< const CUnitVector3f& >(direction), distance, list);
  }
  if (list.GetPointCount() <= 0) {
    return true;
  }
  const CGameObjectComponent* hit = mgr.GetObjectManager().GetComponentById(
      list.GetImpact(0).GetOtherContact(kInvalidPhysicsObjectId).GetScriptObjectId());
  return (hit ? hit->GetEntityUniqueId() : kInvalidUniqueId) == goal;
}

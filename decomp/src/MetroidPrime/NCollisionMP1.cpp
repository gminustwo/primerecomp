#include "MetroidPrime/NCollisionMP1.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/COrientationCollisionFilter.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"

namespace NCollisionMP1 {
// The world's objects that stand still: a guess.
static inline CIncludeCollisionFilter StaticObjects() { return CIncludeCollisionFilter(CCollisionFilterList(0x10)); }

static inline bool ExcludesStatic(const CIncludeExcludeCollisionFilterMP1& filter) {
  return (filter.GetExcludeFilter().GetPositive().GetFilters().GetValue() & 0x10) != 0;
}

// The GameCube game's object behind an id, if it has a body.
static inline const CPhysicsActorMP1* PhysicsActor(const IMP1EntityBaseGOC* component) {
  return component != nullptr ? TCastToConstPtr< CPhysicsActorMP1 >(component->GetEntityMP1()) : nullptr;
}

static inline const IMP1EntityBaseGOC* Component(const CStateManager& mgr, TUniqueId id) {
  return TCastToPtr< IMP1EntityBaseGOC >(mgr.GetObjectManager().GetComponentById(id));
}

void UnsafeMove(CStateManager& mgr, CPhysicsActorMP1& actor, float dt, const rstl::reserved_vector< TUniqueId, 1024 >*) {
  actor.SetTranslation(actor.GetTranslation() + actor.GetVelocityWR(mgr) * dt);
}

bool DetectCollision(const CStateManager& mgr, const rstl::ncrc_ptr< CCollidableObject >& primitive,
                     const CTransform4f& xf, const CIncludeExcludeCollisionFilterMP1& filter,
                     const rstl::reserved_vector< TUniqueId, 1024 >& nearList, TUniqueId& idOut,
                     CCollisionInfoListMP1& list) {
  idOut = kInvalidUniqueId;
  const CIncludeCollisionFilter materialFilter = StaticObjects();
  CCollisionInfoList collisions;
  bool hit = NPhysicsCollision::GetCollisionWithWorld(*mgr.PhysicsWorld(), primitive->GetPhysicsObjectId(), xf, filter,
                                                      materialFilter, collisions);
  for (const TUniqueId& id : nearList) {
    const IMP1EntityBaseGOC* const component = Component(mgr, id);
    if (const CPhysicsActorMP1* const actor = PhysicsActor(component)) {
      if (CCollidableObject::GetCollision(*primitive, xf, *actor->GetCollisionPrimitive(),
                                          component->EntityGOC()->GetTransform(), filter, collisions)) {
        idOut = actor->GetUniqueId();
        hit = true;
        break;
      }
    }
  }
  if (collisions.GetCount() != 0) {
    list = NGamePhysicsUtilsMP1::TranslateCollisionInfoList(primitive->GetPhysicsObjectId(), collisions);
  }
  return hit;
}

bool DetectCollisionBoolean(const CStateManager& mgr, const rstl::ncrc_ptr< CCollidableObject >& primitive,
                            const CTransform4f& xf, const CIncludeExcludeCollisionFilterMP1& filter,
                            const rstl::reserved_vector< TUniqueId, 1024 >& nearList) {
  if (!ExcludesStatic(filter) && DetectStaticCollisionBoolean(mgr, primitive, xf, filter)) {
    return true;
  }
  for (const TUniqueId& id : nearList) {
    const IMP1EntityBaseGOC* const component = Component(mgr, id);
    if (const CPhysicsActorMP1* const actor = PhysicsActor(component)) {
      if (CCollidableObject::GetCollision_Boolean(*primitive, xf, *actor->GetCollisionPrimitive(),
                                                  component->EntityGOC()->GetTransform(), filter)) {
        return true;
      }
    }
  }
  return false;
}

bool DetectStaticCollisionBoolean(const CStateManager& mgr, const rstl::ncrc_ptr< CCollidableObject >& primitive,
                                  const CTransform4f& xf, const CIncludeExcludeCollisionFilterMP1& filter) {
  CCollisionInfoList collisions;
  if (ExcludesStatic(filter)) {
    return false;
  }
  return NPhysicsCollision::GetCollisionWithWorld(*mgr.PhysicsWorld(), primitive->GetPhysicsObjectId(), xf, filter,
                                                  StaticObjects(), collisions);
}

bool DetectStaticCollision(const CStateManager& mgr, const rstl::ncrc_ptr< CCollidableObject >& primitive,
                           const CTransform4f& xf, const CIncludeExcludeCollisionFilterMP1& filter,
                           CCollisionInfoList& list) {
  if (ExcludesStatic(filter)) {
    return false;
  }
  return NPhysicsCollision::GetCollisionWithWorld(*mgr.PhysicsWorld(), primitive->GetPhysicsObjectId(), xf, filter,
                                                  StaticObjects(), list);
}

bool DetectDynamicCollisionBoolean(const rstl::ncrc_ptr< CCollidableObject >& primitive, const CTransform4f& xf,
                                   const rstl::reserved_vector< TUniqueId, 1024 >& nearList,
                                   const CStateManager& mgr) {
  const CPassAllCollisionFilter filter;
  for (const TUniqueId& id : nearList) {
    const IMP1EntityBaseGOC* const component = Component(mgr, id);
    if (const CPhysicsActorMP1* const actor = PhysicsActor(component)) {
      if (CCollidableObject::GetCollision_Boolean(*primitive, xf, *actor->GetCollisionPrimitive(),
                                                  component->EntityGOC()->GetTransform(), filter)) {
        return true;
      }
    }
  }
  return false;
}

bool RayStaticLineOfSightTest(const CStateManager& mgr, const CVector3f& start, const CVector3f& dir, float mag,
                              const CIncludeExcludeCollisionFilterMP1& filter) {
  const CIncludeCollisionFilter materialFilter = StaticObjects();
  const CFixedLengthRay ray(start, start + dir * mag);
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), ray, kInvalidPhysicsObjectId, materialFilter, nearList);
  return NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), nearList, ray, filter,
                                                    NCollisionRayCast::kBT_Unknown0) == NCollisionRayCast::kRR_Miss;
}

bool IsPhysicsActorExcludedForLineOfSight(const CPhysicsActorMP1& other, const CActorMP1& actor) {
  if (const CCollisionActorMP1* const part = TCastToConstPtr< CCollisionActorMP1 >(&other)) {
    if (part->GetIgnoreLineOfSightWhenExcludingSelf()) {
      const CCollisionActorMP1* const actorPart = TCastToConstPtr< CCollisionActorMP1 >(&actor);
      const TUniqueId owner = part->GetOwnerId();
      if ((actorPart != nullptr && owner == actorPart->GetOwnerId()) || owner == actor.GetUniqueId()) {
        return true;
      }
    }
  }
  return other.GetUniqueId() == actor.GetUniqueId();
}

bool RayDynamicLineOfSightTest(const CStateManager& mgr, const CVector3f& start, const CVector3f& dir, float mag,
                               const CIncludeExcludeCollisionFilterMP1& filter,
                               const rstl::reserved_vector< TUniqueId, 1024 >& nearList, const CActorMP1* actor) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!(mag > 0.f)) {
    mag = 100000.f;
  }
  for (const TUniqueId& id : nearList) {
    if (const CPhysicsActorMP1* const other = TCastToConstPtr< CPhysicsActorMP1 >(logic.GetObjectById(id))) {
      if (actor != nullptr && IsPhysicsActorExcludedForLineOfSight(*other, *actor)) {
        continue;
      }
      const CFixedLengthRay ray(start, CUnitVector3f(dir.GetX(), dir.GetY(), dir.GetZ()), mag);
      float distance = 0.f;
      CUnitVector3f normal(0.f, 1.f, 0.f);
      CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
      if (other->GetCollisionPrimitive()->RayCast(other->GetPrimitiveTransform(), ray, filter,
                                                  NCollisionRayCast::kBT_Unknown0, distance, normal,
                                                  material) != NCollisionRayCast::kRR_Miss) {
        return false;
      }
    }
  }
  return true;
}

CRayCastResultMP1 RayStaticIntersection(const CStateManager& mgr, const CVector3f& start, const CVector3f& dir,
                                        float mag, const CIncludeExcludeCollisionFilterMP1& filter) {
  const CIncludeCollisionFilter materialFilter = StaticObjects();
  NPhysicsCollision::SRayResult result;
  const CFixedLengthRay ray(start, start + dir * mag);
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), ray, kInvalidPhysicsObjectId, materialFilter, nearList);
  if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), nearList, ray, filter, NCollisionRayCast::kBT_Unknown0,
                                         result) == NCollisionRayCast::kRR_Miss) {
    return CRayCastResultMP1();
  }
  const CVector3f point = start + dir * result.mDistance;
  return CRayCastResultMP1(result.mDistance, point,
                           CPlane(AsUnitVector(result.mNormal), CVector3f::Dot(point, result.mNormal)),
                           NGamePhysicsUtilsMP1::TranslateCollisionMaterial(result.mMaterial));
}

CRayCastResultMP1 RayWorldIntersection(const CStateManager& mgr, TUniqueId& idOut, const CVector3f& start,
                                       const CVector3f& dir, float mag,
                                       const CIncludeExcludeCollisionFilterMP1& filter,
                                       const rstl::reserved_vector< TUniqueId, 1024 >& nearList) {
  CRayCastResultMP1 result = RayStaticIntersection(mgr, start, dir, mag, filter);
  const CFixedLengthRay ray(start, start + dir * mag);
  for (const TUniqueId& id : nearList) {
    const IMP1EntityBaseGOC* const component = Component(mgr, id);
    if (const CPhysicsActorMP1* const actor = PhysicsActor(component)) {
      float distance = 0.f;
      CUnitVector3f normal(0.f, 1.f, 0.f);
      CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
      const NCollisionRayCast::ERayResult hit =
          actor->GetCollisionPrimitive()->RayCast(component->EntityGOC()->GetTransform(), ray, filter,
                                                  NCollisionRayCast::kBT_Unknown0, distance, normal, material);
      if ((!result.IsValid() || !(distance > result.GetTime())) && hit != NCollisionRayCast::kRR_Miss) {
        idOut = id;
        const CVector3f point = start + dir * distance;
        result = CRayCastResultMP1(distance, point, CPlane(normal, CVector3f::Dot(point, normal)),
                                   NGamePhysicsUtilsMP1::TranslateCollisionMaterial(material));
      }
    }
  }
  return result;
}

CRayCastResultMP1 RayWorldIntersectionFixed(const CStateManager& mgr, TUniqueId& idOut, const CVector3f& start,
                                            const CVector3f& dir, float mag,
                                            const CIncludeExcludeCollisionFilterMP1& filter,
                                            const rstl::reserved_vector< TUniqueId, 1024 >& nearList) {
  return RayWorldIntersection(mgr, idOut, start, dir, mag, filter, nearList);
}

bool CanPushActorAwayFromWalls(const CStateManager& mgr, const CPhysicsActorMP1& actor, float height, float,
                               float radius) {
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  const CSphere sphere(actor.GetTranslation() + CVector3f(0.f, height, 0.f), radius);
  const CIncludeCollisionFilter materialFilter = StaticObjects();
  const COrientationCollisionFilter filter(COrientationCollisionFilter::kO_Wall |
                                           COrientationCollisionFilter::kO_Ceiling);
  return !NPhysicsCollision::GetCollisionWithWorld_Boolean(
      world,
      CCollidableSphere(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), sphere,
                        CCollidableSphere::kTB_Unknown0),
      CTransform4f::skIdentity, filter, materialFilter);
}

bool PushActorAwayFromWalls(CStateManager& mgr, CPhysicsActorMP1& actor, float dt, float height, float reach,
                            float strength, int count, float radius) {
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  const CSphere sphere(actor.GetTranslation() + CVector3f(0.f, height, 0.f), radius);
  const CIncludeCollisionFilter materialFilter = StaticObjects();
  const COrientationCollisionFilter filter(COrientationCollisionFilter::kO_Wall |
                                           COrientationCollisionFilter::kO_Ceiling);
  if (NPhysicsCollision::GetCollisionWithWorld_Boolean(
          world,
          CCollidableSphere(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), sphere,
                            CCollidableSphere::kTB_Unknown0),
          CTransform4f::skIdentity, filter, materialFilter)) {
    return false;
  }
  CVector3f push(0.f, 0.f, 0.f);
  for (int i = 0; i < count; ++i) {
    const float angle = ((2.f * CMath::skPi) / float(count)) * float(i);
    const CVector3f direction(sinf(angle), 0.f, cosf(angle));
    float distance = reach;
    if (NPhysicsCollision::GetSweptCollision_Boolean(world, sphere, filter, materialFilter, AsUnitVector(direction),
                                                     distance)) {
      push -= direction * (((reach - distance) / reach) / float(count));
    }
  }
  actor.SetVelocityWR(mgr, actor.GetVelocityWR(mgr) + push * strength * dt);
  return true;
}

bool AABoxSphereIntersection(const CAABox& box, const CSphere& sphere) {
  return NCollisionBoolean::Sphere_AABox(sphere, box);
}
} // namespace NCollisionMP1

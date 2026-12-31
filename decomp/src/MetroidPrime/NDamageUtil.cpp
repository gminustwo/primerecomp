#include "MetroidPrime/NDamageUtil.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDamageOverTime.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Components/CChainLightningGOC.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesCollisionGOC.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageOverTime.hpp"
#include "rstl/algorithm.hpp"

static const CIncludeCollisionFilter skDamageFilter((CCollisionFilterList(NCollisionMaterial::kCF_Projectile)));

static const uint kCharacterPrimitives = 0x6548cfcc;          // CCharacterPrimitivesGOC
static const uint kCharacterPrimitivesCollision = 0x591d8f55; // CCharacterPrimitivesCollisionGOC
static const uint kChainLightning = 0x6027b2ce;               // CChainLightningGOC
static const uint kDynamicActorCollision = 0x21c57d2b;        // CDynamicActorCollisionGOC
static const uint kLiquidInhabitant = 0x3449a5df;             // CLiquidInhabitantGOC
static const EComponentInterfaceType kTouchable = EComponentInterfaceType(0x3f069be4);  // ITouchableGOC
static const EComponentInterfaceType kTakeDamage = EComponentInterfaceType(0xbde4ab05); // CTakeDamageGOC

namespace NDamageUtil {

typedef rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 > TPrimitiveSets;

static inline CTakeDamageGOC* FindTakeDamage(CStateManager& mgr, const CEntityGOC& entity) {
  CStateManagerObject& objects = mgr.ObjectManager();
  return CTakeDamageGOC::CastToPtr(
      objects.ComponentById(entity.GetFirstComponentByInterfaceType(objects, kTakeDamage)));
}

static inline const CTakeDamageGOC* FindConstTakeDamage(const CStateManager& mgr, const CEntityGOC& entity) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  return CTakeDamageGOC::CastToConstPtr(
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, kTakeDamage)));
}

static inline float GetLargestRadius(const CDamageInfo& info) {
  const float radius = info.GetRadius();
  return radius - info.GetFullDamageRadius() >= 0.f ? radius : info.GetFullDamageRadius();
}

// Sets of shapes and the lightning from them get another copy of the damage. callback may be null: it isn't told then.
[[gnu::always_inline]] static inline void ApplyDamageToEntity(CStateManager& mgr, const CEntityGOC& entity, const SDamageParameters& parms,
                                       const CDamageInfo& info, const CDamageInfo& forPrimitives,
                                       const TDamageCallback* callback, TPrimitiveSets& sets,
                                       CDamageResult& result) {
  CCharacterPrimitivesGOC* const primitives = FindComponent< CCharacterPrimitivesGOC >(mgr, entity, kCharacterPrimitives);
  if (primitives != nullptr && primitives->ApplyDamageToPrimitiveSets(mgr, parms, forPrimitives, result, sets)) {
    if (CChainLightningGOC* const lightning = FindComponent< CChainLightningGOC >(mgr, entity, kChainLightning)) {
      lightning->StartChainLightning(mgr, forPrimitives, 0);
    }
  } else if (CTakeDamageGOC* const takeDamage = FindTakeDamage(mgr, entity)) {
    takeDamage->ApplyDamage(mgr, parms, info, result);
  } else {
    return;
  }
  if (callback != nullptr && *callback) {
    (*callback)(mgr, result);
  }
}

static inline bool WasDamaged(const CDamageResult& result) { return uint(result.mResult) - 2 < 5; }

[[gnu::used]] static bool IsDamageTouchable(const CStateManager& mgr, const CGameObjectComponent& component, const CAABox&, void*) {
  return component.GetInterfaceType() == kTouchable &&
         static_cast< const ITouchableGOC& >(component).GetSelfTouchTags().IsBitSet(mgr.TouchManager()->GetDamageTag());
}

// What is in the box: the objects that can be touched, those that the physics know, and what stops the damage.
[[gnu::used]] static void BuildNearLists(CStateManager& mgr, const CEntityGOC& attacker, const CDamageInfo& damage,
                           const CAABox& box, NTouchableUtils::CGameNearList& touchables,
                           NPhysicsTypes::CPhysicsNearList& objects, NPhysicsTypes::CPhysicsNearList& blockers) {
  mgr.TouchManager()->SortedLists().BuildNearList(mgr, touchables, box, nullptr,
                                                  SL::CSortedListManager::TFilter(IsDamageTouchable));
  CDamageInfo radiusDamage(damage);
  radiusDamage.AddSourceFlags(4);
  CDamageInfo fullDamage(damage);
  fullDamage.SetRadius(0.f);

  TPhysicsObjectId self = kInvalidPhysicsObjectId;
  if (const CPhysicsObject* const object = NEntityUtils::GetPhysicsObject(mgr, attacker)) {
    self = object->GetId();
  }
  NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), box, self, objects);
  if (!damage.HitsBlockers()) {
    return;
  }

  TPrimitiveSets sets;
  for (const TPhysicsObjectId id : objects) {
    const CPhysicsObject* const object = mgr.PhysicsWorld()->GetPhysicsObjectById(id);
    if (object == nullptr) {
      continue;
    }
    const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(object->GetScriptObjectId());
    const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity != nullptr) {
      if (const CTakeDamageGOC* const takeDamage = FindConstTakeDamage(mgr, *entity->EntityGOC())) {
        if (!entity->HasAnyFlag(0x100)) {
          if (takeDamage->IsHurtBy(mgr, fullDamage)) {
            continue;
          }
        } else {
          const CCharacterPrimitivesCollisionGOC* const collision = CCharacterPrimitivesCollisionGOC::CastToConstPtr(
              mgr.GetObjectManager().GetComponentById(object->GetScriptObjectId()));
          const TUniqueId collisionId =
              entity->GetFirstComponentByComponentType(EGOComponentType(kCharacterPrimitivesCollision));
          if (collision == nullptr && collisionId != kInvalidUniqueId) {
            continue;
          }
          if (collisionId != kInvalidUniqueId) {
            const SDamageParameters parms(attacker.GetUniqueId(), object->GetScriptObjectId(),
                                          SDamageParameters::kK_Blocker);
            CDamageResult result = CDamageResult::skNone;
            ApplyDamageToEntity(mgr, *entity, parms, radiusDamage, damage, nullptr, sets, result);
            if (WasDamaged(result)) {
              continue;
            }
          }
        }
      }
    }
    if (blockers.size() < 128) {
      blockers.push_back(id);
    }
  }
}

// Whether the damage gets from pos to one of the object's shapes.
[[gnu::used]] static bool ReachesShapes(CStateManager& mgr, const CVector3f& pos, const CDamageInfo& damage,
                          const ITouchableGOC& touchable, const NPhysicsTypes::CPhysicsNearList& blockers,
                          float radius) {
  if (damage.HitsThroughWalls()) {
    return true;
  }
  const CSphere sphere(pos, radius);
  const ICollisionFilter* filter = &skDamageFilter;
  if (damage.GetCollisionFilter() != nullptr) {
    filter = damage.GetCollisionFilter();
  }
  NPhysicsCollision::SRayResult hit;
  for (const rstl::ncrc_ptr< IPrimitiveShapeData >& shape : touchable.GetPrimitiveShapeList()) {
    if (shape.get() == nullptr) {
      continue;
    }
    const CTransform4f& xf = touchable.GetTouchableObjectTransform();
    const CVector3f& scale = touchable.GetTouchableObjectScale();
    const CVector3f closest = NTouchableUtils::ClampPointToShape(
        pos, shape.get(), NTouchableUtils::SShapeTransformData(xf, scale, CVector3f(0.f, 0.f, 0.f)));
    if (close_enough(pos, closest, 0.0001f)) {
      return true;
    }
    const CVector3f delta = pos - closest;
    if (delta.MagSquared() > radius * radius &&
        !NTouchableUtils::DoShapesOverlap(
            sphere, shape.get(), NTouchableUtils::SShapeTransformData(xf, scale, CVector3f(0.f, 0.f, 0.f)))) {
      continue;
    }
    const CFixedLengthRay ray(pos, closest);
    hit = NPhysicsCollision::SRayResult();
    const NCollisionRayCast::ERayResult result = NPhysicsCollision::RayIntersection(
        *mgr.PhysicsWorld(), blockers, ray, *filter, NCollisionRayCast::kBT_Unknown1, hit);
    if (result == NCollisionRayCast::kRR_Inside || result == NCollisionRayCast::kRR_Hit) {
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(hit.mScriptObjectId);
      const TUniqueId entity = component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId;
      if (entity == touchable.GetEntityUniqueId()) {
        return true;
      }
    } else if (result == NCollisionRayCast::kRR_Miss) {
      return true;
    }
  }
  return false;
}

// The same for an object that only the physics know: up to its center.
[[gnu::used]] static bool ReachesObject(CStateManager& mgr, const CVector3f& pos, const CDamageInfo& damage,
                          const CPhysicsObject& object, const NPhysicsTypes::CPhysicsNearList& blockers) {
  if (damage.HitsThroughWalls()) {
    return true;
  }
  const CVector3f center = object.GetTransformedCollisionBounds().GetCenterPoint();
  if (close_enough(pos, center, 0.0001f)) {
    return true;
  }
  const CFixedLengthRay ray(pos, center);
  NPhysicsCollision::SRayResult hit;
  const ICollisionFilter* filter = &skDamageFilter;
  if (damage.GetCollisionFilter() != nullptr) {
    filter = damage.GetCollisionFilter();
  }
  const NCollisionRayCast::ERayResult result = NPhysicsCollision::RayIntersection(
      *mgr.PhysicsWorld(), blockers, ray, *filter, NCollisionRayCast::kBT_Unknown1, hit);
  if (result == NCollisionRayCast::kRR_Inside || result == NCollisionRayCast::kRR_Hit) {
    return hit.mObjectId == object.GetId();
  }
  return result == NCollisionRayCast::kRR_Miss;
}

// The damage of one place; hit gets who had it.
[[gnu::used]] static void ApplyDamageAround(CStateManager& mgr, const CVector3f pos, TUniqueId attacker, const CDamageInfo& damage,
                              const TIgnoreList& ignored, const TDamageCallback& callback,
                              const NTouchableUtils::CGameNearList& touchables,
                              const NPhysicsTypes::CPhysicsNearList& objects,
                              const NPhysicsTypes::CPhysicsNearList& blockers, TIgnoreList& hit) {
  CStateManagerObject& components = mgr.ObjectManager();
  const CGameObjectComponent* const attackerComponent = components.GetComponentById(attacker);
  const TUniqueId attackerEntity =
      attackerComponent != nullptr ? attackerComponent->GetEntityUniqueId() : kInvalidUniqueId;
  const CSphere sphere(pos, damage.GetRadius());
  const CSphere fullSphere(pos, damage.GetFullDamageRadius());
  CDamageInfo radiusDamage(damage);
  radiusDamage.AddSourceFlags(4);
  CDamageInfo fullDamage(damage);
  fullDamage.SetRadius(0.f);
  TPrimitiveSets sets;

  for (const TUniqueId id : touchables.GetIds()) {
    CGameObjectComponent* const component = components.ComponentById(id);
    if (component == nullptr || component->GetInterfaceType() != kTouchable) {
      continue;
    }
    const ITouchableGOC& touchable = static_cast< const ITouchableGOC& >(*component);
    const CEntityGOC& entity = *touchable.EntityGOC();
    const TUniqueId& entityId = entity.GetUniqueId();
    if (rstl::find(hit.begin(), hit.end(), entityId) != hit.end() ||
        rstl::find(ignored.begin(), ignored.end(), entityId) != ignored.end() || entityId == attackerEntity) {
      continue;
    }
    const SDamageParameters parms(attacker, touchable.GetUniqueId(), SDamageParameters::kK_Direct);
    CDamageResult result = CDamageResult::skNone;
    if (damage.HitsBlockers() &&
        entity.GetFirstComponentByComponentType(EGOComponentType(kCharacterPrimitives)) == kInvalidUniqueId) {
      const CTakeDamageGOC* const takeDamage = FindConstTakeDamage(mgr, *touchable.EntityGOC());
      if (takeDamage != nullptr && !takeDamage->IsHurtBy(mgr, radiusDamage) &&
          !(damage.GetFullDamageRadius() > 0.f && takeDamage->IsHurtBy(mgr, fullDamage))) {
        continue;
      }
    }
    if (damage.GetFullDamageRadius() > 0.f &&
        NTouchableUtils::DoBoundsOverlap(fullSphere, touchable, CVector3f::skZeroVector) &&
        ReachesShapes(mgr, pos, damage, touchable, blockers, damage.GetFullDamageRadius())) {
      ApplyDamageToEntity(mgr, entity, parms, fullDamage, damage, &callback, sets, result);
    } else if (damage.GetRadius() > damage.GetFullDamageRadius() &&
               NTouchableUtils::DoBoundsOverlap(sphere, touchable, CVector3f::skZeroVector) &&
               ReachesShapes(mgr, pos, damage, touchable, blockers, damage.GetRadius())) {
      ApplyDamageToEntity(mgr, entity, parms, radiusDamage, radiusDamage, &callback, sets, result);
    }
    if (WasDamaged(result)) {
      hit.reserve_by_double_for_push_back_if_overflowed();
      hit.push_back(entityId);
    }
  }

  const CCollidableSphere fullShape(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), fullSphere, CCollidableSphere::kTB_Unknown0);
  const CCollidableSphere shape(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), sphere, CCollidableSphere::kTB_Unknown0);
  for (const TPhysicsObjectId id : objects) {
    const CPhysicsObject* const object = mgr.PhysicsWorld()->GetPhysicsObjectById(id);
    if (object == nullptr) {
      continue;
    }
    const CGameObjectComponent* const component = components.ComponentById(object->GetScriptObjectId());
    if (component == nullptr) {
      continue;
    }
    const CEntityGOC& entity = *component->EntityGOC();
    const TUniqueId& entityId = entity.GetUniqueId();
    if (rstl::find(ignored.begin(), ignored.end(), entityId) != ignored.end() || entityId == attackerEntity ||
        rstl::find(hit.begin(), hit.end(), entityId) != hit.end()) {
      continue;
    }
    if (entity.GetFirstComponentByComponentType(EGOComponentType(kCharacterPrimitivesCollision)) != kInvalidUniqueId &&
        CCharacterPrimitivesCollisionGOC::CastToConstPtr(component) == nullptr) {
      continue;
    }
    CDamageResult result = CDamageResult::skNone;
    if (damage.GetFullDamageRadius() > 0.f &&
        NPhysicsCollision::GetCollision_Boolean(fullShape, CTransform4f::skIdentity, *object, skDamageFilter) &&
        ReachesObject(mgr, pos, damage, *object, blockers)) {
      const SDamageParameters parms(attacker, object->GetScriptObjectId(), SDamageParameters::kK_Direct);
      ApplyDamageToEntity(mgr, entity, parms, fullDamage, damage, &callback, sets, result);
    } else if (damage.GetRadius() > damage.GetFullDamageRadius() &&
               NPhysicsCollision::GetCollision_Boolean(shape, CTransform4f::skIdentity, *object, skDamageFilter) &&
               ReachesObject(mgr, pos, damage, *object, blockers)) {
      const SDamageParameters parms(attacker, object->GetScriptObjectId(), SDamageParameters::kK_Direct);
      ApplyDamageToEntity(mgr, entity, parms, radiusDamage, damage, &callback, sets, result);
    }
    if (WasDamaged(result)) {
      hit.reserve_by_double_for_push_back_if_overflowed();
      hit.push_back(entityId);
    }
  }
}

[[gnu::used]] static void ApplyRadiusDamage(CStateManager& mgr, TUniqueId attacker, const CDamageInfo& damage,
                              const TIgnoreList& ignored, const TDamageCallback& callback) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(attacker);
  if (component == nullptr) {
    return;
  }
  const CEntityGOC* const entity = component->EntityGOC();
  if (entity == nullptr) {
    return;
  }
  const CVector3f pos = entity->Placement().mTranslation;
  const float radius = GetLargestRadius(damage);
  const CAABox box(CVector3f(pos.GetX() - radius, pos.GetY() - radius, pos.GetZ() - radius),
                   CVector3f(pos.GetX() + radius, pos.GetY() + radius, pos.GetZ() + radius));
  NTouchableUtils::CGameNearList touchables(mgr.GetObjectManager());
  NPhysicsTypes::CPhysicsNearList objects;
  NPhysicsTypes::CPhysicsNearList blockers;
  BuildNearLists(mgr, *entity, damage, box, touchables, objects, blockers);
  TIgnoreList hit;
  ApplyDamageAround(mgr, pos, attacker, damage, ignored, callback, touchables, objects, blockers, hit);
}

// The one that both kinds of ApplyDamage call.
[[gnu::used]] static void ApplyDamageInternal(CStateManager& mgr, TUniqueId attacker, TUniqueId target, const CDamageInfo& damage,
                                const CDamageInfo& radiusDamage, const TDamageCallback& callback,
                                const TIgnoreList& ignored) {
  if (damage.GetDamageSource() == CDamageDescriptor::kDS_Invalid) {
    return;
  }
  TIgnoreList done(ignored);
  const SDamageParameters parms(attacker, target, SDamageParameters::kK_Direct);
  const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(target);
  if (const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr) {
    const TUniqueId& entityId = entity->GetUniqueId();
    if (rstl::find(ignored.begin(), ignored.end(), entityId) == ignored.end()) {
      CDamageResult result = CDamageResult::skNone;
      TPrimitiveSets sets;
      ApplyDamageToEntity(mgr, *entity, parms, damage, damage, &callback, sets, result);
      done.reserve_by_double_for_push_back_if_overflowed();
      done.push_back(entityId);
    }
  }
  if (radiusDamage.GetRadius() > 0.f) {
    ApplyRadiusDamage(mgr, attacker, radiusDamage, done, callback);
  }
}

void ApplyDamage(CStateManager& mgr, TUniqueId attacker, TUniqueId target, const CDamageInfo& damage,
                 const TDamageCallback& callback, const TIgnoreList& ignored) {
  ApplyDamageInternal(mgr, attacker, target, damage, damage, callback, ignored);
}

void ApplyDamage(CStateManager& mgr, TUniqueId attacker, TUniqueId target, const CDamageInfo& damage,
                 const CDamageInfo& radiusDamage, const TDamageCallback& callback, const TIgnoreList& ignored) {
  ApplyDamageInternal(mgr, attacker, target, damage, radiusDamage, callback, ignored);
}

void ApplyDamageToWorld(CStateManager& mgr, TUniqueId attacker, TUniqueId ignored, const CDamageInfo& damage,
                        const TDamageCallback& callback) {
  TIgnoreList list;
  list.push_back(ignored);
  ApplyDamageToWorld(mgr, attacker, list, damage, callback);
}

void ApplyDamageToWorld(CStateManager& mgr, TUniqueId attacker, const TIgnoreList& ignored,
                        const CDamageInfo& damage, const TDamageCallback& callback) {
  if (damage.GetDamageSource() != CDamageDescriptor::kDS_Invalid && damage.GetRadius() > 0.f) {
    ApplyRadiusDamage(mgr, attacker, damage, ignored, callback);
  }
}

// Goes along the spline in steps of a length, but stops at each knot too.
class CSplineWalker { // the names are guesses
public:
  inline CSplineWalker(const CMotionSpline& spline, float from, float to, float step)
  : mSpline(spline), mTo(to), mDistance(to - from), mSign(CMath::FastFSel(mDistance, 1.f, -1.f)), mStep(mSign * step) {}

  template < typename F >
  inline void ForEach(float from, F function) const {
    if (__builtin_fabsf(mStep) < 1e-05f) {
      function(mSpline.GetInterpolatedSplinePointByLength(from));
      return;
    }
    uint knot = mSpline.GetKnotIndexByLength(from);
    if (mSign < 0.f) {
      knot = rstl::min_val(knot + 1, uint(mSpline.GetKnotCount() - 1));
    }
    for (float at = from; (mDistance >= 0.f && at <= mTo) || (mSign < 0.f && at >= mTo);) {
      function(mSpline.GetInterpolatedSplinePointByLength(at));
      at += mStep;
      if (mDistance >= 0.f && knot < uint(mSpline.GetKnotCount() - 1)) {
        const float next = mSpline.GetKnotLength(knot + 1);
        if (next < at) {
          at = next;
          ++knot;
        }
      } else if (mSign < 0.f && knot != 0) {
        const float next = mSpline.GetKnotLength(knot - 1);
        if (next > at) {
          at = next;
          --knot;
        }
      }
    }
  }

private:
  const CMotionSpline& mSpline;
  float mTo;
  float mDistance;
  float mSign;
  float mStep;
};

void ApplyDamageToWorld(CStateManager& mgr, TUniqueId attacker, const TIgnoreList& ignored,
                        const CDamageInfo& damage, const CMotionSpline& spline, float from, float to,
                        const TDamageCallback& callback) {
  if (damage.GetDamageSource() == CDamageDescriptor::kDS_Invalid || !(damage.GetRadius() > 0.f)) {
    return;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(attacker);
  if (component == nullptr) {
    return;
  }
  const CEntityGOC* const entity = component->EntityGOC();
  if (entity == nullptr || spline.GetControlPointCount() == 0) {
    return;
  }
  const float radius = GetLargestRadius(damage);
  if (__builtin_fabsf(radius) < 1e-05f) {
    return;
  }
  const CSplineWalker walker(spline, from, to, radius);
  CAABox box = CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
  walker.ForEach(from, [&](const CVector3f& point) { box.AccumulateBounds(point); });
  box = box.MakePaddedAABox(CVector3f(1.f, 1.f, 1.f) * radius);

  NTouchableUtils::CGameNearList touchables(mgr.GetObjectManager());
  NPhysicsTypes::CPhysicsNearList objects;
  NPhysicsTypes::CPhysicsNearList blockers;
  BuildNearLists(mgr, *entity, damage, box, touchables, objects, blockers);
  TIgnoreList hit;
  walker.ForEach(from, [&](const CVector3f& point) {
    ApplyDamageAround(mgr, point, attacker, damage, ignored, callback, touchables, objects, blockers, hit);
  });
}

void ApplyDamageDirectly(CStateManager& mgr, TUniqueId attacker, TUniqueId target, const CDamageInfo& damage,
                         const TDamageCallback& callback) {
  if (!damage.HasDamageTypes()) {
    return;
  }
  CDamageInfo direct(damage);
  direct.AddSourceFlags(8);
  ApplyDamageInternal(mgr, attacker, target, direct, direct, callback, TIgnoreList());
}

bool HasDamageResponse(const CStateManager& mgr, TUniqueId target, const CDamageDescriptor& damage) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(target);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    if (const CTakeDamageGOC* const takeDamage = GetTakeDamage(mgr, *component->EntityGOC())) {
      return takeDamage->HasDamageResponse(mgr, damage);
    }
  }
  return false;
}

const CTakeDamageGOC* GetTakeDamage(const CStateManager& mgr, const CEntityGOC& entity) {
  const CTakeDamageGOC* const takeDamage = FindConstTakeDamage(mgr, entity);
  return takeDamage != nullptr && takeDamage->IsReallyActive() ? takeDamage : nullptr;
}

CTakeDamageGOC* TakeDamage(const CStateManager& mgr, const CEntityGOC& entity) {
  return const_cast< CTakeDamageGOC* >(GetTakeDamage(mgr, entity));
}

bool IsWithinDamageRadius(const CStateManager& mgr, TUniqueId attacker, TUniqueId target, float radius) {
  const CStateManagerObject& components = mgr.GetObjectManager();
  const CGameObjectComponent* const attackerComponent = components.GetComponentById(attacker);
  if (attackerComponent == nullptr) {
    return false;
  }
  const CEntityGOC* const attackerEntity = attackerComponent->EntityGOC();
  if (attackerEntity == nullptr) {
    return false;
  }
  const CGameObjectComponent* const targetComponent = components.GetComponentById(target);
  if (targetComponent == nullptr) {
    return false;
  }
  const CEntityGOC* const targetEntity = targetComponent->EntityGOC();
  if (targetEntity == nullptr) {
    return false;
  }
  const CVector3f& pos = attackerEntity->Placement().mTranslation;
  if ((pos - targetEntity->Placement().mTranslation).MagSquared() <= radius * radius) {
    return true;
  }
  const CSphere sphere(pos, radius);
  rstl::vector< TUniqueId > ids;
  targetEntity->GetAllComponentsByInterfaceType(components, kTouchable, ids);
  for (const TUniqueId id : ids) {
    const CGameObjectComponent* const component = components.GetComponentById(id);
    if (component == nullptr || component->GetInterfaceType() != kTouchable) {
      continue;
    }
    const ITouchableGOC& touchable = static_cast< const ITouchableGOC& >(*component);
    if (touchable.GetSelfTouchTags().IsBitSet(mgr.TouchManager()->GetDamageTag()) &&
        NCollisionBoolean::Sphere_AABox(sphere, touchable.GetTouchBounds(mgr))) {
      return true;
    }
  }
  return false;
}

bool HasDamage(const rstl::array< float, 5 >& damage) {
  for (const float amount : damage) {
    if (amount >= 0.5f) {
      return true;
    }
  }
  return false;
}

float GetTotalDamage(const rstl::array< float, 5 >& damage) {
  float total = 0.f;
  for (const float amount : damage) {
    total += amount;
  }
  return total;
}

CDamageOverTime::CDamageOverTime(const SLdrDamageOverTime& ldr, const CDataEnumValue& weaponType,
                                 const CDataEnumValue& x24, TUniqueId originator)
: mOriginatorId(originator)
, mType(CDataEnumValue::Invalid())
, mAmount(NDamageType::create_damage_type_amount_from_ldr(ldr.mDamageTypeAmount))
, mSourceFlags(0x40)
, mWeaponType(weaponType)
, x24_(x24)
, x28_(ldr.x60_)
, mSpline(ldr.mSpline)
, mAge(0.f)
, mTimeToNextTick(0.f)
, x70_(ldr.x54_)
, x74_(ldr.x61_)
, x78_(ldr.x61_ ? ldr.x58_ : 0)
, x7c_(ldr.x61_ ? ldr.x58_ : 0)
, x80_(ldr.x61_ ? float(ldr.x58_) : 0.f) // the count, not the time (x5c_): the game's mistake
, mDone()
, x98_(false) // not from the data here
, x99_(false) {}

CDamageDescriptor CDamageOverTime::GetDamageDescriptor() const {
  return CDamageInfo(CDamageDescriptor::kDS_OverTime, mAmount, mWeaponType, x24_, 0, 2, 0);
}

void CDamageOverTime::Refresh(const rstl::optional_object< CDamageOverTime >& damage) {
  x74_ = false;
  if (damage.valid()) {
    mAmount = damage->mAmount;
    x70_ = damage->x70_;
  }
  if (x78_ > 0) {
    x7c_ = x78_;
    if (mTimeToNextTick > x70_) {
      mTimeToNextTick = x70_;
    }
  }
}

bool CDamageOverTime::Update(CStateManager& mgr, CTakeDamageGOC& target, float dt) {
  mAge += dt;
  if (x99_) {
    if (const CDynamicActorCollisionGOC* const collision =
            FindComponent< CDynamicActorCollisionGOC >(mgr, *target.EntityGOC(), kDynamicActorCollision)) {
      bool inLiquid = false;
      bool inDamagingLiquid = false;
      if (const CLiquidInhabitantGOC* const inhabitant =
              FindComponent< CLiquidInhabitantGOC >(mgr, *target.EntityGOC(), kLiquidInhabitant)) {
        inLiquid = inhabitant->IsInLiquid();
        inDamagingLiquid = inhabitant->IsInDamagingLiquid(mgr);
      }
      if (!inDamagingLiquid && (collision->IsOnGroundCollision(mgr) || inLiquid)) {
        return false;
      }
    }
  }
  if (x74_ && x7c_ > 0 && mTimeToNextTick > x80_) {
    mTimeToNextTick = x80_;
  }
  mTimeToNextTick -= dt;
  bool goesOn = true;
  if (mTimeToNextTick <= 0.f) {
    if (!x74_) {
      goesOn = Tick(mgr, target);
    } else if (x7c_ > 0) {
      goesOn = Tick(mgr, target);
      --x7c_;
    } else {
      goesOn = false;
    }
    if (goesOn) {
      mTimeToNextTick += x74_ ? x80_ : x70_;
    }
  }
  x74_ = true;
  return goesOn;
}

bool CDamageOverTime::Tick(CStateManager& mgr, CTakeDamageGOC& target) {
  NDamageType::TDamageAmount amount = mAmount;
  if (x28_) {
    NDamageType::ScaleDamageTypeAmount(amount, mSpline.EvaluateAt(mAge, nullptr));
  }
  if (x74_ && x98_) {
    NDamageType::AddDamageTypeAmount(mDone, amount);
    return true;
  }
  if (!NDamageType::AreEqual(mDone, NDamageType::get_zero_damage())) {
    NDamageType::AddDamageTypeAmount(amount, mDone);
    mDone = NDamageType::TDamageAmount();
  }
  CDamageResult result = {kInvalidUniqueId, CDamageResult::kR_None, 0.f};
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(target.GetUniqueId());
  const SDamageParameters parms(mOriginatorId,
                                component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId,
                                SDamageParameters::kK_Direct);
  target.ApplyDamage(mgr, parms,
                     CDamageInfo(CDamageDescriptor::kDS_OverTime, amount, mWeaponType, x24_, mSourceFlags, 2, 0),
                     result);
  return uint(result.mResult) - 4 > 2;
}

} // namespace NDamageUtil

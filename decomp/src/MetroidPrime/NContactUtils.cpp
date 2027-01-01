#include "MetroidPrime/NContactUtils.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorInteractionGOC.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CProjectileGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "Simd.hpp"
#include "libm.h"

namespace NContactUtils {
// The names are guesses.
static const TContactZones skAboveBelowFrontBack(ushort(1 << kCZ_Unknown1 | 1 << kCZ_Unknown2 | 1 << kCZ_Unknown3 |
                                                        1 << kCZ_Unknown4));
static const TContactZones skFrontBack(ushort(1 << kCZ_Unknown3 | 1 << kCZ_Unknown4));
static const TContactZones skAnimation(ushort(1 << kCZ_Unknown3 | 1 << kCZ_Unknown4 | 1 << kCZ_Unknown5 |
                                              1 << kCZ_Unknown6));
static const float skFastSpeedSquared = 50.f * 50.f;

// Only the processor's first estimate, good to about 1 in 256.
static inline float RoughReciprocal(float v) {
  return vget_lane_f32(vrecpe_f32(vset_lane_f32(v, vdup_n_f32(1.f), 0)), 0);
}

// How the entity flies, if it is a projectile and so fast that it could pass through half of the other one in a frame.
static bool GetFastProjectileVelocity(const CStateManager& mgr, const CEntityGOC& entity, CVector3f& velocity,
                                      const CEntityGOC& other) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  CVector3f current;
  if (const CProjectileGOC* const projectile = CProjectileGOC::CastToConstPtr(objects.GetComponentById(
          entity.GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x49ad3e69))))) {
    current = projectile->GetVelocity();
  } else {
    const CActorInteractionGOC* const interaction = CActorInteractionGOC::CastToConstPtr(objects.GetComponentById(
        entity.GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xc7b43da6))));
    if (interaction == nullptr || interaction->GetAdapter() == nullptr) {
      velocity = CVector3f::skZeroVector;
      return false;
    }
    const rstl::optional_object< CVector3f > found = interaction->GetAdapter()->GetProjectileVelocityWR(mgr);
    if (!found.valid()) {
      velocity = CVector3f::skZeroVector;
      return false;
    }
    current = *found;
  }
  velocity = CVector3f::skZeroVector;
  float limit = skFastSpeedSquared;
  const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(other, mgr);
  if (bounds.valid()) {
    const CVector3f& min = (*bounds).GetMinPoint();
    const CVector3f& max = (*bounds).GetMaxPoint();
    const float smallest = CMath::FastMin(CMath::FastMin(max.GetX() - min.GetX(), max.GetY() - min.GetY()),
                                          max.GetZ() - min.GetZ());
    const float speed = smallest * 0.5f * RoughReciprocal(CGameArchitectureSupport::GetSimulationTimeStep());
    limit = CMath::FastMin(limit, speed * speed);
  }
  if (current.MagSquared() >= limit) {
    velocity = current;
    return true;
  }
  return false;
}

// Which of the zones the direction points to most.
static EContactZone FindZone(const CVector3f& direction, const CTransform4f& xf, const TContactZones& zones) {
  const CVector3f right = xf.GetColumn(0);
  const CVector3f up = xf.GetColumn(1);
  const CVector3f forward = xf.GetColumn(2);
  const CVector3f frontRight = (forward + right).AsNormalized();
  const CVector3f frontLeft = (forward - right).AsNormalized();
  const float dotUp = CVector3f::Dot(up, direction);
  const float dotForward = CVector3f::Dot(forward, direction);
  const float dotRight = CVector3f::Dot(right, direction);
  const float dotFrontRight = CVector3f::Dot(frontRight, direction);
  const float dotFrontLeft = CVector3f::Dot(frontLeft, direction);
  const float dots[] = {dotUp,     -dotUp,        dotForward,   -dotForward,   dotRight,
                        -dotRight, dotFrontRight, dotFrontLeft, -dotFrontLeft, -dotFrontRight};
  float best = -__FLT_MAX__;
  EContactZone result = kCZ_None;
  for (int i = 0; i < 10; ++i) {
    const EContactZone zone = EContactZone(kCZ_Unknown1 + i);
    if (zones.Has(zone) && dots[i] > best) {
      best = dots[i];
      result = zone;
    }
  }
  return __builtin_fabsf(best) < 1e-5f ? kCZ_Unknown3 : result;
}

EContactZone GetContactZone(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC& other,
                            EUseTouchBoundsForContactZone useTouchBounds, const TContactZones& zones,
                            rstl::optional_object< CTransform4f > xf) {
  const CTransform4f at = xf.valid() ? *xf : entity.GetTransform();
  CVector3f direction;
  if (!GetFastProjectileVelocity(mgr, entity, direction, other)) {
    if (GetFastProjectileVelocity(mgr, other, direction, entity)) {
      direction = -direction;
    } else {
      CVector3f from = entity.Placement().mTranslation;
      CVector3f to = other.Placement().mTranslation;
      if (useTouchBounds == kUTB_Yes) {
        const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(entity, mgr);
        if (bounds.valid()) {
          from = (*bounds).GetCenterPoint();
        }
        const rstl::optional_object< CAABox > otherBounds = NEntityUtils::GetTouchBounds(other, mgr);
        if (otherBounds.valid()) {
          to = (*otherBounds).GetCenterPoint();
        }
      }
      direction = to - from;
    }
  }
  if (close_enough(direction, CVector3f::skZeroVector, 0.0001f)) {
    return kCZ_Unknown3;
  }
  return FindZone(direction, at, zones);
}

EContactZone GetAnimationContactZone(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC& other,
                                     EUseTouchBoundsForContactZone useTouchBounds,
                                     rstl::optional_object< CTransform4f > xf) {
  return GetContactZone(mgr, entity, other, useTouchBounds, skAnimation, xf);
}

EContactZone GetFrontBackContactZone(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC& other,
                                     EUseTouchBoundsForContactZone useTouchBounds,
                                     rstl::optional_object< CTransform4f > xf) {
  return GetContactZone(mgr, entity, other, useTouchBounds, skFrontBack, xf);
}

EContactZone CalculateContactZone(const CStateManager&, const CVector3f& direction, const CTransform4f& xf,
                                  const TContactZones& zones) {
  return FindZone(direction, xf, zones);
}

EContactZone CalculateContactZone(const CStateManager& mgr, const CVector3f& position,
                                  const CCreatureMovementGOC* movement, const CTransform4f& xf, const CAABox& bounds,
                                  const TContactZones& zones) {
  const CVector3f direction = position - bounds.GetCenterPoint();
  if (zones.GetBits() == skAboveBelowFrontBack.GetBits()) {
    if (!(position.GetY() <= bounds.GetMaxPoint().GetY()) || !(position.GetY() >= bounds.GetMinPoint().GetY())) {
      return CVector3f::Dot(direction, xf.GetColumn(1)) < 0.f ? kCZ_Unknown2 : kCZ_Unknown1;
    }
    const CVector3f facing =
        movement != nullptr ? movement->GetAnimationFacingDirectionWR(mgr) : xf.GetColumn(2);
    return CVector3f::Dot(direction, facing) < 0.f ? kCZ_Unknown4 : kCZ_Unknown3;
  }
  return FindZone(direction, xf, zones);
}

// The cosine of 35 degrees; the name is a guess.
static inline float KnockAsideLimit() {
  static const float skLimit = __builtin_cosf(0.61086524f);
  return skLimit;
}

EContactZone CalculateContactZoneKnockAside(const CVector3f& velocity, const CTransform4f& attacker,
                                            const CTransform4f& xf) {
  const CVector2f forward = CVector2f(xf.Get(0, 2), xf.Get(2, 2)).AsNormalizedOrZero();
  const CVector2f right = CVector2f(xf.Get(0, 0), xf.Get(2, 0)).AsNormalizedOrZero();
  CVector2f direction(attacker.Get(0, 2), attacker.Get(2, 2));
  if (CVector2f(velocity.GetX(), velocity.GetZ()).IsNormalizable()) {
    direction = CVector2f(velocity.GetX(), velocity.GetZ()).AsNormalizedOrZero();
  }
  const float dotForward = CVector2f::Dot(forward, direction);
  const float dotRight = CVector2f::Dot(right, direction);
  const float along[] = {dotForward, -dotForward, dotRight, -dotRight};
  // Where it will be a little later, as seen from the one that is hit.
  const CVector2f to = CVector2f(attacker.Get(0, 3) + velocity.GetX() * 0.17f - xf.Get(0, 3),
                                 attacker.Get(2, 3) + velocity.GetZ() * 0.17f - xf.Get(2, 3))
                           .AsNormalizedOrZero();
  const float toForward = CVector2f::Dot(forward, to);
  const float toRight = CVector2f::Dot(right, to);
  const float sides[] = {toForward, -toForward, toRight, -toRight};
  float best = -__FLT_MAX__;
  EContactZone result = kCZ_None;
  for (int i = 0; i < 4; ++i) {
    if (__builtin_fabsf(along[i]) <= KnockAsideLimit() && sides[i] >= best) {
      best = sides[i];
      result = EContactZone(kCZ_Unknown3 + i);
    }
  }
  return result;
}

CGameObjectComponent* GetOtherTouchableGOC(CStateManager& mgr, const CCollisionContact& contact) {
  CStateManagerObject& objects = mgr.ObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(contact.GetScriptObjectId());
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return nullptr;
  }
  const CEntityGOC& entity = *component->EntityGOC();
  TUniqueId id;
  if (entity.IsPlayer()) {
    const TUniqueId collisionId = entity.GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
    const CDynamicActorCollisionGOC* const collision =
        collisionId == kInvalidUniqueId
            ? nullptr
            : static_cast< const CDynamicActorCollisionGOC* >(objects.ComponentById(collisionId));
    if (collision == nullptr) {
      return nullptr;
    }
    id = collision->GetTouchableId(mgr);
  } else {
    const TUniqueId primitivesId = entity.GetFirstComponentByComponentType(EGOComponentType(kGOC_CharacterPrimitives));
    const CCharacterPrimitivesGOC* const primitives =
        primitivesId == kInvalidUniqueId
            ? nullptr
            : static_cast< const CCharacterPrimitivesGOC* >(objects.ComponentById(primitivesId));
    if (primitives == nullptr) {
      return nullptr;
    }
    const CCharacterPrimitivesGOC::CCharacterPrimitiveInfo* const info =
        primitives->GetCharacterPrimitiveInfo(contact.GetPhysicsObjectId());
    if (info == nullptr) {
      return nullptr;
    }
    id = info->GetTouchSetId();
  }
  CGameObjectComponent* const touchable = objects.ComponentById(id);
  if (touchable == nullptr || touchable->GetInterfaceType() != EComponentInterfaceType(0x3f069be4)) {
    return nullptr;
  }
  return touchable;
}

bool IsValidForCompositeBoundsInclusion(const CStateManager& mgr, const TUniqueId& id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(component != nullptr ? component->EntityGOC() : nullptr);
  return entity != nullptr && entity->HasAnyFlag(0x180);
}

bool IsValidForWorldInteraction(const CStateManager&, const CEntityGOC* entity) {
  return entity == nullptr || !entity->IsProjectile();
}

bool IsContactAboveStepupHeight(const CStateManager& mgr, const CCollisionContact& contact,
                                const CCollisionInfoList& list, const CDynamicActorCollisionGOC& collision) {
  const CPhysicsObject* const object = collision.GetPhysicsObject(mgr);
  if (object == nullptr) {
    return false;
  }
  const float top = contact.GetCollisionArea(list).GetMaxPoint().GetY();
  const float stepUp = collision.GetStepUpDistance();
  return object->GetTransformedCollisionBounds().GetMinPoint().GetY() < top - stepUp;
}

CVector3f CalculateSnapVector(EContactZone zone, const CVector3f& direction,
                              const rstl::optional_object< CDamageInfo >& info, const CTransform4f& xf,
                              const CTransform4f& attacker, const CGameObjectComponent&) {
  if (info.valid() && (*info).GetOverrideKnockbackCalculation() == 5) {
    if (zone == kCZ_Unknown3 || zone == kCZ_Unknown4) {
      const CVector3f right(attacker.Get(0, 0), 0.f, attacker.Get(2, 0));
      return xf.Get(0, 2) * right.GetX() + xf.Get(2, 2) * right.GetZ() >= 0.f
                 ? right
                 : CVector3f(-right.GetX(), 0.f, -right.GetZ());
    }
    if (zone == kCZ_Unknown5 || zone == kCZ_Unknown6) {
      const CVector3f forward(attacker.Get(0, 2), 0.f, attacker.Get(2, 2));
      return xf.Get(0, 0) * attacker.Get(0, 0) + xf.Get(2, 0) * attacker.Get(2, 0) >= 0.f
                 ? forward
                 : CVector3f(-forward.GetX(), 0.f, -forward.GetZ());
    }
    return xf.GetColumn(2);
  }
  const CVector3f flat(direction.GetX(), 0.f, direction.GetZ());
  const CVector3f back = -flat;
  const CVector3f snaps[] = {back, back, back, back, flat, CVector3f(flat.GetZ(), 0.f, back.GetX()),
                             CVector3f(back.GetZ(), 0.f, flat.GetX())};
  return snaps[zone];
}
} // namespace NContactUtils

#include "MetroidPrime/NProjectile.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CCreatureEvadeBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureProjectileLauncherGOC.hpp"
#include "MetroidPrime/Components/CProjectileIntersectionHintGOC.hpp"
#include "MetroidPrime/Components/IAimTargetGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NMotionUtils.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileConstraints.hpp"

extern "C" double asin(double);

namespace NProjectile {

static const EGOComponentType skCT_IntersectionHint = EGOComponentType(0xfda2465a);
static const EGOComponentType skCT_EvadeBehavior = EGOComponentType(0xc062fd1a);
static const EGOComponentType skCT_ProjectileLauncher = EGOComponentType(0xde991e1e);
static const EComponentInterfaceType skAimTargetInterface = EComponentInterfaceType(0x646bb281);

static const float skPi = 3.1415927f;
static const float skRadiansPerDegree = 0.017453292f;

template < typename T >
static inline const T* FindComponent(const CStateManager& mgr, const TUniqueId& id) {
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  return static_cast< const T* >(const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id));
}

static inline const CProjectileIntersectionHintGOC* GetHint(const CStateManager& mgr, const CEntityGOC& target) {
  return FindComponent< CProjectileIntersectionHintGOC >(
      mgr, target.GetFirstComponentByComponentType(skCT_IntersectionHint));
}

static inline rstl::optional_object< CAABox > GetBounds(const CStateManager& mgr, const CEntityGOC& target) {
  if (const CPhysicsObject* const object = NEntityUtils::GetPhysicsObject(mgr, target)) {
    return object->GetTransformedCollisionBounds();
  }
  return NEntityUtils::GetTouchBounds(target, mgr);
}

TUniqueId find_closest_creature(const CStateManager& mgr, const CVector3f& position, TUniqueId exclude) {
  TUniqueId closest = kInvalidUniqueId;
  float closestDistance = 3.4028235e+38f;
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
       mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
    if (list.get() == nullptr) {
      continue;
    }
    const CCreatureBaseGOC* next;
    for (const CCreatureBaseGOC* it = static_cast< const TCreatureBaseList* >(list.get())->GetObjects().first();
         it != nullptr; it = next) {
      next = it->mLinkCreature.mNext;
      if (it->GetEntityUniqueId() == exclude) {
        continue;
      }
      const float distance =
          (NEntityUtils::CalculateAimTargetPosition(mgr, *it->EntityGOC(), -1, 0.f) - position).MagSquared();
      if (distance < closestDistance) {
        closest = it->GetUniqueId();
        closestDistance = distance;
      }
    }
  }
  return closest;
}

TUniqueId find_closest_creature(const CStateManager& mgr, const CVector3f& position) {
  return find_closest_creature(mgr, position, kInvalidUniqueId);
}

CVector3f get_target_gravity_acceleration(const CStateManager& mgr, const CEntityGOC& target) {
  if (const CProjectileIntersectionHintGOC* const hint = GetHint(mgr, target)) {
    CVector3f acceleration = CVector3f::skZeroVector;
    if (hint->GetAccelerationForIntersectionCalculation(mgr, acceleration)) {
      return acceleration;
    }
  }
  return CVector3f::skZeroVector;
}

CVector3f get_target_velocity(const CStateManager& mgr, const CEntityGOC& target) {
  if (const CProjectileIntersectionHintGOC* const hint = GetHint(mgr, target)) {
    CVector3f velocity = CVector3f::skZeroVector;
    if (hint->GetVelocityForIntersectionCalculation(mgr, velocity)) {
      return velocity;
    }
  }
  if (target.IsPlayer()) {
    return NPlayerUtils::GetPlayerVelocity(target, mgr);
  }
  const CCreatureEvadeBehaviorGOC* const evade =
      FindComponent< CCreatureEvadeBehaviorGOC >(mgr, target.GetFirstComponentByComponentType(skCT_EvadeBehavior));
  if (evade != nullptr && evade->IsInEvade()) {
    return CVector3f::skZeroVector;
  }
  const CPhysicsObject* const object = NEntityUtils::GetPhysicsObject(mgr, target);
  if (object == nullptr) {
    return CVector3f::skZeroVector;
  }
  const CPhysicsState& state = object->GetState();
  CVector3f velocity = state.GetVelocity();
  if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
    velocity = state.GetPreviousVelocity();
  }
  if (close_enough(CVector2f(velocity.GetX(), velocity.GetZ()), svector2_Identity, 0.0001f)) {
    // Something else moves it.
    const CVector3f moved = state.GetTranslation() - state.GetPreviousTranslation();
    return moved * ReciprocalEstimateF(CGameArchitectureSupport::GetSimulationTimeStep());
  }
  return velocity;
}

CVector3f get_target_aim_pos(const CStateManager& mgr, const CEntityGOC& target,
                             const rstl::optional_object< CVector3f >& localPosition) {
  if (localPosition.valid()) {
    const rstl::optional_object< CAABox > bounds = GetBounds(mgr, target);
    if (bounds.valid()) {
      const CVector3f center = bounds->GetCenterPoint();
      const float height = bounds->GetMaxPoint().GetY() - bounds->GetMinPoint().GetY();
      if (height > 1.5f) {
        const float low = bounds->GetCenterBottom().GetY() + height * 0.25f;
        const float y = (target.GetTransform() * *localPosition).GetY();
        const float high = bounds->GetCenterTop().GetY() + height * -0.1f;
        return CVector3f(center.GetX(), CMath::FastMin(CMath::FastMax(low, y), high), center.GetZ());
      }
    }
  }
  if (const CProjectileIntersectionHintGOC* const hint = GetHint(mgr, target)) {
    CVector3f position = CVector3f::skZeroVector;
    if (hint->GetPositionForIntersectionCalculation(mgr, position)) {
      return position;
    }
  }
  if (const IAimTargetGOC* const aim = FindComponent< IAimTargetGOC >(
          mgr, target.GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skAimTargetInterface))) {
    return aim->CalculateAimTargetData(mgr, -1, 0.f).mPosition;
  }
  const rstl::optional_object< CAABox > bounds = GetBounds(mgr, target);
  return bounds.valid() ? bounds->GetCenterPoint() : target.Placement().mTranslation;
}

bool get_target_orbit_position(const CStateManager& mgr, const CEntityGOC& target, const CVector3f& position,
                               const CVector3f& velocity, CVector3f& orbit) {
  return target.IsPlayer() && NPlayerUtils::GetPlayerOrbitPosition(mgr, target, position, velocity, orbit);
}

CProjectileConstraints::CProjectileConstraints(float minSpeed, float maxSpeed, float minPitch, float maxPitch,
                                               float maxYaw, float speed)
: mMinSpeed(minSpeed)
, mMaxSpeed(maxSpeed)
, mMinPitch(minPitch)
, mMaxPitch(maxPitch)
, mMaxYaw(maxYaw)
, mSpeed(speed) {}

CProjectileConstraints::CProjectileConstraints(const SLdrProjectileConstraints& data)
: mMinSpeed(data.x0_)
, mMaxSpeed(data.x4_)
, mMinPitch(data.x8_ * skRadiansPerDegree)
, mMaxPitch(data.xc_ * skRadiansPerDegree)
, mMaxYaw(data.x10_ * skRadiansPerDegree)
, mSpeed(data.x14_) {}

bool PredictLinearProjectileIntersectionPosition(const CStateManager& mgr, const CEntityGOC& target,
                                                 const rstl::optional_object< CVector3f >& localPosition,
                                                 const CVector3f& from, float speed, CVector3f& hit) {
  const CVector3f position = get_target_aim_pos(mgr, target, localPosition);
  const CVector3f velocity = get_target_velocity(mgr, target);
  CVector3f orbit = CVector3f::skZeroVector;
  if (get_target_orbit_position(mgr, target, position, velocity, orbit)) {
    return NMotionUtils::PredictLinearProjectileOrbitalIntersection(
        from, speed, position, velocity, orbit, CGameArchitectureSupport::GetSimulationTimeStep(), hit);
  }
  return NMotionUtils::PredictLinearProjectileIntersection(from, speed, position, velocity, hit);
}

bool PredictLinearProjectileIntersectionPosition(const CStateManager& mgr, const CEntityGOC& target,
                                                 const rstl::optional_object< CVector3f >& localPosition,
                                                 const CVector3f& from, float speed,
                                                 const CProjectileConstraints& constraints, const CTransform4f& launcher,
                                                 CVector3f& hit) {
  if (!PredictLinearProjectileIntersectionPosition(mgr, target, localPosition, from, speed, hit)) {
    return false;
  }
  const float minY = CMath::FastSinR(constraints.mMinPitch);
  const float maxY = CMath::FastSinR(constraints.mMaxPitch);
  const float yawCosine = CMath::FastCosR(constraints.mMaxYaw);
  const CVector3f direction = launcher.TransposeRotate((hit - from).AsNormalizedOrZero());
  if (constraints.mMaxYaw < skPi &&
      !CVector2f::IsAngleBetweenLessThanUsingCos(CVector2f(0.f, 1.f), CVector2f(direction.GetX(), direction.GetZ()),
                                                 yawCosine)) {
    return false;
  }
  return minY <= direction.GetY() && direction.GetY() <= maxY;
}

bool PredictArcProjectileIntersectionPosition(const CStateManager& mgr, const CEntityGOC& target, const CVector3f& from,
                                              const rstl::optional_object< CTransform4f >& launcher, float gravity,
                                              const CProjectileConstraints& constraints, CVector3f& velocity,
                                              CVector3f& hit) {
  const CVector3f position = get_target_aim_pos(mgr, target, rstl::optional_object< CVector3f >());
  const CVector3f targetVelocity = get_target_velocity(mgr, target);
  const CVector3f acceleration = get_target_gravity_acceleration(mgr, target);
  if (__builtin_fabsf(gravity) < 1e-05f && launcher.valid()) {
    if (!PredictLinearProjectileIntersectionPosition(mgr, target, rstl::optional_object< CVector3f >(), from,
                                                     constraints.mSpeed, constraints, *launcher, hit)) {
      return false;
    }
    velocity = (hit - from).AsNormalizedOrZero() * constraints.mSpeed;
    return true;
  }
  return PredictArcProjectileIntersectionPosition(position, targetVelocity, acceleration, from, launcher, gravity,
                                                  constraints, velocity, hit);
}

// Tries pitches from the lowest to the highest, then halves its way to the speed that the launcher wants.
bool PredictArcProjectileIntersectionPosition(const CVector3f& target, const CVector3f& targetVelocity,
                                              const CVector3f& targetAcceleration, const CVector3f& from,
                                              const rstl::optional_object< CTransform4f >& launcher, float gravity,
                                              const CProjectileConstraints& constraints, CVector3f& velocity,
                                              CVector3f& hit) {
  const float minSquared = constraints.mMinSpeed * constraints.mMinSpeed;
  const float maxSquared = constraints.mMaxSpeed * constraints.mMaxSpeed;
  const float wantedSquared = constraints.mSpeed * constraints.mSpeed;
  const float yawCosine = CMath::FastCosR(constraints.mMaxYaw);
  CVector3f lowest = CTransform4f::RotateX(CRelAngle::FromRadians(-constraints.mMinPitch)) * CVector3f::skForwardVector;
  CVector3f highest = CTransform4f::RotateX(CRelAngle::FromRadians(-constraints.mMaxPitch)) * CVector3f::skForwardVector;
  if (launcher.valid()) {
    lowest = launcher->Rotate(lowest);
    highest = launcher->Rotate(highest);
  }
  float low = float(asin(double(lowest.GetY())));
  float high = float(asin(double(highest.GetY())));
  float pitch = (low + high) * 0.5f;
  float middle = pitch;
  float step = high - low;
  float closest = 3.4028235e+38f;
  bool found = false;
  for (int tries = 20; tries != 0; --tries) {
    CVector3f tryVelocity = CVector3f::skZeroVector;
    CVector3f tryHit = CVector3f::skZeroVector;
    bool fits = NMotionUtils::PredictArcProjectileIntersection(pitch, constraints.mSpeed, from, gravity, target,
                                                               targetVelocity, targetAcceleration, tryVelocity, tryHit);
    float difference = 0.f;
    if (fits) {
      const float squared = tryVelocity.MagSquared();
      difference = __builtin_fabsf(wantedSquared - squared);
      fits = squared >= minSquared && squared <= maxSquared;
      if (fits && launcher.valid() && constraints.mMaxYaw < skPi) {
        const CVector3f direction = launcher->TransposeRotate(tryVelocity.AsNormalizedOrZero());
        fits = CVector2f::IsAngleBetweenLessThanUsingCos(
            CVector2f(0.f, 1.f), CVector2f(direction.GetX(), direction.GetZ()), yawCosine);
      }
    }
    if (fits && (difference < closest || !found)) {
      closest = difference;
      velocity = tryVelocity;
      hit = tryHit;
      if (found) {
        if (pitch < middle) {
          high = middle;
        } else {
          low = middle;
        }
        middle = (high + low) * 0.5f;
      } else {
        const float next = step + pitch;
        if (next <= high) {
          middle = next;
        } else {
          low = CMath::FastMax(low, pitch - step);
          middle = (pitch + high) * 0.5f;
        }
      }
      found = true;
      pitch = middle;
    } else if (found) {
      if (pitch < middle) {
        low = pitch;
      } else {
        high = pitch;
      }
      pitch = (high + low) * 0.5f;
    } else {
      pitch = step + pitch;
      if (pitch > high) {
        step *= 0.5f;
        pitch = step * 0.5f + low;
      }
    }
  }
  return found;
}

CVector3f PredictTargetPosition(const CStateManager& mgr, const CEntityGOC& target, float time) {
  if (target.IsPlayer()) {
    return NPlayerUtils::PredictPlayerPosition(mgr, target, time);
  }
  return target.Placement().mTranslation + get_target_velocity(mgr, target) * time;
}

bool AdjustProjectileUsingOriginatorInaccuracy(CStateManager& mgr, const CEntityGOC& originator, const CVector3f& start,
                                               float gravity, CVector3f& velocity, CVector3f& target) {
  const CCreatureProjectileLauncherGOC* const launcher = FindComponent< CCreatureProjectileLauncherGOC >(
      mgr, originator.GetFirstComponentByComponentType(skCT_ProjectileLauncher));
  if (launcher == nullptr) {
    return false;
  }
  return const_cast< CCreatureProjectileLauncherGOC* >(launcher)->AdjustArcProjectileUsingInaccuracy(
      mgr, originator.GetTransform().GetColumn(1), start, gravity, velocity, target);
}

CVector3f GetTargetVelocity(const CStateManager& mgr, const CEntityGOC& target) {
  return get_target_velocity(mgr, target);
}

CTransform4f GetOriginatorTransformForContact(const CVector3f& point, const CUnitVector3f& normal) {
  const CVector3f worldUp(0.f, 1.f, 0.f);
  const CVector3f worldSide(1.f, 0.f, 0.f);
  const CVector3f forward = normal;
  CVector3f side = CVector3f::Cross(worldUp, normal);
  if (!close_enough(normal, worldUp, 0.0001f) && side.IsNormalizable()) {
    side.Normalize();
  } else {
    side = worldSide;
  }
  CVector3f up = CVector3f::Cross(forward, side);
  if (up.IsNormalizable()) {
    up.Normalize();
  }
  return CTransform4f::FromColumns(side, up, forward, point);
}

} // namespace NProjectile

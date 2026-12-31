#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"

static const float skDefaultSpeed = 45000.f;
static const float skProjectileLeadTime = 1.5f;

CProjectileInfoMP1::CProjectileInfoMP1(const CObjectId& desc, const CObjectId& owner,
                                       const CDamageInfoMP1& damage)
: mWeaponDescription(NParticleUtilsMP1::build_weapon_description(desc, owner)), mDamageInfo(damage) {}

CProjectileInfoMP1::CProjectileInfoMP1(CInputStream& in, const CObjectId& owner)
: mWeaponDescription(NParticleUtilsMP1::build_weapon_description(CObjectId(in), owner))
, mDamageInfo(in) {}

float CProjectileInfoMP1::GetInitialSpeed() {
  if (mWeaponDescription.GetLast() != nullptr || mWeaponDescription.HasLoaded()) {
    TToken< CWeaponDescription > description = mWeaponDescription;
    if (description.GetT()->GetIVEC().get() != nullptr) {
      CVector3f velocity = CVector3f::skZeroVector;
      if (description.GetT()->GetIVEC().get()->GetConstValue(velocity)) {
        return velocity.Magnitude() / CProjectileWeapon::GetTickTime();
      }
    }
  }
  return skDefaultSpeed;
}

CVector3f CProjectileInfoMP1::PredictInterceptPos(const CStateManager& mgr, const CVector3f& gunPos,
                                                  const CVector3f& aimPos, const CPlayerMP1& player,
                                                  bool gravity, float dt) {
  return PredictInterceptPos(mgr, GetInitialSpeed(), gunPos, aimPos, player, gravity, dt);
}

CVector3f CProjectileInfoMP1::PredictInterceptPos(const CStateManager& mgr, float speed,
                                                  const CVector3f& gunPos, const CVector3f& aimPos,
                                                  const CPlayerMP1& player, bool gravity, float dt) {
  const CPlayerMP1::EPlayerOrbitState orbitState = player.GetOrbitState();
  CVector3f result = CVector3f::skZeroVector;
  const CVector3f velocity = player.GetDampedClampedVelocityWR(mgr, dt);
  const CVector3f acceleration(0.f, player.GetGravity(), 0.f);
  bool found = false;
  switch (orbitState) {
  case CPlayerMP1::kOS_OrbitObject:
  case CPlayerMP1::kOS_OrbitPoint:
  case CPlayerMP1::kOS_OrbitCarcass:
  case CPlayerMP1::kOS_ForcedOrbitObject:
  case CPlayerMP1::kOS_Grapple:
    if (gravity && player.GetPlayerMovementState() == NPlayer::kMS_ApplyJump) {
      found = CSteeringBehaviorsMP1::ProjectOrbitalIntersection(
          gunPos, speed, aimPos, velocity, acceleration, player.GetOrbitPoint(), result, dt);
    } else {
      found = CSteeringBehaviorsMP1::ProjectOrbitalIntersection(
          gunPos, speed, aimPos,
          velocity.IsNormalizable() ? player.GetAverageSpeed() * velocity.AsNormalized() : velocity,
          player.GetOrbitPoint(), result, dt);
    }
    break;
  case CPlayerMP1::kOS_NoOrbit:
    if (gravity && player.GetPlayerMovementState() == NPlayer::kMS_ApplyJump) {
      found = CSteeringBehaviorsMP1::ProjectLinearIntersection(gunPos, speed, aimPos, velocity,
                                                               acceleration, result);
    } else {
      found = CSteeringBehaviorsMP1::ProjectLinearIntersection(gunPos, speed, aimPos, velocity, result);
    }
    break;
  default:
    break;
  }
  if (!found) {
    result = aimPos + velocity * skProjectileLeadTime;
  }
  return result;
}

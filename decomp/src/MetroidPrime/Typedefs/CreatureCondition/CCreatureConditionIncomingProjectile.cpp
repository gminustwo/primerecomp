#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionIncomingProjectile.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CLine.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "Simd.hpp"
#include "rstl/algorithm.hpp"

// Name is a guess: how the game inlines it here, without the steps that make it exact.
static inline float EstimateReciprocal(float v) {
  return vget_lane_f32(vrecpe_f32(vset_lane_f32(v, vdup_n_f32(1.f), 0)), 0);
}

CCreatureConditionIncomingProjectile::CCreatureConditionIncomingProjectile(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionIncomingProjectile::~CCreatureConditionIncomingProjectile() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionIncomingProjectile, 0xbda26328)
TYPEDEF_CLASS_BUILDS(CreatureConditionIncomingProjectile, CreatureCondition)

void CCreatureConditionIncomingProjectile::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionIncomingProjectile::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                  const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  const IProjectileGOC* projectile = NEntityUtils::GetProjectileGOC(mgr, *target->GetEntityGOC());
  if (!projectile || projectile->IsWaitingForEndOfFlightEffect()) {
    return false;
  }
  const CDamageInfo* damage = projectile->GetDamageInfo();
  if (!damage) {
    return false;
  }
  const CDataEnumValue& weaponType = damage->GetWeaponType();
  if (GetData().mUseOnlyWeaponTypes) {
    if (!GetData().mOnlyWeaponTypeSet.IsBitSet(weaponType) &&
        rstl::find(GetData().mOnlyWeaponTypes.begin(), GetData().mOnlyWeaponTypes.end(), weaponType) ==
            GetData().mOnlyWeaponTypes.end()) {
      return false;
    }
  } else if (GetData().mIgnoredWeaponTypeSet.IsBitSet(weaponType) &&
             rstl::find(GetData().mIgnoredWeaponTypes.begin(), GetData().mIgnoredWeaponTypes.end(), weaponType) !=
                 GetData().mIgnoredWeaponTypes.end()) {
    return false;
  }
  const CPhysicsObject* object = projectile->GetPhysicsGOC()->GetPhysicsObject(mgr);
  if (!object) {
    return false;
  }
  const CPhysicsState& state = object->GetState();
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  CVector3f velocity = state.GetVelocity();
  if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
    velocity = state.GetPreviousVelocity();
  }
  if (close_enough(CVector2f(velocity.GetX(), velocity.GetZ()), svector2_Identity, 0.0001f) &&
      world.GetScaledTimeStep() > 0.f) {
    velocity =
        (state.GetTranslation() - state.GetPreviousTranslation()) * EstimateReciprocal(world.GetScaledTimeStep());
  }
  const CVector3f movement = velocity;
  const CVector3f position = projectile->EntityGOC()->Placement().mTranslation;
  const CVector3f center = NEntityUtils::CalculateAimTargetPosition(mgr, evaluator.GetEntityGOC(), -1, 0.f);
  const CVector3f offset = center - position;
  const bool atRest = close_enough(movement, CVector3f::skZeroVector, 0.0001f);
  const float distanceSquared = offset.MagSquared();
  if (atRest) {
    return distanceSquared <= GetData().mMaxDistanceAtRest * GetData().mMaxDistanceAtRest;
  }
  if (FastSqrtF(distanceSquared / movement.MagSquared()) > GetData().mMaxTime) {
    return false;
  }
  const rstl::ncrc_ptr< CCollidableObject > shape = state.GetCollisionObject();
  if (!shape || CVector3f::Dot(offset, movement) <= 0.f) {
    return false;
  }
  const CAABox bounds = object->GetTransformedCollisionBounds();
  const float size = CMath::FastMax(bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ(),
                                    bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX());
  const float radius =
      NActorTargeting::GetEntityRadius(mgr, evaluator.GetEntityGOC()) + size * 0.5f + GetData().mExtraRadius;
  const CLine path(position, CUnitVector3f(movement));
  return !((path.GetClosestPoint(center) - center).MagSquared() > radius * radius);
}

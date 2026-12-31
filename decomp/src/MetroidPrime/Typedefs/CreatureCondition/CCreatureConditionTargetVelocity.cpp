#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionTargetVelocity.hpp"

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NProjectile.hpp"

enum { kTV_Approaching, kTV_Retreating }; // the names are guesses

// Within so many degrees; standing still doesn't count. The name is a guess.
static bool IsMovingAlong(float maxAngle, const CVector3f& direction, const CVector3f& velocity) {
  if (close_enough(direction.AsNormalizedOrZero(), CVector3f::skZeroVector, 0.0001f) ||
      close_enough(velocity.AsNormalizedOrZero(), CVector3f::skZeroVector, 0.0001f)) {
    return false;
  }
  return CVector3f::IsAngleBetweenLessThan(direction, velocity, CRelAngle::FromDegrees(maxAngle));
}

CCreatureConditionTargetVelocity::CCreatureConditionTargetVelocity(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionTargetVelocity::~CCreatureConditionTargetVelocity() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionTargetVelocity, 0x974d5d66)
TYPEDEF_CLASS_BUILDS(CreatureConditionTargetVelocity, CreatureCondition)

void CCreatureConditionTargetVelocity::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionTargetVelocity::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                              const CUseConditionTarget* target) const {
  switch (int(GetData().mCreatureCondition_TargetVelocityQuery)) {
  case kTV_Approaching:
    return IsApproachingCreature(mgr, evaluator, target);
  case kTV_Retreating:
    return IsRetreatingFromCreature(mgr, evaluator, target);
  default:
    return false;
  }
}

bool CCreatureConditionTargetVelocity::IsApproachingCreature(const CStateManager& mgr,
                                                             const IConditionEvaluator& evaluator,
                                                             const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  const CVector3f offset =
      (&evaluator.GetEntityGOC())->Placement().mTranslation - target->GetEntityGOC()->Placement().mTranslation;
  return IsMovingAlong(GetData().mMaxAngle, offset, NProjectile::GetTargetVelocity(mgr, *target->GetEntityGOC()));
}

bool CCreatureConditionTargetVelocity::IsRetreatingFromCreature(const CStateManager& mgr,
                                                                const IConditionEvaluator& evaluator,
                                                                const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  const CVector3f offset =
      target->GetEntityGOC()->Placement().mTranslation - (&evaluator.GetEntityGOC())->Placement().mTranslation;
  return IsMovingAlong(GetData().mMaxAngle, offset, NProjectile::GetTargetVelocity(mgr, *target->GetEntityGOC()));
}

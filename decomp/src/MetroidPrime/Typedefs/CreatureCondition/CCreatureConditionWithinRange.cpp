#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionWithinRange.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"

CCreatureConditionWithinRange::CCreatureConditionWithinRange(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionWithinRange::~CCreatureConditionWithinRange() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionWithinRange, 0x73745802)
TYPEDEF_CLASS_BUILDS(CreatureConditionWithinRange, CreatureCondition)

void CCreatureConditionWithinRange::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionWithinRange::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                           const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  CVector3f position = target->GetTransform().GetTranslation();
  if (GetData().mPredictPlayer && target->GetEntityGOC()->IsPlayer()) {
    position = NPlayerUtils::PredictPlayerPosition(mgr, *target->GetEntityGOC(), GetData().mPredictionTime);
  }
  const CVector3f offset = position - evaluator.GetTransform().GetTranslation();
  const float distanceSquared =
      GetData().mIgnoreHeight ? offset.GetX() * offset.GetX() + offset.GetZ() * offset.GetZ() : offset.MagSquared();
  const float targetRadius = NActorTargeting::GetEntityRadius(mgr, *target->GetEntityGOC());
  const float maxRange = targetRadius + GetData().mMaxRange;
  if (distanceSquared > maxRange * maxRange) {
    return false;
  }
  if (GetData().mMinRange > 0.f) {
    const float minRange = targetRadius + GetData().mMinRange;
    if (distanceSquared < minRange * minRange) {
      return false;
    }
  }
  return true;
}

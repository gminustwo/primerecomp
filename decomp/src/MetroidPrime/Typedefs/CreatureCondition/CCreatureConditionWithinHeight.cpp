#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionWithinHeight.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionWithinHeight::CCreatureConditionWithinHeight(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionWithinHeight::~CCreatureConditionWithinHeight() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionWithinHeight, 0xf7107974)
TYPEDEF_CLASS_BUILDS(CreatureConditionWithinHeight, CreatureCondition)

void CCreatureConditionWithinHeight::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionWithinHeight::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                            const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  const float height = target->GetTransform().Get(1, 3) - evaluator.GetTransform().Get(1, 3);
  if (height >= 0.f && GetData().mCheckAbove) {
    return height >= GetData().mMinAbove && height <= GetData().mMaxAbove;
  }
  if (height <= 0.f && GetData().mCheckBelow) {
    const float depth = __builtin_fabsf(height);
    return depth >= GetData().mMinBelow && depth <= GetData().mMaxBelow;
  }
  return false;
}

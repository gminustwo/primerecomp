#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionHealth.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"

CCreatureConditionHealth::CCreatureConditionHealth(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionHealth::~CCreatureConditionHealth() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionHealth, 0xd57c1798)
TYPEDEF_CLASS_BUILDS(CreatureConditionHealth, CreatureCondition)

void CCreatureConditionHealth::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionHealth::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                      const CUseConditionTarget* target) const {
  const CTakeDamageGOC* takeDamage;
  if (GetData().mCreatureCondition_Participant == NCreatureCondition::kP_Self) {
    takeDamage = NDamageUtil::GetTakeDamage(mgr, evaluator.GetEntityGOC());
  } else {
    if (!target) {
      return false;
    }
    takeDamage = NDamageUtil::GetTakeDamage(mgr, *target->GetEntityGOC());
  }
  if (!takeDamage) {
    return false;
  }
  const int health = takeDamage->GetRemainingHP(mgr);
  const int maxHealth = takeDamage->GetMaxHP(mgr);
  float value = health;
  if (GetData().mIsFraction) {
    value = maxHealth < 1 ? 1.f : value / float(maxHealth);
  }
  return NCreatureCondition::Compare(GetData().mCreatureCondition_ComparisonType, value, GetData().mValue);
}

#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionHealthDamagePreventedByArmor.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureArmorGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"

CCreatureConditionHealthDamagePreventedByArmor::CCreatureConditionHealthDamagePreventedByArmor(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionHealthDamagePreventedByArmor::~CCreatureConditionHealthDamagePreventedByArmor() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionHealthDamagePreventedByArmor, 0xfb1b9078)
TYPEDEF_CLASS_BUILDS(CreatureConditionHealthDamagePreventedByArmor, CreatureCondition)

void CCreatureConditionHealthDamagePreventedByArmor::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionHealthDamagePreventedByArmor::Passes(const CStateManager& mgr,
                                                            const IConditionEvaluator& evaluator,
                                                            const CUseConditionTarget* target) const {
  float value = 0.f;
  if (const CCreatureArmorGOC* armor = FindComponent< CCreatureArmorGOC >(mgr, evaluator.GetEntityGOC(), 0x1f969d66)) {
    value = armor->GetHealthDamagePrevented();
  }
  float maxHealth = 0.f;
  if (const CTakeDamageGOC* takeDamage = NDamageUtil::GetTakeDamage(mgr, evaluator.GetEntityGOC())) {
    maxHealth = takeDamage->GetMaxHP(mgr);
  }
  if (GetData().mIsFraction) {
    value = __builtin_fabsf(maxHealth) < 0.00001f ? 0.f : value / maxHealth;
  }
  return NCreatureCondition::Compare(GetData().mCreatureCondition_ComparisonType, value, GetData().mValue);
}

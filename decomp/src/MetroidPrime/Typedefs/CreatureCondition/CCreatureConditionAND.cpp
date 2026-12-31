#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionAND.hpp"

CCreatureConditionAND::CCreatureConditionAND(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : GetData().mConditions) {
    mConditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
}

CCreatureConditionAND::~CCreatureConditionAND() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionAND, 0xda097ca1)
TYPEDEF_CLASS_BUILDS(CreatureConditionAND, CreatureCondition)

void CCreatureConditionAND::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  for (int i = 0; i < mConditions.size(); ++i) {
    if (mConditions[i].get()) {
      mConditions[i]->Initialize(mgr, entity);
    }
  }
}

bool CCreatureConditionAND::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                   const CUseConditionTarget* target) const {
  for (int i = 0; i < mConditions.size(); ++i) {
    if (mConditions[i].get() && !mConditions[i]->Passes(mgr, evaluator, target)) {
      return false;
    }
  }
  return !mConditions.empty();
}

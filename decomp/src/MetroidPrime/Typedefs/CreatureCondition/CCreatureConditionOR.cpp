#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionOR.hpp"

CCreatureConditionOR::CCreatureConditionOR(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : GetData().mConditions) {
    mConditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
}

CCreatureConditionOR::~CCreatureConditionOR() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionOR, 0x9c71bb96)
TYPEDEF_CLASS_BUILDS(CreatureConditionOR, CreatureCondition)

void CCreatureConditionOR::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  for (int i = 0; i < mConditions.size(); ++i) {
    if (mConditions[i].get()) {
      mConditions[i]->Initialize(mgr, entity);
    }
  }
}

bool CCreatureConditionOR::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                  const CUseConditionTarget* target) const {
  for (int i = 0; i < mConditions.size(); ++i) {
    if (mConditions[i].get() && mConditions[i]->Passes(mgr, evaluator, target)) {
      return true;
    }
  }
  return false;
}

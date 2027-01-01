#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionNOT.hpp"

CCreatureConditionNOT::CCreatureConditionNOT(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties)
, mCondition(ICreatureCondition::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICreatureCondition >& >(GetData().mCondition))) {}

CCreatureConditionNOT::~CCreatureConditionNOT() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionNOT, 0x19e71fda)
TYPEDEF_CLASS_BUILDS(CreatureConditionNOT, CreatureCondition)

void CCreatureConditionNOT::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  if (mCondition.get()) {
    mCondition->Initialize(mgr, entity);
  }
}

bool CCreatureConditionNOT::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                   const CUseConditionTarget* target) const {
  return !mCondition.get() || !mCondition->Passes(mgr, evaluator, target);
}

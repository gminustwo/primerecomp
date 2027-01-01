#include "MetroidPrime/NScriptCondition.hpp"

void NScriptCondition::InitializeConditionList(CStateManager& mgr, CEntityGOC& entity,
                                               rstl::vector< rstl::auto_ptr< IScriptCondition > >& conditions) {
  for (rstl::auto_ptr< IScriptCondition >& condition : conditions) {
    if (condition.get()) {
      condition->Initialize(mgr, entity);
    }
  }
}

// Whether all of them pass.
bool NScriptCondition::EvaluateConditionList(const CStateManager& mgr, const CEntityGOC& entity,
                                             const CEntityGOC* other,
                                             const rstl::vector< rstl::auto_ptr< IScriptCondition > >& conditions) {
  for (const rstl::auto_ptr< IScriptCondition >& condition : conditions) {
    if (!condition->Passes(mgr, entity, other)) {
      return false;
    }
  }
  return true;
}

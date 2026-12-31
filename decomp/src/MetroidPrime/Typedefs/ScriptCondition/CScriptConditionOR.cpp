#include "MetroidPrime/Typedefs/ScriptCondition/CScriptConditionOR.hpp"

#include "MetroidPrime/NScriptCondition.hpp"

CScriptConditionOR::CScriptConditionOR(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptCondition(properties) {
  BuildConditions();
}

CScriptConditionOR::~CScriptConditionOR() {}

TYPEDEF_CLASS_SOURCE(ScriptConditionOR, 0xbda5ef31)
TYPEDEF_CLASS_BUILDS(ScriptConditionOR, ScriptCondition)

void CScriptConditionOR::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  NScriptCondition::InitializeConditionList(mgr, entity, mConditions);
}

bool CScriptConditionOR::Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const {
  for (const rstl::auto_ptr< IScriptCondition >& condition : mConditions) {
    if (condition.get() && condition->Passes(mgr, entity, other)) {
      return true;
    }
  }
  return false;
}

void CScriptConditionOR::BuildConditions() {
  mConditions.clear();
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrIScriptCondition >& condition : GetData().mConditions) {
    mConditions.push_back(IScriptCondition::BuildFromScriptData(condition));
  }
}

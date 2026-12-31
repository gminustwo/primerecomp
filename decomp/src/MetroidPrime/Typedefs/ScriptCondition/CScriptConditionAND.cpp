#include "MetroidPrime/Typedefs/ScriptCondition/CScriptConditionAND.hpp"

#include "MetroidPrime/NScriptCondition.hpp"

CScriptConditionAND::CScriptConditionAND(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptCondition(properties) {
  BuildConditions();
}

CScriptConditionAND::~CScriptConditionAND() {}

TYPEDEF_CLASS_SOURCE(ScriptConditionAND, 0xf8e103c7)
TYPEDEF_CLASS_BUILDS(ScriptConditionAND, ScriptCondition)

void CScriptConditionAND::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  NScriptCondition::InitializeConditionList(mgr, entity, mConditions);
}

bool CScriptConditionAND::Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const {
  if (mConditions.empty()) {
    return false;
  }
  for (const rstl::auto_ptr< IScriptCondition >& condition : mConditions) {
    if (!condition.get() || !condition->Passes(mgr, entity, other)) {
      return false;
    }
  }
  return true;
}

void CScriptConditionAND::BuildConditions() {
  mConditions.clear();
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrIScriptCondition >& condition : GetData().mConditions) {
    mConditions.push_back(IScriptCondition::BuildFromScriptData(condition));
  }
}

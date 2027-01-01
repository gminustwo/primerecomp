#include "MetroidPrime/Typedefs/ScriptCondition/CScriptConditionNOT.hpp"

CScriptConditionNOT::CScriptConditionNOT(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptCondition(properties)
, mCondition(IScriptCondition::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrIScriptCondition >& >(GetData().mCondition))) {}

CScriptConditionNOT::~CScriptConditionNOT() {}

TYPEDEF_CLASS_SOURCE(ScriptConditionNOT, 0xd7f69652)
TYPEDEF_CLASS_BUILDS(ScriptConditionNOT, ScriptCondition)

void CScriptConditionNOT::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  if (mCondition.get()) {
    mCondition->Initialize(mgr, entity);
  }
}

bool CScriptConditionNOT::Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const {
  return mCondition.get() && !mCondition->Passes(mgr, entity, other);
}

#include "MetroidPrime/Typedefs/ScriptCondition/CScriptConditionRelativeToOther.hpp"

CScriptConditionRelativeToOther::CScriptConditionRelativeToOther(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptCondition(properties)
, mCondition(IScriptCondition::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrIScriptCondition >& >(GetData().mCondition))) {}

CScriptConditionRelativeToOther::~CScriptConditionRelativeToOther() {}

TYPEDEF_CLASS_SOURCE(ScriptConditionRelativeToOther, 0x920222e7)
TYPEDEF_CLASS_BUILDS(ScriptConditionRelativeToOther, ScriptCondition)

void CScriptConditionRelativeToOther::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  if (mCondition.get()) {
    mCondition->Initialize(mgr, entity);
  }
}

bool CScriptConditionRelativeToOther::Passes(const CStateManager& mgr, const CEntityGOC& entity,
                                             const CEntityGOC* other) const {
  if (!other || !mCondition.get()) {
    return false;
  }
  return mCondition->Passes(mgr, *other, &entity);
}

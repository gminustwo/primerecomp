#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionRelativeToOther.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"
#include "rstl/auto_ptr.hpp"

// The condition the other way around: the other entity asks about this one.
class CScriptConditionRelativeToOther : public IScriptCondition {
public:
  CScriptConditionRelativeToOther(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptConditionRelativeToOther() override;

  TYPEDEF_CLASS(ScriptConditionRelativeToOther);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const override;

private:
  const SLdrScriptConditionRelativeToOther& GetData() const {
    return static_cast< const SLdrScriptConditionRelativeToOther& >(*mProperties);
  }

  rstl::auto_ptr< IScriptCondition > mCondition;
};
CHECK_SIZEOF(CScriptConditionRelativeToOther, 0x28);

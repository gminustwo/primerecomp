#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionWithinRange.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"

class CScriptConditionWithinRange : public IScriptCondition {
public:
  CScriptConditionWithinRange(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptConditionWithinRange() override;

  TYPEDEF_CLASS(ScriptConditionWithinRange);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const override;

private:
  const SLdrScriptConditionWithinRange& GetData() const {
    return static_cast< const SLdrScriptConditionWithinRange& >(*mProperties);
  }
};
CHECK_SIZEOF(CScriptConditionWithinRange, 0x18);

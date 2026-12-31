#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionHealth.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"

class CScriptConditionHealth : public IScriptCondition {
public:
  CScriptConditionHealth(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptConditionHealth() override;

  TYPEDEF_CLASS(ScriptConditionHealth);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const override;

private:
  const SLdrScriptConditionHealth& GetData() const {
    return static_cast< const SLdrScriptConditionHealth& >(*mProperties);
  }
};
CHECK_SIZEOF(CScriptConditionHealth, 0x18);

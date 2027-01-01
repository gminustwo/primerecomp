#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionLineOfSight.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"

class CScriptConditionLineOfSight : public IScriptCondition {
public:
  CScriptConditionLineOfSight(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptConditionLineOfSight() override;

  TYPEDEF_CLASS(ScriptConditionLineOfSight);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const override;

private:
  const SLdrScriptConditionLineOfSight& GetData() const {
    return static_cast< const SLdrScriptConditionLineOfSight& >(*mProperties);
  }
};
CHECK_SIZEOF(CScriptConditionLineOfSight, 0x18);

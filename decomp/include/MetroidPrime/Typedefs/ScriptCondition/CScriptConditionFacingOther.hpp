#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionFacingOther.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"

class CScriptConditionFacingOther : public IScriptCondition {
public:
  CScriptConditionFacingOther(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptConditionFacingOther() override;

  TYPEDEF_CLASS(ScriptConditionFacingOther);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const override;

private:
  const SLdrScriptConditionFacingOther& GetData() const {
    return static_cast< const SLdrScriptConditionFacingOther& >(*mProperties);
  }
};
CHECK_SIZEOF(CScriptConditionFacingOther, 0x18);

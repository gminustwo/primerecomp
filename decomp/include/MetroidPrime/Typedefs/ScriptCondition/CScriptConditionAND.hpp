#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionAND.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// All of them.
class CScriptConditionAND : public IScriptCondition {
public:
  CScriptConditionAND(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptConditionAND() override;

  TYPEDEF_CLASS(ScriptConditionAND);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const override;

private:
  const SLdrScriptConditionAND& GetData() const { return static_cast< const SLdrScriptConditionAND& >(*mProperties); }

  void BuildConditions();

  rstl::vector< rstl::auto_ptr< IScriptCondition > > mConditions;
};
CHECK_SIZEOF(CScriptConditionAND, 0x28);

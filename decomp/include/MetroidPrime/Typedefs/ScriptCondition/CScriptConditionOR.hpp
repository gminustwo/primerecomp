#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionOR.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// Any of them.
class CScriptConditionOR : public IScriptCondition {
public:
  CScriptConditionOR(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptConditionOR() override;

  TYPEDEF_CLASS(ScriptConditionOR);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const override;

private:
  const SLdrScriptConditionOR& GetData() const { return static_cast< const SLdrScriptConditionOR& >(*mProperties); }

  void BuildConditions();

  rstl::vector< rstl::auto_ptr< IScriptCondition > > mConditions;
};
CHECK_SIZEOF(CScriptConditionOR, 0x28);

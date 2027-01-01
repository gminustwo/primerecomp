#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionNOT.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"
#include "rstl/auto_ptr.hpp"

class CScriptConditionNOT : public IScriptCondition {
public:
  CScriptConditionNOT(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptConditionNOT() override;

  TYPEDEF_CLASS(ScriptConditionNOT);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const override;

private:
  const SLdrScriptConditionNOT& GetData() const { return static_cast< const SLdrScriptConditionNOT& >(*mProperties); }

  rstl::auto_ptr< IScriptCondition > mCondition;
};
CHECK_SIZEOF(CScriptConditionNOT, 0x28);

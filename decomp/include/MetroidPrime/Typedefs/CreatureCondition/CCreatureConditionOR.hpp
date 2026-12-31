#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionOR.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// Any of them.
class CCreatureConditionOR : public ICreatureCondition {
public:
  CCreatureConditionOR(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionOR() override;

  TYPEDEF_CLASS(CreatureConditionOR);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionOR& GetData() const { return static_cast< const SLdrCreatureConditionOR& >(*mProperties); }

  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mConditions;
};
CHECK_SIZEOF(CCreatureConditionOR, 0x28);

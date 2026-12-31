#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionAND.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// All of them.
class CCreatureConditionAND : public ICreatureCondition {
public:
  CCreatureConditionAND(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionAND() override;

  TYPEDEF_CLASS(CreatureConditionAND);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionAND& GetData() const {
    return static_cast< const SLdrCreatureConditionAND& >(*mProperties);
  }

  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mConditions;
};
CHECK_SIZEOF(CCreatureConditionAND, 0x28);

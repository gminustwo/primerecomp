#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionNOT.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/auto_ptr.hpp"

class CCreatureConditionNOT : public ICreatureCondition {
public:
  CCreatureConditionNOT(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionNOT() override;

  TYPEDEF_CLASS(CreatureConditionNOT);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionNOT& GetData() const {
    return static_cast< const SLdrCreatureConditionNOT& >(*mProperties);
  }

  rstl::auto_ptr< ICreatureCondition > mCondition;
};
CHECK_SIZEOF(CCreatureConditionNOT, 0x28);

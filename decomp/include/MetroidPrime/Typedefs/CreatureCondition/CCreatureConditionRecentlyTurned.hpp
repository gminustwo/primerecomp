#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlyTurned.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// Between so and so many degrees.
class CCreatureConditionRecentlyTurned : public ICreatureCondition {
public:
  CCreatureConditionRecentlyTurned(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionRecentlyTurned() override;

  TYPEDEF_CLASS(CreatureConditionRecentlyTurned);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionRecentlyTurned& GetData() const {
    return static_cast< const SLdrCreatureConditionRecentlyTurned& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionRecentlyTurned, 0x18);

#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlyDamaged.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionRecentlyDamaged : public ICreatureCondition {
public:
  CCreatureConditionRecentlyDamaged(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionRecentlyDamaged() override;

  TYPEDEF_CLASS(CreatureConditionRecentlyDamaged);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionRecentlyDamaged& GetData() const {
    return static_cast< const SLdrCreatureConditionRecentlyDamaged& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionRecentlyDamaged, 0x18);

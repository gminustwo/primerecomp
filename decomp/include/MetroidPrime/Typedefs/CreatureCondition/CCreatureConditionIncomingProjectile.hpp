#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionIncomingProjectile.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// The target is a projectile that will come close soon.
class CCreatureConditionIncomingProjectile : public ICreatureCondition {
public:
  CCreatureConditionIncomingProjectile(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionIncomingProjectile() override;

  TYPEDEF_CLASS(CreatureConditionIncomingProjectile);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionIncomingProjectile& GetData() const {
    return static_cast< const SLdrCreatureConditionIncomingProjectile& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionIncomingProjectile, 0x18);

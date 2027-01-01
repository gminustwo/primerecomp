#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionNearbyActors.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// Enough of them around the creature, or around its target, pass conditions of their own.
class CCreatureConditionNearbyActors : public ICreatureCondition {
public:
  CCreatureConditionNearbyActors(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionNearbyActors() override;

  TYPEDEF_CLASS(CreatureConditionNearbyActors);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionNearbyActors& GetData() const {
    return static_cast< const SLdrCreatureConditionNearbyActors& >(*mProperties);
  }

  bool ShouldIncludeActor(const CStateManager& mgr, const IConditionEvaluator& evaluator, const CEntityGOC& entity) const;

  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mConditions;
  ushort mTypes;
};
CHECK_SIZEOF(CCreatureConditionNearbyActors, 0x30);

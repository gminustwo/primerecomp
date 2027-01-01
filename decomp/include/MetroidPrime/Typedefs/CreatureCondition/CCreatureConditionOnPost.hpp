#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionOnPost.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// At the post it has taken, if that is of the right kind.
class CCreatureConditionOnPost : public ICreatureCondition {
public:
  CCreatureConditionOnPost(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionOnPost() override;

  TYPEDEF_CLASS(CreatureConditionOnPost);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionOnPost& GetData() const {
    return static_cast< const SLdrCreatureConditionOnPost& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionOnPost, 0x18);

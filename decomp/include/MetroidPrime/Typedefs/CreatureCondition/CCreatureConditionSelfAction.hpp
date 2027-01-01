#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionSelfAction.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// During this kind of animation.
class CCreatureDeployActionBehaviorGOC;

class CCreatureConditionSelfAction : public ICreatureCondition {
public:
  CCreatureConditionSelfAction(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionSelfAction() override;

  TYPEDEF_CLASS(CreatureConditionSelfAction);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionSelfAction& GetData() const {
    return static_cast< const SLdrCreatureConditionSelfAction& >(*mProperties);
  }

  bool CacheRequiredComponents(const CStateManager& mgr, const CEntityGOC& entity);
  const CCreatureDeployActionBehaviorGOC* GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const;

  TUniqueId mActionsId;
};
CHECK_SIZEOF(CCreatureConditionSelfAction, 0x20);

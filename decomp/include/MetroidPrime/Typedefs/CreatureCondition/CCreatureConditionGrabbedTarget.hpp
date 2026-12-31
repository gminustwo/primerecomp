#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionGrabbedTarget.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureGrabTargetGOC;

class CCreatureConditionGrabbedTarget : public ICreatureCondition {
public:
  CCreatureConditionGrabbedTarget(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionGrabbedTarget() override;

  TYPEDEF_CLASS(CreatureConditionGrabbedTarget);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  bool CacheRequiredComponents(const CStateManager& mgr, const CEntityGOC& entity);
  const CCreatureGrabTargetGOC* GetGrabTargetGOC(const CStateManager& mgr) const;

  TUniqueId mGrabTargetId;
};
CHECK_SIZEOF(CCreatureConditionGrabbedTarget, 0x20);

#pragma once

#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CEntityGOC;
class CStateManager;
class CUseConditionTarget;
class IConditionEvaluator;

// What must be true of a creature, and mostly of its target, for it to do something.
class ICreatureCondition : public ITypedefInterface {
public:
  ICreatureCondition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICreatureCondition() override;

  TYPEDEF_INTERFACE(CreatureCondition);

  virtual void Initialize(CStateManager& mgr, CEntityGOC& entity) = 0;
  virtual bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                      const CUseConditionTarget* target) const = 0;
};
CHECK_SIZEOF(ICreatureCondition, 0x18);

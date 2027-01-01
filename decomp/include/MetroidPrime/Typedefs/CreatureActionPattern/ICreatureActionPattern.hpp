#pragma once

#include "MetroidPrime/ScriptLoader/SLdrICreatureActionPattern.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"

class CStateManager;
class CUseConditionTarget;
class IConditionEvaluator;

// Several actions one after another, as one.
class ICreatureActionPattern : public ICreatureAction {
public:
  ICreatureActionPattern(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICreatureActionPattern() override;

  TYPEDEF_INTERFACE(CreatureActionPattern);

  virtual rstl::ncrc_ptr< ICreatureAction > GetCurrentAction() const = 0; // null when there is none
  virtual rstl::ncrc_ptr< ICreatureAction > CurrentAction() = 0;
  virtual const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& GetActions() const = 0;
  virtual void OnStartedActionInPattern(CStateManager& mgr) = 0;
  virtual void OnEndedUsedActionInPattern(CStateManager& mgr) = 0;
  virtual void OnEndedActionInPattern(CStateManager& mgr) = 0;
  virtual void TrySelectActionInPattern(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                        const CUseConditionTarget& target) = 0;
  virtual void AdvanceToNextAction(CStateManager& mgr) = 0;
  virtual bool IsPatternOver() const = 0;
  static const ICreatureActionPattern* CastToConstPtr(const ICreatureAction* action);
};
CHECK_SIZEOF(ICreatureActionPattern, 0x18);

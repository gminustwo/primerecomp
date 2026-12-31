#pragma once

#include "MetroidPrime/ScriptLoader/SLdrICreatureActionSelector.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

class CStateManager;
class CUseConditionTarget;
class ICreatureAction;
class IConditionEvaluator;

// Picks one of several actions. Bit i of the candidates tells whether action i may be picked.
class ICreatureActionSelector : public ITypedefInterface {
public:
  ICreatureActionSelector(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICreatureActionSelector() override;

  TYPEDEF_INTERFACE(CreatureActionSelector);

  enum EConditionSet { kCS_Select, kCS_Use }; // the names are guesses: which conditions of the action count

  // Null when there is none.
  virtual ICreatureAction* TrySelectAction(CStateManager& mgr,
                                           const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
                                           uint candidates, const IConditionEvaluator& evaluator,
                                           const CUseConditionTarget& target) const = 0;
  virtual ICreatureAction* TrySelectUsableAction(CStateManager& mgr,
                                                 const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
                                                 uint candidates, const IConditionEvaluator& evaluator,
                                                 const CUseConditionTarget& target) const = 0;
  virtual void Reset() = 0;
  virtual void Update(float dt) = 0;
  virtual void OnStartedAction() = 0;
  virtual void OnEndedUsedAction() = 0;
};
CHECK_SIZEOF(ICreatureActionSelector, 0x18);

#pragma once

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CEntityGOC;
class CStateManager;
class CUseConditionTarget;
class IConditionEvaluator;
class ICreatureActionSelector;
struct SLdrCommonActionData;

// Something a creature can decide to do.
class ICreatureAction : public ITypedefInterface {
public:
  ICreatureAction(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICreatureAction() override;

  TYPEDEF_INTERFACE(CreatureAction);

  virtual bool InitializeAction(CStateManager& mgr, CEntityGOC& entity) = 0;
  virtual bool CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                               const CUseConditionTarget& target) const = 0;
  virtual bool CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                            const CUseConditionTarget& target) const = 0;
  virtual bool CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                               const CUseConditionTarget& target) const = 0;
  virtual int GetActionAnimSet() const = 0;
  virtual ETypedefInterfaceType GetType() const;
  virtual ELdrActionAnimationChannel GetAnimationChannel() const = 0;
  virtual bool IsActionOver() const = 0;
  virtual void Update(CStateManager& mgr, float dt) = 0;
  virtual void Reset() = 0;
  virtual void SetActionEnabled(bool enabled) = 0;
  virtual bool IsActionEnabled() const = 0;
  // Null when there is none.
  virtual ICreatureAction* TrySelectFollowUpAction(CStateManager& mgr, uint candidates,
                                                   const IConditionEvaluator& evaluator,
                                                   const CUseConditionTarget& target) const = 0;
  virtual ICreatureActionSelector* FollowUpActionSelector() = 0;
  virtual void OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                 const CUseConditionTarget& target) = 0;
  virtual void OnStartedAction(const CStateManager& mgr) = 0;
  virtual void OnEndedUsedAction(const CStateManager& mgr) = 0;
  virtual void OnEndedAction(const CStateManager& mgr) = 0;
  virtual float GetTimeSinceAttemptedAction() const = 0;
  virtual float GetTimeSinceStartedAction() const = 0;
  virtual float GetTimeSinceEndedUsedAction() const = 0;
  virtual float GetIdealDistance() const = 0;
  virtual int GetPriority() const = 0;
  virtual const SLdrCommonActionData& GetCommonActionData() const = 0;
};
CHECK_SIZEOF(ICreatureAction, 0x18);

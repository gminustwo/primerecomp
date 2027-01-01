#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CActionCommon.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureSecondaryAnimationGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionExternalFSM.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

class CFSMController;
class CFSMControllerGOC;

// Runs a state machine of its own.
class CCreatureActionExternalFSM : public ICreatureAction {
public:
  CCreatureActionExternalFSM(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionExternalFSM() override;

  TYPEDEF_CLASS(CreatureActionExternalFSM);

  bool InitializeAction(CStateManager& mgr, CEntityGOC& entity) override;
  bool CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const override;
  bool CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                    const CUseConditionTarget& target) const override;
  bool CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const override;
  int GetActionAnimSet() const override;
  ELdrActionAnimationChannel GetAnimationChannel() const override;
  bool IsActionOver() const override;
  void Update(CStateManager& mgr, float dt) override;
  void Reset() override;
  void SetActionEnabled(bool enabled) override;
  bool IsActionEnabled() const override;
  ICreatureAction* TrySelectFollowUpAction(CStateManager& mgr, uint candidates, const IConditionEvaluator& evaluator,
                                           const CUseConditionTarget& target) const override;
  ICreatureActionSelector* FollowUpActionSelector() override;
  void OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                         const CUseConditionTarget& target) override;
  void OnStartedAction(const CStateManager& mgr) override;
  void OnEndedUsedAction(const CStateManager& mgr) override;
  void OnEndedAction(const CStateManager& mgr) override;
  float GetTimeSinceAttemptedAction() const override;
  float GetTimeSinceStartedAction() const override;
  float GetTimeSinceEndedUsedAction() const override;
  float GetIdealDistance() const override;
  int GetPriority() const override;
  const SLdrCommonActionData& GetCommonActionData() const override;

  static const CCreatureActionExternalFSM* CastToConstPtr(const ICreatureAction* action);
  void ConstructExternalFSMState();
  bool SetupRequiredComponents(const CStateManager& mgr, CEntityGOC& entity); // false when one is missing
  void ConnectFSM(CStateManager& mgr);
  // Puts its machine in place of the sub flow of that name that the state machine is in.
  void SetupExternalActionFSM(CStateManager& mgr);
  // What the machine asks: one of its conditions, by its place in the list.
  bool CreatureCondition(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasCreatureCondition(CStateManager& mgr, const CFSMProperties& properties) const;
  CEntityGOC* GetEntityGOC(const CStateManager& mgr) const;
  CFSMControllerGOC* GetFSMControllerGOC(const CStateManager& mgr) const;
  CFSMController& GetFSMController(const CStateManager& mgr) const;
  CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const; // null when there is none

  // The game inlines this; the name is a guess.
  inline void RequestAbort() { mIsOver = true; }
  inline bool IsAbortRequested() const { return mIsOver; }

private:
  const SLdrCreatureActionExternalFSM& GetData() const {
    return static_cast< const SLdrCreatureActionExternalFSM& >(*mProperties);
  }

  // The game inlines these; the names are guesses.
  inline const ICreatureCondition* GetCondition(int index) const {
    return index >= 0 && index < mConditions.size() ? mConditions[index].get() : nullptr;
  }
  inline CAnimationControllerProxy* FindProxy(const CStateManager& mgr) const {
    switch (int(GetAnimationChannel())) {
    case 0:
      if (const CAnimationControllerGOC* primary = CAnimationControllerGOC::CastToConstPtr(
              mgr.GetObjectManager().GetComponentById(mAnimationControllerId))) {
        return primary->GetProxy();
      }
      break;
    case 1:
      if (const CCreatureSecondaryAnimationGOC* secondary = CCreatureSecondaryAnimationGOC::CastToConstPtr(
              mgr.GetObjectManager().GetComponentById(mSecondaryAnimationId))) {
        return secondary->GetProxy();
      }
      break;
    }
    return nullptr;
  }

  TUniqueId mEntityId;
  TUniqueId mFSMControllerId;
  TUniqueId mAnimationControllerId;
  TUniqueId mSecondaryAnimationId;
  rstl::auto_ptr< ICreatureActionSelector > mFollowUpActionSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mFollowUpActions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mConditions;
  CActionCommon mCommon;
  rstl::optional_object< CToken > mToken;
  CFiniteStateMachineInstance mMachine;
  bool mIsOver; // the name is a guess
};
CHECK_SIZEOF(CCreatureActionExternalFSM, 0x308);

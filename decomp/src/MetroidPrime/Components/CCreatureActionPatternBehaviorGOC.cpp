#include "MetroidPrime/Components/CCreatureActionPatternBehaviorGOC.hpp"

#include "MetroidPrime/CCreatureAccess.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionPatternBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/Typedefs/CreatureActionPattern/ICreatureActionPattern.hpp"

COMPONENT_CASTS_SOURCE(CCreatureActionPatternBehaviorGOC, 0xa619d230)

COMPONENT_TYPE_SOURCE(CCreatureActionPatternBehaviorGOC, 0xa619d230)

void CCreatureActionPatternBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xc711c75:
    OnAction_EnableActionPattern(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x414b6ea4:
    OnAction_EnableBehavior(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x83f2ea66:
    OnAction_AdvanceToNextActionInPattern(mgr, msg);
    break;
  case 0x886415cb:
    OnAction_DisableBehavior(mgr, msg);
    break;
  case 0x9e2a3de3:
    OnAction_DisableActionPattern(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xb5b4dbc0:
    OnAction_EndActionPattern(mgr, msg);
    break;
  }
}

void CCreatureActionPatternBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CCreatureActionPatternBehaviorGOC::OnAction_EnableActionPattern(CStateManager& mgr, const CScriptMsg& msg,
                                                                     const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& pattern : mPatterns) {
      if (pattern->GetCommonActionData().mAction == payload.mValue) {
        pattern->SetActionEnabled(true);
      }
    }
  }
}

void CCreatureActionPatternBehaviorGOC::OnAction_DisableActionPattern(CStateManager& mgr, const CScriptMsg& msg,
                                                                      const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& pattern : mPatterns) {
      if (pattern->GetCommonActionData().mAction == payload.mValue) {
        pattern->SetActionEnabled(false);
      }
    }
  }
}

void CCreatureActionPatternBehaviorGOC::OnAction_AdvanceToNextActionInPattern(CStateManager& mgr,
                                                                              const CScriptMsg& msg) {
  if (IsReallyActive()) {
    AdvanceToNextActionInPattern(mgr);
  }
}

void CCreatureActionPatternBehaviorGOC::OnAction_EndActionPattern(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mPattern = nullptr;
    mAction = rstl::ncrc_ptr< ICreatureAction >();
  }
}

void CCreatureActionPatternBehaviorGOC::OnAction_EnableBehavior(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = true;
  }
}

void CCreatureActionPatternBehaviorGOC::OnAction_DisableBehavior(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = false;
    mPattern = nullptr;
    mAction = rstl::ncrc_ptr< ICreatureAction >();
  }
}

CCreatureActionPatternBehaviorGOC::CCreatureActionPatternBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureActionPatternBehaviorGOC::Think)
, mCreatureDeployActionBehaviorId(kInvalidUniqueId)
, mCreatureTargetingId(kInvalidUniqueId)
, mPatternSelector(ICreatureActionSelector::BuildFromScriptData(
      InterfaceOf< SLdrICreatureActionSelector >(Properties< SLdrCreatureActionPatternBehavior >().x30_)))
, mPattern(nullptr)
, mEnabled(Properties< SLdrCreatureActionPatternBehavior >().x44_) {
  const SLdrCreatureActionPatternBehavior& properties = Properties< SLdrCreatureActionPatternBehavior >();
  mPatterns.reserve(properties.x8_.size());
  for (const rstl::rc_ptr< SLdrICreatureActionPattern >& pattern : properties.x8_) {
    rstl::auto_ptr< ICreatureActionPattern > made = ICreatureActionPattern::BuildFromScriptData(pattern);
    mPatterns.push_back(rstl::ncrc_ptr< ICreatureAction >(made.owns() ? made.release() : nullptr));
  }
}

void CCreatureActionPatternBehaviorGOC::Think(CStateManager& mgr, const float dt) {
  for (const rstl::ncrc_ptr< ICreatureAction >& pattern : mPatterns) {
    pattern->Update(mgr, dt);
  }
}

CCreatureActionPatternBehaviorGOC::~CCreatureActionPatternBehaviorGOC() {}

void CCreatureActionPatternBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mCreatureDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  mCreatureTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  if (mCreatureDeployActionBehaviorId == kInvalidUniqueId || mCreatureTargetingId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
}

bool CCreatureActionPatternBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mCreatureDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  mCreatureTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  return mCreatureDeployActionBehaviorId != kInvalidUniqueId && mCreatureTargetingId != kInvalidUniqueId;
}

void CCreatureActionPatternBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureActionPatternBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureActionPatternBehaviorGOC::Reset});
  }
  CCreatureDeployActionBehaviorGOC* const deploy =
      const_cast< CCreatureDeployActionBehaviorGOC* >(GetDeployActionBehavior(mgr));
  deploy->ConnectStartedAction({this, &CCreatureActionPatternBehaviorGOC::HandleStartedAction});
  deploy->ConnectEndedUsedAction({this, &CCreatureActionPatternBehaviorGOC::HandleEndedUsedAction});
  deploy->ConnectEndedAction({this, &CCreatureActionPatternBehaviorGOC::HandleEndedAction});
}

void CCreatureActionPatternBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mPatterns);
}

void CCreatureActionPatternBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureActionPatternBehaviorGOC::AdvanceToNextActionInPattern(CStateManager& mgr) {
  if (mPattern != nullptr) {
    mPattern->AdvanceToNextAction(mgr);
  }
}

void CCreatureActionPatternBehaviorGOC::AdvanceToNextActionInPattern(CStateManager& mgr,
                                                                     const CFSMProperties& properties, const float dt) {
  AdvanceToNextActionInPattern(mgr);
}

void CCreatureActionPatternBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureActionPatternBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ActionPattern_HasActionPattern"), {this, &CCreatureActionPatternBehaviorGOC::HasActionPattern}},
      {FSM_NAME("ActionPattern_IsActionPatternOver"), {this, &CCreatureActionPatternBehaviorGOC::IsActionPatternOver}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("ActionPattern_TrySelectActionPattern"),
       {this, &CCreatureActionPatternBehaviorGOC::TrySelectActionPattern}},
      {FSM_NAME("ActionPattern_TrySelectActionInPattern"),
       {this, &CCreatureActionPatternBehaviorGOC::TrySelectActionInPattern}},
      {FSM_NAME("ActionPattern_AdvanceToNextActionInPattern"),
       {this, &CCreatureActionPatternBehaviorGOC::AdvanceToNextActionInPattern}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureActionPatternBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  for (const rstl::ncrc_ptr< ICreatureAction >& pattern : mPatterns) {
    pattern->Reset();
  }
  mPattern = nullptr;
  mAction = rstl::ncrc_ptr< ICreatureAction >();
}

void CCreatureActionPatternBehaviorGOC::HandleStartedAction(CStateManager& mgr, const ICreatureAction& action) {
  if (mAction.get() == &action && mPattern != nullptr) {
    mPattern->OnStartedActionInPattern(mgr);
  }
}

void CCreatureActionPatternBehaviorGOC::HandleEndedUsedAction(CStateManager& mgr, const ICreatureAction& action) {
  if (mAction.get() == &action && mPattern != nullptr) {
    mPattern->OnEndedUsedActionInPattern(mgr);
  }
}

void CCreatureActionPatternBehaviorGOC::HandleEndedAction(CStateManager& mgr, const ICreatureAction& action) {
  if (mAction.get() == &action && mPattern != nullptr) {
    mPattern->OnEndedActionInPattern(mgr);
    if (mPattern->IsPatternOver()) {
      mPattern->OnEndedUsedAction(mgr);
      mPattern = nullptr;
    }
  }
}

bool CCreatureActionPatternBehaviorGOC::HasActionPattern(CStateManager& mgr, const CFSMProperties& properties) const {
  return mPattern != nullptr;
}

bool CCreatureActionPatternBehaviorGOC::IsActionPatternOver(CStateManager& mgr,
                                                            const CFSMProperties& properties) const {
  return mPattern == nullptr || mPattern->IsPatternOver();
}

void CCreatureActionPatternBehaviorGOC::TrySelectActionPattern(CStateManager& mgr, const CFSMProperties& properties,
                                                               const float dt) {
  ICreatureActionSelector* const selector = mPatternSelector.get();
  if (selector == nullptr || !mEnabled) {
    return;
  }
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    const CCreatureAccess creature(*EntityGOC());
    const CUseConditionTarget useTarget(*target);
    if (ICreatureAction* const action =
            selector->TrySelectUsableAction(mgr, mPatterns, uint(-1), creature, useTarget)) {
      ICreatureActionPattern* const pattern =
          const_cast< ICreatureActionPattern* >(ICreatureActionPattern::CastToConstPtr(action));
      if (mPattern != pattern) {
        mPattern = pattern;
        mAction = rstl::ncrc_ptr< ICreatureAction >();
        mPattern->OnAttemptedAction(mgr, creature, useTarget);
        mPattern->OnStartedAction(mgr);
      }
    }
  }
}

void CCreatureActionPatternBehaviorGOC::TrySelectActionInPattern(CStateManager& mgr, const CFSMProperties& properties,
                                                                 const float dt) {
  if (mPattern == nullptr || !mEnabled) {
    return;
  }
  CCreatureDeployActionBehaviorGOC* const deploy =
      const_cast< CCreatureDeployActionBehaviorGOC* >(GetDeployActionBehavior(mgr));
  if (deploy->IsDeployingAction()) {
    return;
  }
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    mPattern->TrySelectActionInPattern(mgr, CCreatureAccess(*EntityGOC()), CUseConditionTarget(*target));
  }
  rstl::ncrc_ptr< ICreatureAction > action = mPattern->CurrentAction();
  if (action) {
    if (deploy->TrySelectAction(mgr, action) && mAction.get() != action.get()) {
      mAction = action;
    }
  }
}

const CCreatureTargetingGOC* CCreatureActionPatternBehaviorGOC::GetTargetingComponent(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureTargetingId));
}

const CCreatureDeployActionBehaviorGOC*
CCreatureActionPatternBehaviorGOC::GetDeployActionBehavior(const CStateManager& mgr) const {
  return CCreatureDeployActionBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mCreatureDeployActionBehaviorId));
}

COMPONENT_CONSTRUCT(CCreatureActionPatternBehaviorGOC)
COMPONENT_SIZE(CCreatureActionPatternBehaviorGOC)

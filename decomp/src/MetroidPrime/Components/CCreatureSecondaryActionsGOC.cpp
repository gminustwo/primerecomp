#include "MetroidPrime/Components/CCreatureSecondaryActionsGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureSecondaryAnimationGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NAI.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureSecondaryActions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"

static inline rstl::ncrc_ptr< ICreatureAction > Shared(rstl::auto_ptr< ICreatureAction > action) {
  return rstl::ncrc_ptr< ICreatureAction >(action.owns() ? action.release() : nullptr);
}

COMPONENT_CASTS_SOURCE(CCreatureSecondaryActionsGOC, 0xd1bbf0e7)

COMPONENT_TYPE_SOURCE(CCreatureSecondaryActionsGOC, 0xd1bbf0e7)

void CCreatureSecondaryActionsGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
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
  case 0xa1f1b290:
    OnAction_DisableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xb8878277:
    OnAction_EnableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CCreatureSecondaryActionsGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CCreatureSecondaryActionsGOC::OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
      if (action->GetCommonActionData().mAction == payload.mValue) {
        action->SetActionEnabled(true);
      }
    }
  }
}

void CCreatureSecondaryActionsGOC::OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
      if (action->GetCommonActionData().mAction == payload.mValue) {
        action->SetActionEnabled(false);
      }
    }
  }
}

CCreatureSecondaryActionsGOC::CCreatureSecondaryActionsGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureSecondaryActionsGOC::Think)
, mDeployActionBehaviorId(kInvalidUniqueId)
, mSelector(ICreatureActionSelector::BuildFromScriptData(
      InterfaceOf< SLdrICreatureActionSelector >(Properties< SLdrCreatureSecondaryActions >().x30_))) {
  mActions.reserve(Properties< SLdrCreatureSecondaryActions >().x8_.size());
  for (const rstl::rc_ptr< SLdrICreatureAction >& action : Properties< SLdrCreatureSecondaryActions >().x8_) {
    mActions.push_back(Shared(ICreatureAction::BuildFromScriptData(action)));
  }
}

void CCreatureSecondaryActionsGOC::Think(CStateManager& mgr, float dt) {
  if (mSelector.get() != nullptr) {
    mSelector->Update(dt);
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action) {
      action->Update(mgr, dt);
    }
  }
}

CCreatureSecondaryActionsGOC::~CCreatureSecondaryActionsGOC() {}

void CCreatureSecondaryActionsGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureSecondaryActionsGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CCreatureSecondaryAnimationGOC* const secondaryAnimation =
          FindComponent< CCreatureSecondaryAnimationGOC >(mgr, *EntityGOC(), kGOC_CreatureSecondaryAnimation)) {
    secondaryAnimation->ConnectConnectSecondaryFSM({this, &CCreatureSecondaryActionsGOC::ConnectFSM});
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureSecondaryActionsGOC::Reset});
  }
}

void CCreatureSecondaryActionsGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("SecondaryActions_TrySelectAction"), {this, &CCreatureSecondaryActionsGOC::TrySelectAction}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureSecondaryActionsGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ResetActions();
}

void CCreatureSecondaryActionsGOC::TrySelectAction(CStateManager& mgr, const CFSMProperties& properties,
                                                   const float dt) {
  CCreatureDeployActionBehaviorGOC& behavior =
      const_cast< CCreatureDeployActionBehaviorGOC& >(*GetCreatureDeployActionBehaviorGOC(mgr));
  if (mSelector.get() != nullptr && !behavior.IsDeployingAction()) {
    behavior.TrySelectUsableAction(mgr, *mSelector, mActions, NAI::EAction(2));
  }
}

void CCreatureSecondaryActionsGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

NGeneration::EResetResult
CCreatureSecondaryActionsGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  if (CacheRequiredComponents()) {
    NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mActions);
    ResetActions();
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

bool CCreatureSecondaryActionsGOC::CacheRequiredComponents() {
  mDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  return mDeployActionBehaviorId != kInvalidUniqueId;
}

void CCreatureSecondaryActionsGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  if (mDeployActionBehaviorId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
}

void CCreatureSecondaryActionsGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mActions);
}

const CCreatureDeployActionBehaviorGOC*
CCreatureSecondaryActionsGOC::GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureDeployActionBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mDeployActionBehaviorId));
}

inline void CCreatureSecondaryActionsGOC::ResetActions() {
  if (mSelector.get() != nullptr) {
    mSelector->Reset();
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action) {
      action->Reset();
    }
  }
}

COMPONENT_CONSTRUCT(CCreatureSecondaryActionsGOC)
COMPONENT_SIZE(CCreatureSecondaryActionsGOC)

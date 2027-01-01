#include "MetroidPrime/Components/CFSMMessageGOC.hpp"

#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CFSMManagerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithDataEnumValue.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

static const uint kFSMControllerType = 0x8f6c4769;       // CFSMControllerGOC
static const uint kAnimationControllerType = 0xbca078f7; // CAnimationControllerGOC
static const uint kFSMManagerType = 0x8832ea4d;          // CFSMManagerGOC

static const NScriptMsg::EScriptEvent skEventDE = {0xcb3d0ab1}; // the name is a guess

// The one that runs the entity's state machine, or null. The name is a guess.
static inline CFSMController* controller_of(CStateManager& mgr, const CEntityGOC& entity) {
  if (CAnimationControllerGOC* animation =
          FindComponent< CAnimationControllerGOC >(mgr, entity, kAnimationControllerType)) {
    return &animation->AnimationController().GetFSMController();
  }
  if (CFSMManagerGOC* manager = FindComponent< CFSMManagerGOC >(mgr, entity, kFSMManagerType)) {
    return manager->Controller();
  }
  return nullptr;
}

COMPONENT_CASTS_SOURCE(CFSMMessageGOC, 0x7c9b685c)

void CFSMMessageGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  if (CFSMController* controller = controller_of(mgr, *EntityGOC())) {
    controller->DisconnectPostThinkCallback(
        CFSMController::TPostThinkCallback(this, &CFSMMessageGOC::OnFSMControllerPostThink));
  }
}

void CFSMMessageGOC::OnAction_PushActionDE(CStateManager&, const CScriptMsg&,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    rstl::reserve_by_doubling(mActions, ulong(long(mActions.size()) + 1), 1);
    mActions.push_back(payload.mValue);
  }
}

COMPONENT_TYPE_SOURCE(CFSMMessageGOC, 0x7c9b685c)

COMPONENT_INTERFACE_SOURCE(CFSMMessageGOC, 0x7c9b685c)

void CFSMMessageGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xc6e50f54:
    OnAction_PushActionDE(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

CFSMMessageGOC::CFSMMessageGOC(SGOComponentInfo& info) : CGameObjectComponent(info) { mActions.reserve(8); }

CFSMMessageGOC::~CFSMMessageGOC() {}

void CFSMMessageGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  if (CFSMControllerGOC* controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kFSMControllerType)) {
    controller->ConnectConnectFSM(
        CFSMControllerGOC::TConnectFSMCallback(this, &CFSMMessageGOC::SetupStateMachine),
        CFSMControllerGOC::kCFP_Normal);
  }
  if (CFSMController* controller = controller_of(mgr, *EntityGOC())) {
    controller->ConnectPostThinkCallback(
        CFSMController::TPostThinkCallback(this, &CFSMMessageGOC::OnFSMControllerPostThink));
  }
}

void CFSMMessageGOC::SetupStateMachine(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("OnActionDE"), SFSMTriggerConnection::TCallback(this, &CFSMMessageGOC::OnActionDE)},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));

  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("DoEventDE"), SFSMFunctionConnection::TCallback(this, &CFSMMessageGOC::DoEventDE)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CFSMMessageGOC::OnFSMControllerPostThink(CStateManager&, float) { mActions.clear(); }

bool CFSMMessageGOC::OnActionDE(CStateManager&, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithDataEnumValue* data =
          SLdrFSMEditorTriggerWithDataEnumValue::GetProperties(properties)) {
    return rstl::find(mActions.begin(), mActions.end(), data->xc_) != mActions.end();
  }
  return false;
}

void CFSMMessageGOC::DoEventDE(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionWithDataEnumValue* data =
          SLdrFSMEditorFunctionWithDataEnumValue::GetProperties(properties)) {
    const SConnectionRange connections = GetConnectionRange(skEventDE, ETypedefInterfaceType(0xa62a133d));
    const SConnectionRange::const_iterator first = connections.begin();
    const SConnectionRange::const_iterator last = connections.end();
    for (SConnectionRange::const_iterator it = first; it != last; ++it) {
      if (data->xc_.GetId() == static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId()) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), OriginatorOf(*this));
      }
    }
  }
}

void CFSMMessageGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CFSMMessageGOC)
COMPONENT_SIZE(CFSMMessageGOC)

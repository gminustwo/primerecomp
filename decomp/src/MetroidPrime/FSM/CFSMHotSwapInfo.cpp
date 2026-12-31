#include "MetroidPrime/FSM/CFSMHotSwapInfo.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"
#include "MetroidPrime/FindComponent.hpp"

void CFSMHotSwapInfo::LockFSMTokens() {
  if (!mToken.valid() && mMachine.GetId() != CObjectId::Invalid()) {
    mToken.assign(gpResourceStore->GetObj(mMachine));
    mToken->Lock();
  }
}

bool CFSMHotSwapInfo::AreFSMTokensLoaded() const { return mToken.valid() && mToken->HasLoaded(); }

bool CFSMHotSwapInfo::HotSwapSubflow(CStateManager& mgr, CFSMControllerGOC& controller) {
  return mSwapped || ForceHotSwapSubflow(mgr, controller);
}

bool CFSMHotSwapInfo::ForceHotSwapSubflow(CStateManager& mgr, CFSMControllerGOC& controller) {
  LockFSMTokens();
  if (!AreFSMTokensLoaded()) {
    return false;
  }
  TToken< CFiniteStateMachine > token(*mToken);
  const CFiniteStateMachine* const loaded = token.GetT();
  rstl::reserved_vector< CFiniteStateMachineInstance::SSubflowPtrPair*, 16 > subflows;
  controller.Controller().StateMachine().GetAllSubflowsByName(mSubFlow, subflows, CFiniteStateMachineInstance::kFR_Yes);
  for (CFiniteStateMachineInstance::SSubflowPtrPair* const subflow : subflows) {
    CFiniteStateMachineInstance machine(nullptr);
    machine.SetupFSM(loaded);
    controller.Controller().ConnectDefaultFSMUtilities(machine);
    controller.Controller().Variables().ConnectToStateMachine(machine);
    controller.NotifyConnectFSM(machine);
    if (mStates != nullptr) {
      machine.ConnectStates(mStates, mNumStates);
    }
    controller.Controller().StateMachine().HotSwapAndSetupSubFlow(mgr, subflow, rstl::move(machine));
  }
  mSwapped = true;
  return true;
}

bool CFSMHotSwapInfo::ForceHotSwapSubflow(CStateManager& mgr, CEntityGOC& entity) {
  LockFSMTokens();
  if (AreFSMTokensLoaded()) {
    if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, 0x8f6c4769)) {
      return ForceHotSwapSubflow(mgr, *controller);
    }
  }
  return false;
}

#include "MetroidPrime/Components/CFSMControllerGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMController.hpp"

static const uint kResetObjectType = 0x7db10f4c; // CResetObjectGOC

COMPONENT_CASTS_SOURCE(CFSMControllerGOC, 0x8f6c4769)

void CFSMControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CFSMControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  mThinkSlot.Disconnect();
  mController->StateMachine().ShutdownFSM(mgr);
}

CFSMControllerGOC::CFSMControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(*this, &CFSMControllerGOC::Think), mUpdateEnabled(true) {}

void CFSMControllerGOC::Think(CStateManager& mgr, float dt) {
  mController->StateMachine().Update(mgr, dt); // whoever connected to the controller isn't called
}

CFSMControllerGOC::~CFSMControllerGOC() {}

void CFSMControllerGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  ConstructFSMController(mgr);
}

void CFSMControllerGOC::ConstructFSMController(CStateManager&) {
  const CObjectId& machine = Properties< SLdrFSMController >().mStateMachine;
  CRandom16& random = EntityGOC()->GetArea()->Random();
  const CObjectId& area = EntityGOC()->GetAreaAssetId();
  mController.reset(NEW CFSMController(machine, random, area, 52));
}

void CFSMControllerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  ConnectFunctors(mgr);
}

void CFSMControllerGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kResetObjectType)) {
    reset->ConnectReset(TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >(this, &CFSMControllerGOC::Reset));
  }
}

void CFSMControllerGOC::ConnectAreaFunctorsInternal(CStateManager&) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandle();
}

void CFSMControllerGOC::UpdateThinkHandle() { mThinkSlot.SetActive(IsReallyActive() && mUpdateEnabled); }

void CFSMControllerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ConnectFSM();
  mController->InitializeStateMachine(mgr, CFSMController::kSF_No);
  mController->ApplyVariableOverrides(Properties< SLdrFSMController >().mVariableOverrides);
}

void CFSMControllerGOC::ConnectFSM() {
  CFiniteStateMachineInstance& machine = mController->StateMachine();
  mController->ConnectDefaultFSMUtilities(machine);
  mController->Variables().ConnectToStateMachine(machine);
  NotifyConnectFSM(machine);
}

void CFSMControllerGOC::OnActivationStateChange(CStateManager&, const CScriptMsg&) { UpdateThinkHandle(); }

NGeneration::EResetResult CFSMControllerGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions&) {
  mController->ResetStateMachine(mgr, rstl::optional_object< CFSMController::VariableOverrides >());
  return NGeneration::EResetResult(0);
}

void CFSMControllerGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext&) {
  mController->ResetStateMachine(mgr, rstl::optional_object< CFSMController::VariableOverrides >());
}

void CFSMControllerGOC::EnableFSMControllerUpdate(bool enable) {
  mUpdateEnabled = enable;
  UpdateThinkHandle();
}

void CFSMControllerGOC::ConnectConnectFSM(const TConnectFSMCallback& callback, EConnectFSMPriority priority) {
  mConnectFSM.Connect(callback, priority);
}

void CFSMControllerGOC::NotifyConnectFSM(CFiniteStateMachineInstance& machine) { mConnectFSM.Send(machine); }

COMPONENT_TYPE_SOURCE(CFSMControllerGOC, 0x8f6c4769)

COMPONENT_INTERFACE_SOURCE(CFSMControllerGOC, 0x8f6c4769)

COMPONENT_CONSTRUCT(CFSMControllerGOC)
COMPONENT_SIZE(CFSMControllerGOC)

#include "MetroidPrime/CAnimationControllerProxy.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/FSM/CAutoVarFSM.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAutoVarFunction.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDirectUpdateGridXY.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorGetAnimationDuration.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorHasPASAnimation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorIsAnimActive.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveLooping.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveOneShot.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveLooping.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveOneShot.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASParkourJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPlayAnim.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPlayDirectAnim.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorStopAnim.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorStopDirectAnim.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorUpdateGridXY.hpp"
#include "rstl/vector.hpp"

using namespace NAnimationController;

// Whoever moves with it. The name is a guess.
static inline void get_riders(CStateManager& mgr, const rstl::ncrc_ptr< IActorAnimFSMAccessors >& accessors,
                              rstl::vector< CAnimationController* >& riders) {
  IActorAnimFSMAccessors::THierarchy hierarchy;
  if (accessors) {
    accessors->GetAnimCtrlRiderHierarchy(mgr, hierarchy);
  }
  riders = rstl::vector< CAnimationController* >(hierarchy.begin(), hierarchy.end(), rstl::rmemory_allocator());
}

CAnimationControllerProxy::CAnimationControllerProxy(CEntityGOC& entity, CChar& character, IPhysicsGOC* physics,
                                                     CFSMController* controller,
                                                     const rstl::ncrc_ptr< IActorAnimFSMAccessors >& accessors,
                                                     CAnimationController::EAnimationChannel channel, float turnSpeed,
                                                     float playbackRate)
: mAccessors(accessors) {
  if (controller != nullptr) {
    mController.reset(
        NEW CAnimationController(entity, character, physics, *controller, channel, turnSpeed, playbackRate));
  }
}

void CAnimationControllerProxy::Update(CStateManager& mgr, float dt, float scaledDt, float timeScale) {
  if (mController.get() != nullptr) {
    mController->Update(mgr, dt, scaledDt, timeScale);
    rstl::vector< CAnimationController* > riders;
    get_riders(mgr, mAccessors, riders);
    for (rstl::vector< CAnimationController* >::iterator it = riders.begin(); it != riders.end(); ++it) {
      CAnimationController& rider = **it;
      rider.SetSlavePlaybackRate(mController->GetPreviousPlaybackRate());
      rider.SetLocomotionPlaybackRate(mController->GetPreviousLocomotionPlaybackRate());
    }
  }
}

void CAnimationControllerProxy::SetupAnimStateMachine(CFiniteStateMachineInstance& machine) {
  if (mController.get() == nullptr) {
    return;
  }
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("OneShotOver"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::OneShotOver)},
      {FSM_NAME("LoopOver"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::LoopOver)},
      {FSM_NAME("CycleOver"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::CycleOver)},
      {FSM_NAME("LocomotionCycleOver"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::LocomotionCycleOver)},
      {FSM_NAME("JumpOver"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::JumpOver)},
      {FSM_NAME("ParkourJumpOver"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::ParkourJumpOver)},
      {FSM_NAME("InJumpStateLaunch"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::InJumpStateLaunch)},
      {FSM_NAME("InJumpStateArc"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::InJumpStateArc)},
      {FSM_NAME("InJumpStateLoop"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::InJumpStateLoop)},
      {FSM_NAME("InJumpStateLand"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::InJumpStateLand)},
      {FSM_NAME("InCycleStateEnter"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::InCycleStateEnter)},
      {FSM_NAME("InCycleStateCycle"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::InCycleStateCycle)},
      {FSM_NAME("InCycleStateExit"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::InCycleStateExit)},
      {FSM_NAME("InCycleStateOver"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::InCycleStateOver)},
      {FSM_NAME("ShouldJump"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::ShouldJump)},
      {FSM_NAME("ScriptedAnimationRequested"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::ScriptedAnimationRequested)},
      {FSM_NAME("ScriptedAnimationOver"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::ScriptedAnimationOver)},
      {FSM_NAME("IsSlave"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::IsSlave)},
      {nullptr, FSM_CRC("HasPASAnimation"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::HasPASAnimation)},
      {nullptr, FSM_CRC("IsAnimActive"), SFSMTriggerConnection::TCallback(this, &CAnimationControllerProxy::IsAnimActive)},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));

  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("SyncToCurrentCycleState"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::SyncToCurrentCycleState)},
      {FSM_NAME("BreakCycleLoop"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::BreakCycleLoop)},
      {FSM_NAME("PauseAnimation"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::PauseAnimation)},
      {FSM_NAME("ResumeAnimation"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::ResumeAnimation)},
      {FSM_NAME("StopAnimation"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::StopAnimation)},
      {FSM_NAME("UpdateAnimationRate_PrototypingOnly"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::UpdateAnimationRate)},
      {FSM_NAME("MasterSlaveSetSnapToNextAnimation"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::MasterSlaveSetSnapToNextAnimation)},
      {nullptr, FSM_CRC("DirectUpdateGridXY"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::UpdateGridXY)},
      {nullptr, FSM_CRC("UpdateGridXY"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::UpdateGridXY)},
      {nullptr, FSM_CRC("PlayDirectAnim"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::PlayDirectAnim)},
      {nullptr, FSM_CRC("StopDirectAnim"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::StopDirectAnim)},
      {nullptr, FSM_CRC("PlayAnim"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::PlayAnim)},
      {nullptr, FSM_CRC("StopAnim"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::StopAnim)},
      {nullptr, FSM_CRC("GetAnimationDuration"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::GetAnimationDuration)},
      {FSM_NAME("BreakLoop"), SFSMFunctionConnection::TCallback(this, &CAnimationControllerProxy::BreakCycleLoop)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));

  const SFSMStateConnection states[] = {
      {FSM_NAME("ScriptedAnimation"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::ScriptedAnimation)},
      {nullptr, FSM_CRC("OneShot"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::OneShotAnimation)},
      {nullptr, FSM_CRC("PASOneShot"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::OneShotAnimation)},
      {nullptr, FSM_CRC("MasterSlaveOneShot"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::MasterSlaveOneShotAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveOneShot"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::PASMasterSlaveOneShotAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveOneShotWithPASEnum"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::PASMasterSlaveOneShotAnimation)},
      {nullptr, FSM_CRC("Looping"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LoopingAnimation)},
      {nullptr, FSM_CRC("PASLooping"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LoopingAnimation)},
      {nullptr, FSM_CRC("MasterSlaveLooping"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::MasterSlaveLoopingAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveLooping"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::PASMasterSlaveLoopingAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveLoopingWithPASEnum"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::PASMasterSlaveLoopingAnimation)},
      {nullptr, FSM_CRC("Cycle"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::CycleAnimation)},
      {nullptr, FSM_CRC("PASCycle"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::CycleAnimation)},
      {nullptr, FSM_CRC("MasterSlaveCycle"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::CycleAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveCycle"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::CycleAnimation)},
      {nullptr, FSM_CRC("Jump"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::JumpAnimation)},
      {nullptr, FSM_CRC("PASJump"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::JumpAnimation)},
      {nullptr, FSM_CRC("MasterSlaveJump"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::MasterSlaveJumpAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveJump"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::MasterSlaveJumpAnimation)},
      {nullptr, FSM_CRC("PASParkourJump"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::ParkourJumpAnimation)},
      {nullptr, FSM_CRC("ForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LocomotionAnimation)},
      {nullptr, FSM_CRC("PASForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LocomotionAnimation)},
      {nullptr, FSM_CRC("MasterSlaveForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LocomotionAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LocomotionAnimation)},
      {nullptr, FSM_CRC("TimeScaledForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LocomotionAnimation)},
      {nullptr, FSM_CRC("PASTimeScaledForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LocomotionAnimation)},
      {nullptr, FSM_CRC("MasterSlaveTimeScaledForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LocomotionAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveTimeScaledForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::LocomotionAnimation)},
      {nullptr, FSM_CRC("HalfCycleLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::HalfCycleLocomotionAnimation)},
      {nullptr, FSM_CRC("PASHalfCycleLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::HalfCycleLocomotionAnimation)},
      {nullptr, FSM_CRC("MasterSlaveHalfCycleLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::HalfCycleLocomotionAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveHalfCycleLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::HalfCycleLocomotionAnimation)},
      {nullptr, FSM_CRC("FlyerForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::FlyerLocomotionAnimation)},
      {nullptr, FSM_CRC("PASFlyerForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::PASFlyerLocomotionAnimation)},
      {nullptr, FSM_CRC("MasterSlaveFlyerForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::MasterSlaveFlyerLocomotionAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveFlyerForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::PASMasterSlaveFlyerLocomotionAnimation)},
      {nullptr, FSM_CRC("FlyerTimeScaledForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::FlyerTimeScaledLocomotionAnimation)},
      {nullptr, FSM_CRC("PASFlyerTimeScaledForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::PASFlyerTimeScaledLocomotionAnimation)},
      {nullptr, FSM_CRC("MasterSlaveFlyerTimeScaledForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::MasterSlaveFlyerTimeScaledLocomotionAnimation)},
      {nullptr, FSM_CRC("PASMasterSlaveFlyerTimeScaledForwardLocomotion"), SFSMStateConnection::TCallback(this, &CAnimationControllerProxy::PASMasterSlaveFlyerTimeScaledLocomotionAnimation)},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CAnimationControllerProxy::OneShotOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->IsAnimOver();
}

bool CAnimationControllerProxy::LoopOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->IsLoopBroken();
}

bool CAnimationControllerProxy::CycleOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetCycleState().GetState() == CAnimCtrlState_Cycle::kCS_Over;
}

bool CAnimationControllerProxy::LocomotionCycleOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->IsAnimOver();
}

bool CAnimationControllerProxy::JumpOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetJumpState().GetState() == CAnimCtrlState_Jump::kJS_Over;
}

bool CAnimationControllerProxy::ParkourJumpOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetParkourJumpState().GetState() == CAnimCtrlState_ParkourJump::kPJS_Over;
}

bool CAnimationControllerProxy::InJumpStateLaunch(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetJumpState().GetState() == CAnimCtrlState_Jump::kJS_Launch;
}

bool CAnimationControllerProxy::InJumpStateArc(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetJumpState().GetState() == CAnimCtrlState_Jump::kJS_Arc;
}

bool CAnimationControllerProxy::InJumpStateLoop(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetJumpState().GetState() == CAnimCtrlState_Jump::kJS_Loop;
}

bool CAnimationControllerProxy::InJumpStateLand(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetJumpState().GetState() == CAnimCtrlState_Jump::kJS_Land;
}

bool CAnimationControllerProxy::InCycleStateEnter(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetCycleState().GetState() == CAnimCtrlState_Cycle::kCS_Enter;
}

bool CAnimationControllerProxy::InCycleStateCycle(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetCycleState().GetState() == CAnimCtrlState_Cycle::kCS_Cycle;
}

bool CAnimationControllerProxy::InCycleStateExit(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetCycleState().GetState() == CAnimCtrlState_Cycle::kCS_Exit;
}

bool CAnimationControllerProxy::InCycleStateOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetCycleState().GetState() == CAnimCtrlState_Cycle::kCS_Over;
}

bool CAnimationControllerProxy::ShouldJump(CStateManager& mgr, const CFSMProperties& properties) const {
  return !mController->IsBelowFullPlaybackRate() && mController->GetJumpState().HasRequest();
}

bool CAnimationControllerProxy::ScriptedAnimationRequested(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetScriptedState().HasRequest();
}

bool CAnimationControllerProxy::ScriptedAnimationOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mController->GetScriptedState().IsOver(*mController);
}

bool CAnimationControllerProxy::IsSlave(CStateManager& mgr, const CFSMProperties& properties) const {
  return mAccessors && mAccessors->IsRider(mgr);
}

bool CAnimationControllerProxy::HasPASAnimation(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorHasPASAnimation* data = SLdrFSMEditorHasPASAnimation::GetProperties(properties)) {
    return HasPASAnimation(mgr, data->mParameters.GetStateId(), data->mParameters.GetParms(), data->mWeight);
  }
  return false;
}

bool CAnimationControllerProxy::IsAnimActive(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorIsAnimActive* data = SLdrFSMEditorIsAnimActive::GetProperties(properties)) {
    const int anim =
        FindPASAnimation(mgr, data->mParameters.GetStateId(), data->mParameters.GetParms(), data->mWeight).second;
    if (anim != -1) {
      return !mController->GetChar().IsAnimOverExt(anim, CGameArchitectureSupport::GetSimulationTimeStep());
    }
  }
  return false;
}

void CAnimationControllerProxy::SyncToCurrentCycleState(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  CAnimCtrlState_Cycle& cycle = mController->CycleState();
  if (cycle.GetState() != CAnimCtrlState_Cycle::kCS_Over) {
    cycle.SetStartState(cycle.GetState());
  }
}

void CAnimationControllerProxy::BreakCycleLoop(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  mController->BreakLoop();
}

void CAnimationControllerProxy::PauseAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  mController->GetChar().SetPauseAnimation(true);
}

void CAnimationControllerProxy::ResumeAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  mController->GetChar().SetPauseAnimation(false);
}

void CAnimationControllerProxy::StopAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  mController->GetChar().StopAnim(CAnimStopParms(mController->GetCurrentAnim(), CAnimStopParms::kS_1));
}

void CAnimationControllerProxy::UpdateAnimationRate(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorAutoVarFunction* data = SLdrFSMEditorAutoVarFunction::GetProperties(properties)) {
    const rstl::optional_object< float > rate = mController->GetAutoVarFSM().GetReal32FromVar(data->mVariable);
    if (rate.valid()) {
      mController->MultiplyPlaybackRateForPrototyping(*rate);
    }
  }
}

void CAnimationControllerProxy::MasterSlaveSetSnapToNextAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  MasterSlaveSetSnapToNextAnimation(mgr);
}

void CAnimationControllerProxy::UpdateGridXY(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  int anim = -1;
  uint x = 0;
  uint y = 0;
  if (properties.IsDataType(FSM_CRC("DirectUpdateGridXY"))) {
    if (const SLdrFSMEditorDirectUpdateGridXY* data = SLdrFSMEditorDirectUpdateGridXY::GetProperties(properties)) {
      anim = mController->ResolveAnimIdReference(data->mAnim);
      x = data->mVariableX;
      y = data->mVariableY;
    }
  } else if (properties.IsDataType(FSM_CRC("UpdateGridXY"))) {
    if (const SLdrFSMEditorUpdateGridXY* data = SLdrFSMEditorUpdateGridXY::GetProperties(properties)) {
      anim = FindPASAnimation(mgr, data->mParameters.GetStateId(), data->mParameters.GetParms(), data->mWeight).second;
      x = data->mVariableX;
      y = data->mVariableY;
    }
  }
  if (anim != -1) {
    const rstl::optional_object< float > gridX = mController->GetAutoVarFSM().GetReal32FromVar(x);
    const rstl::optional_object< float > gridY = mController->GetAutoVarFSM().GetReal32FromVar(y);
    if (gridX.valid() && gridY.valid()) {
      const CVector2f grid(*gridX, *gridY);
      if (mController->GetChar().IsSecondaryAnimationActive(anim)) {
        mController->GetChar().SetSecondaryGridParameters(anim, grid);
      } else {
        mController->GetChar().SetGridParameters(anim, grid);
      }
    }
  }
}

void CAnimationControllerProxy::PlayDirectAnim(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorPlayDirectAnim* data = SLdrFSMEditorPlayDirectAnim::GetProperties(properties)) {
    CAnimPlaybackParms parms(mController->ResolveAnimIdReference(data->mAnim), data->mLoop);
    parms.SetRate(data->mRate);
    mController->GetChar().PlayAnim(parms);
  }
}

void CAnimationControllerProxy::StopDirectAnim(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorStopDirectAnim* data = SLdrFSMEditorStopDirectAnim::GetProperties(properties)) {
    const int anim = mController->ResolveAnimIdReference(data->mAnim);
    mController->GetChar().StopAnim(CAnimStopParms(anim, CAnimStopParms::kS_1));
  }
}

void CAnimationControllerProxy::PlayAnim(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorPlayAnim* data = SLdrFSMEditorPlayAnim::GetProperties(properties)) {
    CAnimPlaybackParms parms(mController->ResolveAnimationId(mgr, data->mParameters).second, data->mLoop);
    parms.SetRate(data->mRate);
    mController->GetChar().PlayAnim(parms);
  }
}

void CAnimationControllerProxy::StopAnim(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorStopAnim* data = SLdrFSMEditorStopAnim::GetProperties(properties)) {
    const int anim = mController->ResolveAnimationId(mgr, data->mParameters).second;
    mController->GetChar().StopAnim(CAnimStopParms(anim, CAnimStopParms::kS_1));
  }
}

void CAnimationControllerProxy::GetAnimationDuration(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorGetAnimationDuration* data = SLdrFSMEditorGetAnimationDuration::GetProperties(properties)) {
    const int anim =
        FindPASAnimation(mgr, data->mParameters.GetStateId(), data->mParameters.GetParms(), data->mWeight).second;
    if (anim != -1) {
      const float duration = mController->GetChar().GetAnimationDuration(anim, nullptr);
      mController->AutoVarFSM().SetVar(data->mVariable, duration);
    }
  }
}

void CAnimationControllerProxy::ScriptedAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  mController->ScriptedState().Update(mgr, *mController, msg, dt);
}

void CAnimationControllerProxy::OneShotAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->OneShotAnimation(mgr, msg, properties, dt);
}

void CAnimationControllerProxy::MasterSlaveOneShotAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorMasterSlaveOneShot* data = SLdrFSMEditorMasterSlaveOneShot::GetProperties(properties)) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    const EMirroringMode mirroring = EMirroringMode(data->mMirroring);
    if (mController->PlayAnimation(mgr, msg, data->mAnim, kLA_No, mirroring,
                                   CAnimationController::EAdjustRotation(data->mFaceDirection), dt, kAT_Master,
                                   mController->GetGridParameters())) {
      mController->CacheSlaveAnimation(CAnimationInfo(data->mSlaveAnim, mirroring), kLA_No);
      IActorAnimFSMAccessors::THierarchy riders;
      if (mAccessors) {
        mAccessors->GetAnimCtrlRiderHierarchy(mgr, riders);
      }
      for (IActorAnimFSMAccessors::THierarchy::iterator it = riders.begin(); it != riders.end(); ++it) {
        (*it)->PlayAnimation(mgr, msg, data->mSlaveAnim, kLA_No, EMirroringMode(data->mMirroring),
                             CAnimationController::kAR_No, dt, kAT_Slave, mController->GetGridParameters());
      }
    }
  }
}

void CAnimationControllerProxy::PASMasterSlaveOneShotAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  const CFSMParameterData* parameters;
  const CFSMParameterData* slaveParameters;
  EMirroringMode mirroring;
  CAnimationController::EAdjustRotation adjustRotation;
  if (const SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum* data =
          SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum::GetProperties(properties)) {
    parameters = &data->mParameters;
    slaveParameters = &data->mSlaveParameters;
    mirroring = EMirroringMode(data->mMirroring);
    adjustRotation = CAnimationController::EAdjustRotation(data->mFaceDirection);
  } else if (const SLdrFSMEditorPASMasterSlaveOneShot* data =
                 SLdrFSMEditorPASMasterSlaveOneShot::GetProperties(properties)) {
    parameters = &data->mParameters;
    slaveParameters = &data->mSlaveParameters;
    mirroring = EMirroringMode(data->mMirroring);
    adjustRotation = CAnimationController::EAdjustRotation(data->mFaceDirection);
  } else {
    return;
  }
  if (mController->PlayAnimation(mgr, msg, *parameters, kLA_No, mirroring, adjustRotation, dt, kAT_Master,
                                 mController->GetGridParameters())) {
    mController->CacheSlaveAnimation(CAnimationInfo(*slaveParameters, mirroring), kLA_No);
    IActorAnimFSMAccessors::THierarchy riders;
    if (mAccessors) {
      mAccessors->GetAnimCtrlRiderHierarchy(mgr, riders);
    }
    for (IActorAnimFSMAccessors::THierarchy::iterator it = riders.begin(); it != riders.end(); ++it) {
      (*it)->PlayAnimation(mgr, msg, *slaveParameters, kLA_No, mirroring, CAnimationController::kAR_No, dt, kAT_Slave,
                           mController->GetGridParameters());
    }
  }
}

void CAnimationControllerProxy::LoopingAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->LoopingAnimation(mgr, msg, properties, dt);
}

void CAnimationControllerProxy::MasterSlaveLoopingAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorMasterSlaveLooping* data = SLdrFSMEditorMasterSlaveLooping::GetProperties(properties)) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    const EMirroringMode mirroring = EMirroringMode(data->mMirroring);
    if (mController->PlayAnimation(mgr, msg, data->mAnim, kLA_Yes, mirroring,
                                   CAnimationController::EAdjustRotation(data->mFaceDirection), dt, kAT_Master,
                                   mController->GetGridParameters())) {
      mController->CacheSlaveAnimation(CAnimationInfo(data->mSlaveAnim, mirroring), kLA_Yes);
      IActorAnimFSMAccessors::THierarchy riders;
      if (mAccessors) {
        mAccessors->GetAnimCtrlRiderHierarchy(mgr, riders);
      }
      for (IActorAnimFSMAccessors::THierarchy::iterator it = riders.begin(); it != riders.end(); ++it) {
        (*it)->PlayAnimation(mgr, msg, data->mSlaveAnim, kLA_Yes, EMirroringMode(data->mMirroring),
                             CAnimationController::kAR_No, dt, kAT_Slave, mController->GetGridParameters());
      }
    }
  }
}

void CAnimationControllerProxy::PASMasterSlaveLoopingAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  const CFSMParameterData* parameters;
  const CFSMParameterData* slaveParameters;
  EMirroringMode mirroring;
  CAnimationController::EAdjustRotation adjustRotation;
  if (const SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum* data =
          SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum::GetProperties(properties)) {
    parameters = &data->mParameters;
    slaveParameters = &data->mSlaveParameters;
    mirroring = EMirroringMode(data->mMirroring);
    adjustRotation = CAnimationController::EAdjustRotation(data->mFaceDirection);
  } else if (const SLdrFSMEditorPASMasterSlaveLooping* data =
                 SLdrFSMEditorPASMasterSlaveLooping::GetProperties(properties)) {
    parameters = &data->mParameters;
    slaveParameters = &data->mSlaveParameters;
    mirroring = EMirroringMode(data->mMirroring);
    adjustRotation = CAnimationController::EAdjustRotation(data->mFaceDirection);
  } else {
    return;
  }
  if (mController->PlayAnimation(mgr, msg, *parameters, kLA_Yes, mirroring, adjustRotation, dt, kAT_Master,
                                 mController->GetGridParameters())) {
    mController->CacheSlaveAnimation(CAnimationInfo(*slaveParameters, mirroring), kLA_Yes);
    IActorAnimFSMAccessors::THierarchy riders;
    if (mAccessors) {
      mAccessors->GetAnimCtrlRiderHierarchy(mgr, riders);
    }
    for (IActorAnimFSMAccessors::THierarchy::iterator it = riders.begin(); it != riders.end(); ++it) {
      (*it)->PlayAnimation(mgr, msg, *slaveParameters, kLA_Yes, mirroring, CAnimationController::kAR_No, dt, kAT_Slave,
                           mController->GetGridParameters());
    }
  }
}

void CAnimationControllerProxy::CycleAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  rstl::vector< CAnimationController* > riders;
  get_riders(mgr, mAccessors, riders);
  mController->CycleState().Update(mgr, msg, *mController, riders, properties, dt);
}

void CAnimationControllerProxy::JumpAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  if (properties.IsDataType(FSM_CRC("Jump"))) {
    if (const SLdrFSMEditorJump* data = SLdrFSMEditorJump::GetProperties(properties)) {
      CAnimCtrlState_Jump::CParameters parameters(
          *mController,
          CAnimCtrlState_Jump::CJumpAnimationInfo(CAnimationInfo(data->mLaunch, EMirroringMode(data->mMirroringLaunch)),
                                                  CAnimationInfo(data->mArc, EMirroringMode(data->mMirroringArc)),
                                                  CAnimationInfo(data->mLoop, EMirroringMode(data->mMirroringLoop)),
                                                  CAnimationInfo(data->mLand, EMirroringMode(data->mMirroringLand))),
          CAnimCtrlState_Jump::CRotationProperties(data->mFaceDirectionLaunch, data->mFaceDirectionArc,
                                               data->mFaceDirectionLoop, data->mFaceDirectionLand));
      mController->JumpState().Update(mgr, msg, parameters, dt);
    }
  } else if (properties.IsDataType(FSM_CRC("PASJump"))) {
    if (const SLdrFSMEditorPASJump* data = SLdrFSMEditorPASJump::GetProperties(properties)) {
      CAnimCtrlState_Jump::CParameters parameters(
          *mController,
          CAnimCtrlState_Jump::CJumpAnimationInfo(CAnimationInfo(data->mLaunch, EMirroringMode(data->mMirroringLaunch)),
                                                  CAnimationInfo(data->mArc, EMirroringMode(data->mMirroringArc)),
                                                  CAnimationInfo(data->mLoop, EMirroringMode(data->mMirroringLoop)),
                                                  CAnimationInfo(data->mLand, EMirroringMode(data->mMirroringLand))),
          CAnimCtrlState_Jump::CRotationProperties(data->mFaceDirectionLaunch, data->mFaceDirectionArc,
                                               data->mFaceDirectionLoop, data->mFaceDirectionLand));
      mController->JumpState().Update(mgr, msg, parameters, dt);
    }
  }
}

void CAnimationControllerProxy::MasterSlaveJumpAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  if (properties.IsDataType(FSM_CRC("MasterSlaveJump"))) {
    if (const SLdrFSMEditorMasterSlaveJump* data = SLdrFSMEditorMasterSlaveJump::GetProperties(properties)) {
      CAnimCtrlState_Jump::CParameters parameters(
          *mController,
          CAnimCtrlState_Jump::CJumpAnimationInfo(CAnimationInfo(data->mLaunch, EMirroringMode(data->mMirroringLaunch)),
                                                  CAnimationInfo(data->mArc, EMirroringMode(data->mMirroringArc)),
                                                  CAnimationInfo(data->mLoop, EMirroringMode(data->mMirroringLoop)),
                                                  CAnimationInfo(data->mLand, EMirroringMode(data->mMirroringLand))),
          CAnimCtrlState_Jump::CRotationProperties(data->mFaceDirectionLaunch, data->mFaceDirectionArc,
                                               data->mFaceDirectionLoop, data->mFaceDirectionLand));
      const CAnimCtrlState_Jump::CJumpAnimationInfo slaveInfo(
          CAnimationInfo(data->mSlaveLaunch, EMirroringMode(data->mMirroringLaunch)),
          CAnimationInfo(data->mSlaveArc, EMirroringMode(data->mMirroringArc)),
          CAnimationInfo(data->mSlaveLoop, EMirroringMode(data->mMirroringLoop)),
          CAnimationInfo(data->mSlaveLand, EMirroringMode(data->mMirroringLand)));
      rstl::vector< CAnimationController* > riders;
      get_riders(mgr, mAccessors, riders);
      parameters.AddSlaveInfo(slaveInfo, riders);
      mController->JumpState().Update(mgr, msg, parameters, dt);
    }
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveJump"))) {
    if (const SLdrFSMEditorPASMasterSlaveJump* data = SLdrFSMEditorPASMasterSlaveJump::GetProperties(properties)) {
      CAnimCtrlState_Jump::CParameters parameters(
          *mController,
          CAnimCtrlState_Jump::CJumpAnimationInfo(CAnimationInfo(data->mLaunch, EMirroringMode(data->mMirroringLaunch)),
                                                  CAnimationInfo(data->mArc, EMirroringMode(data->mMirroringArc)),
                                                  CAnimationInfo(data->mLoop, EMirroringMode(data->mMirroringLoop)),
                                                  CAnimationInfo(data->mLand, EMirroringMode(data->mMirroringLand))),
          CAnimCtrlState_Jump::CRotationProperties(data->mFaceDirectionLaunch, data->mFaceDirectionArc,
                                               data->mFaceDirectionLoop, data->mFaceDirectionLand));
      const CAnimCtrlState_Jump::CJumpAnimationInfo slaveInfo(
          CAnimationInfo(data->mSlaveLaunch, EMirroringMode(data->mMirroringLaunch)),
          CAnimationInfo(data->mSlaveArc, EMirroringMode(data->mMirroringArc)),
          CAnimationInfo(data->mSlaveLoop, EMirroringMode(data->mMirroringLoop)),
          CAnimationInfo(data->mSlaveLand, EMirroringMode(data->mMirroringLand)));
      rstl::vector< CAnimationController* > riders;
      get_riders(mgr, mAccessors, riders);
      parameters.AddSlaveInfo(slaveInfo, riders);
      mController->JumpState().Update(mgr, msg, parameters, dt);
    }
  }
}

void CAnimationControllerProxy::ParkourJumpAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  if (properties.IsDataType(FSM_CRC("PASParkourJump"))) {
    if (const SLdrFSMEditorPASParkourJump* data = SLdrFSMEditorPASParkourJump::GetProperties(properties)) {
      CAnimCtrlState_ParkourJump::CUpdateParameters parameters(
          *mController, CAnimCtrlState_ParkourJump::CParkourJumpAnimationInfo(
                            CAnimationInfo(data->mGroundLaunch, kMM_None),
                            CAnimationInfo(data->mGroundToWallArc, kMM_None),
                            CAnimationInfo(data->mGroundToWallLoop, kMM_None),
                            CAnimationInfo(data->mWallLand, kMM_None),
                            CAnimationInfo(data->mWallLaunch, kMM_None),
                            CAnimationInfo(data->mWallToGroundArc, kMM_None),
                            CAnimationInfo(data->mWallToGroundLoop, kMM_None),
                            CAnimationInfo(data->mGroundLand, kMM_None),
                            CAnimationInfo(data->mWallToWallArc, kMM_None),
                            CAnimationInfo(data->mWallToWallLoop, kMM_None),
                            CAnimationInfo(data->mWallToWallInitialLaunch, kMM_None),
                            CAnimationInfo(data->mWallToWallRepeatLaunch, kMM_None),
                            CAnimationInfo(data->mWallToWallLand, kMM_None)));
      mController->ParkourJumpState().Update(mgr, msg, parameters, dt);
    }
  }
}

void CAnimationControllerProxy::LocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  rstl::vector< CAnimationController* > riders;
  get_riders(mgr, mAccessors, riders);
  mController->LocomotionState().Update(mgr, *mController, riders, msg, properties, dt);
}

void CAnimationControllerProxy::HalfCycleLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  rstl::vector< CAnimationController* > riders;
  get_riders(mgr, mAccessors, riders);
  mController->HalfCycleLocomotionState().Update(mgr, *mController, riders, msg, properties, dt);
}

void CAnimationControllerProxy::FlyerLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
  mController->FlyerLocomotionState().UpdateForwardAnimation(mgr, *mController, msg, properties, dt);
}

void CAnimationControllerProxy::PASFlyerLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (SLdrFSMEditorPASFlyerForwardLocomotion::GetProperties(properties) != nullptr) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    mController->FlyerLocomotionState().UpdatePASForwardAnimation(mgr, *mController, msg, properties, dt);
  }
}

void CAnimationControllerProxy::MasterSlaveFlyerLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (SLdrFSMEditorMasterSlaveFlyerForwardLocomotion::GetProperties(properties) != nullptr) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    rstl::vector< CAnimationController* > riders;
    get_riders(mgr, mAccessors, riders);
    mController->FlyerLocomotionState().UpdateMasterSlaveForwardAnimation(mgr, *mController, riders, msg, properties, dt);
  }
}

void CAnimationControllerProxy::PASMasterSlaveFlyerLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion::GetProperties(properties) != nullptr) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    rstl::vector< CAnimationController* > riders;
    get_riders(mgr, mAccessors, riders);
    mController->FlyerLocomotionState().UpdatePASMasterSlaveForwardAnimation(mgr, *mController, riders, msg, properties, dt);
  }
}

void CAnimationControllerProxy::FlyerTimeScaledLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (SLdrFSMEditorFlyerTimeScaledForwardLocomotion::GetProperties(properties) != nullptr) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    mController->FlyerLocomotionState().UpdateTimeScaledForwardAnimation(mgr, *mController, msg, properties, dt);
  }
}

void CAnimationControllerProxy::PASFlyerTimeScaledLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion::GetProperties(properties) != nullptr) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    mController->FlyerLocomotionState().UpdatePASTimeScaledForwardAnimation(mgr, *mController, msg, properties, dt);
  }
}

void CAnimationControllerProxy::MasterSlaveFlyerTimeScaledLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion::GetProperties(properties) != nullptr) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    rstl::vector< CAnimationController* > riders;
    get_riders(mgr, mAccessors, riders);
    mController->FlyerLocomotionState().UpdateMasterSlaveTimeScaledForwardAnimation(mgr, *mController, riders, msg, properties, dt);
  }
}

// The game does not call the function for time scaling here.
void CAnimationControllerProxy::PASMasterSlaveFlyerTimeScaledLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt) {
  if (SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion::GetProperties(properties) != nullptr) {
    mController->EmitPreUpdateSignal(mgr, msg, properties, dt);
    rstl::vector< CAnimationController* > riders;
    get_riders(mgr, mAccessors, riders);
    mController->FlyerLocomotionState().UpdatePASMasterSlaveForwardAnimation(mgr, *mController, riders, msg, properties, dt);
  }
}

CChar& CAnimationControllerProxy::AnimationData() { return mController->GetChar(); }

const CChar& CAnimationControllerProxy::GetAnimationData() const { return mController->GetChar(); }

int CAnimationControllerProxy::ResolveAnimIdReference(int id) const { return mController->ResolveAnimIdReference(id); }

void CAnimationControllerProxy::ResetAndStartFSM(CStateManager& mgr, ESnapTransitionAfterReset snap,
                                                 ESnapSlavesAfterReset snapSlaves) {
  if (mController.get() != nullptr) {
    rstl::vector< CAnimationController* > riders;
    if (snapSlaves == kSSAR_Yes) {
      get_riders(mgr, mAccessors, riders);
    }
    mController->ResetAndStartFSM(mgr, snap, riders);
  }
}

CPASSearchResult CAnimationControllerProxy::FindPASAnimation(const CStateManager& mgr, int state,
                                                             const CPASAnimState::Parms& parms, float weight) const {
  const rstl::optional_object< CFSMParameterData > remapped =
      mController->ParameterRemap(mgr, CFSMParameterData(state, parms));
  if (remapped.valid()) {
    const CPASAnimState::Parms& all = remapped->GetParms();   // all eight, however many it says it has
    return mController->GetChar().FindFirstPASAnimation(
        CPASAnimParmData(state, all[0], all[1], all[2], all[3], all[4], all[5], all[6], all[7]), weight);
  }
  return CPASSearchResult(0.f, -1, -1, 0);
}

void CAnimationControllerProxy::MasterSlaveSetSnapToNextAnimation(CStateManager& mgr) {
  mController->SetJustReset();
  if (mAccessors && !mAccessors->IsRider(mgr)) {
    IActorAnimFSMAccessors::THierarchy riders;
    if (mAccessors) {
      mAccessors->GetAnimCtrlRiderHierarchy(mgr, riders);
    }
    for (IActorAnimFSMAccessors::THierarchy::iterator it = riders.begin(); it != riders.end(); ++it) {
      (*it)->SetJustReset();
    }
  }
}

void CAnimationControllerProxy::MasterSlaveGridParametersUpdate(CStateManager& mgr, EFSMStateMsg msg, float dt) {
  if (msg == kFSM_Update && mController->GetCachedAnimId() == -1) {
    const CVector2f& grid = mController->GetGridParameters();
    mController->GetChar().SetGridParameters(mController->GetCurrentAnim(), grid);
    if (mAccessors && !mAccessors->IsRider(mgr)) {
      IActorAnimFSMAccessors::THierarchy riders;
      if (mAccessors) {
        mAccessors->GetAnimCtrlRiderHierarchy(mgr, riders);
      }
      for (IActorAnimFSMAccessors::THierarchy::iterator it = riders.begin(); it != riders.end(); ++it) {
        CAnimationController& rider = **it;
        rider.SetGridParameters(grid);
        rider.GetChar().SetGridParameters(rider.GetCurrentAnim(), grid);
      }
    }
  }
}

void CAnimationControllerProxy::GridParametersUpdate(CStateManager& mgr, EFSMStateMsg msg, float dt) {
  if (msg == kFSM_Update && mController->GetCachedAnimId() == -1) {
    mController->GetChar().SetGridParameters(mController->GetCurrentAnim(), mController->GetGridParameters());
  }
}

void CAnimationControllerProxy::AnimPlaybackParmsFunctorUpdate(
    EFSMStateMsg msg, const TFunctorR< void, CStateManager&, CAnimPlaybackParms& >& update) {
  if (msg == kFSM_Activate || msg == kFSM_Update) {
    mController->SetAnimPlaybackParmsFunctor(update);
  } else {
    mController->SetAnimPlaybackParmsFunctor(CAnimationController::TAnimPlaybackParmsFunctor());
  }
}

bool CAnimationControllerProxy::HasPASAnimation(const CStateManager& mgr, int state,
                                                const CPASAnimState::Parms& parms, float weight) const {
  return FindPASAnimation(mgr, state, parms, weight).second != -1;
}

bool CAnimationControllerProxy::HasAnyPASAnimation(int state) const {
  return mController->GetChar().FindAnyPASAnimation(state);
}

rstl::optional_object< float > CAnimationControllerProxy::GetPASAnimParmWeight(const CStateManager& mgr, int state,
                                                                               int parm) const {
  return mController->GetChar().GetPASAnimParmWeight(state, parm);
}

void CAnimationControllerProxy::UpdateSlaveAnimPlaybackParms(CStateManager& mgr,
                                                             const CAnimPlaybackParms& parms) const {
  IActorAnimFSMAccessors::THierarchy riders;
  if (mAccessors) {
    mAccessors->GetAnimCtrlRiderHierarchy(mgr, riders);
  }
  for (IActorAnimFSMAccessors::THierarchy::iterator it = riders.begin(); it != riders.end(); ++it) {
    CAnimationController& rider = **it;
    if (rider.GetCachedAnimation().valid()) {
      CAnimationController::SAnimationParameters parameters(*rider.GetCachedAnimation());
      const int anim = parameters.mParms.GetAnim();
      parameters.mParms = parms;
      parameters.mParms.SetAnim(anim);
      rider.RequestSlaveAnimation(parameters);
    }
  }
}

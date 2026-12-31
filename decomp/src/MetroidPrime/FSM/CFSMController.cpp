#include "MetroidPrime/FSM/CFSMController.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithReal32Data.hpp"

CFSMController::CFSMController(const CObjectId& machine, CRandom16& random, const CObjectId& area, int version)
: mStateMachine(nullptr), mVariables(random), mVersion(version), mInitialized(false), mPostThinkCallback() {
  Initialize(machine, area);
}

void CFSMController::Initialize(const CObjectId& machine, const CObjectId& area) {
  if (mToken.valid()) {
    return;
  }
  mToken.assign(gpResourceStore->GetObj(CObjectTag('FSMC', machine, area, nullptr)));
  if (mToken.valid()) {
    mToken->Lock();
  }
  if (!mStateMachine.IsInitialized() && mToken.valid() && mToken->HasLoaded()) {
    if (const CFiniteStateMachine* const loaded = TToken< CFiniteStateMachine >(*mToken).GetT()) {
      mStateMachine.SetupFSM(loaded);
    }
  }
}

void CFSMController::Think(CStateManager& mgr, float dt) {
  mStateMachine.Update(mgr, dt);
  if (mPostThinkCallback) {
    mPostThinkCallback(mgr, dt);
  }
}

void CFSMController::ConnectPostThinkCallback(const TPostThinkCallback& callback) { mPostThinkCallback = callback; }

void CFSMController::DisconnectPostThinkCallback(const TPostThinkCallback& callback) {
  if (mPostThinkCallback == callback) {
    mPostThinkCallback = TPostThinkCallback();
  }
}

void CFSMController::ResetStateMachine(CStateManager& mgr, const rstl::optional_object< VariableOverrides >& overrides) {
  if (mInitialized) {
    mVariables.ResetVariables(mStateMachine);
    if (overrides.valid()) {
      ApplyVariableOverrides(*overrides);
    }
    mStateMachine.ResetFSM(mgr);
  }
}

void CFSMController::ApplyVariableOverrides(const VariableOverrides& overrides) {
  for (int i = 0; i < overrides.size(); ++i) {
    if (mVariables.GetReal32FromVar(overrides[i].mVariable.GetValue()).valid()) {
      mVariables.OverrideVar(overrides[i].mVariable.GetValue(), overrides[i].mValue, mStateMachine);
    }
  }
}

void CFSMController::ResetAndStartStateMachine(CStateManager& mgr,
                                               const rstl::optional_object< VariableOverrides >& overrides) {
  if (mInitialized) {
    mVariables.ResetVariables(mStateMachine);
    if (overrides.valid()) {
      ApplyVariableOverrides(*overrides);
    }
    mStateMachine.ResetAndStartFSM(mgr);
  }
}

void CFSMController::InitializeStateMachine(CStateManager& mgr, EStartFSM start) {
  if (!mInitialized) {
    if (start == kSF_Yes) {
      mStateMachine.ResetAndStartFSM(mgr);
    } else {
      mStateMachine.ResetFSM(mgr);
    }
    mInitialized = true;
  }
}

bool CFSMController::Delay(CStateManager&, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithReal32Data* const data = SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties);
  return data != nullptr && mStateMachine.GetTime() >= data->mValue;
}

bool CFSMController::FixedDelay(CStateManager&, const CFSMProperties&) const {
  return mStateMachine.GetTime() > mStateMachine.GetFixedDelay();
}

bool CFSMController::VersionGTE(CStateManager&, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithIntegerData* const data = SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties);
  return data != nullptr && mVersion >= data->mValue;
}

bool CFSMController::VersionLTE(CStateManager&, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithIntegerData* const data = SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties);
  return data != nullptr && mVersion <= data->mValue;
}

bool CFSMController::VersionGT(CStateManager&, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithIntegerData* const data = SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties);
  return data != nullptr && mVersion > data->mValue;
}

bool CFSMController::VersionLT(CStateManager&, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithIntegerData* const data = SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties);
  return data != nullptr && mVersion < data->mValue;
}

bool CFSMController::VersionEQ(CStateManager&, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithIntegerData* const data = SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties);
  return data != nullptr && mVersion == data->mValue;
}

void CFSMController::ConnectDefaultFSMUtilities(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Delay"), SFSMTriggerConnection::TCallback(this, &CFSMController::Delay)},
      {FSM_NAME("FixedDelay"), SFSMTriggerConnection::TCallback(this, &CFSMController::FixedDelay)},
      {FSM_NAME("VersionGTE"), SFSMTriggerConnection::TCallback(this, &CFSMController::VersionGTE)},
      {FSM_NAME("VersionLTE"), SFSMTriggerConnection::TCallback(this, &CFSMController::VersionLTE)},
      {FSM_NAME("VersionGT"), SFSMTriggerConnection::TCallback(this, &CFSMController::VersionGT)},
      {FSM_NAME("VersionLT"), SFSMTriggerConnection::TCallback(this, &CFSMController::VersionLT)},
      {FSM_NAME("VersionEQ"), SFSMTriggerConnection::TCallback(this, &CFSMController::VersionEQ)},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));

  const SFSMStateConnection states[] = {
      {FSM_NAME("Wait"), SFSMStateConnection::TCallback(this, &CFSMController::Wait)},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

void CFSMController::Wait(CStateManager&, EFSMStateMsg, const CFSMProperties&, float) {}

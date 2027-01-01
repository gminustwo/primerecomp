#include "MetroidPrime/FSM/CAutoVarFSM.hpp"

#include "Kyoto/CStringCRC32.hpp"
#include "MetroidPrime/FSM/CFSMObject.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAutoVarFunction.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAutoVarRandomRange.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFloatDataEnumOperation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFloatValueOperation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFloatVarOperation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorGetDebugMenuValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorRandomRangeVar.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorStateDelay.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorStateDelayVar.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithReal32Data.hpp"
#include "libm.h"

// The names of these three are guesses. Operations are the checksums of their signs, as data types are those of theirs.
static inline bool IsNear(float a, float b) {
  const float absA = __builtin_fabsf(a);
  const float absB = __builtin_fabsf(b);
  return __builtin_fabsf(a - b) < __builtin_fmaxf((absB < absA ? absA : absB) * 0.00001f, 0.00001f);
}

static bool Compare(uint operation, float a, float b) {
  switch (operation) {
  case FSM_CRC("=="):
    return IsNear(a, b);
  case FSM_CRC("!="):
    return !IsNear(a, b);
  case FSM_CRC("<"):
    return a < b && !IsNear(a, b);
  case FSM_CRC(">"):
    return a > b && !IsNear(a, b);
  case FSM_CRC("<="):
    return a <= b || IsNear(a, b);
  case FSM_CRC(">="):
    return a >= b || IsNear(a, b);
  default:
    return false;
  }
}

static inline float Calculate(uint operation, float a, float b) {
  switch (operation) {
  case FSM_CRC("="):
    return b;
  case FSM_CRC("+="):
    return a + b;
  case FSM_CRC("-="):
    return a - b;
  case FSM_CRC("*="):
    return a * b;
  case FSM_CRC("/="):
    return __builtin_fabsf(b) < 0.00001f ? a : a / b;
  case FSM_CRC("%="):
    return __builtin_fabsf(b) < 0.00001f ? a : fmodf(a, b);
  default:
    return a;
  }
}

void CAutoVarFSM::ResetVariables(const CFiniteStateMachineInstance&) {
  for (Variables::iterator it = mValues.begin(); it != mValues.end(); ++it) {
    if (const float* value = mDefaults.find(it->first)) {
      it->second = *value;
    }
  }
}

void CAutoVarFSM::AddVariablesForFSM(const CFiniteStateMachine* machine) {
  if (machine->GetVariables().size() > 0) {
    mLocked = false;
    for (const CFSMFloatVariable& variable : machine->GetVariables()) {
      if (!mLocked) {
        mValues.insert(Variables::value_type(variable.GetName().GetValue(), variable.GetValue()));
        mDefaults.insert(Variables::value_type(variable.GetName().GetValue(), variable.GetValue()));
      }
    }
    mLocked = true;
  }
  for (const CFSMSubFlowObject& subflow : machine->GetSubFlows()) {
    if (const CFiniteStateMachine* inner = subflow.GetSubFlow()) {
      AddVariablesForFSM(inner);
    }
  }
}

void CAutoVarFSM::AddMissingReal32Var(const CStringCRC32& name, float value) {
  if (!mLocked) {
    mValues.insert(Variables::value_type(name.GetValue(), value));
  }
}

void CAutoVarFSM::ResetVariable(uint name, const CFiniteStateMachineInstance& machine) {
  if (const CFiniteStateMachine* const outer = machine.GetStateMachine()) {
    for (const CFSMFloatVariable& variable : outer->GetVariables()) {
      if (variable.GetName().GetValue() == name) {
        SetVar(name, variable.GetValue());
        return;
      }
    }
  }
}

void CAutoVarFSM::SetVar(uint name, float value) {
  if (float* const at = mValues.find(name)) {
    *at = value;
  } else {
    AddMissingReal32Var(name, value);
  }
}

void CAutoVarFSM::ConnectToStateMachine(CFiniteStateMachineInstance& machine) {
  if (machine.GetParent() == nullptr && mStateMachine == nullptr) {
    mStateMachine = &machine;
  }

  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("CompareFloat"), SFSMTriggerConnection::TCallback(this, &CAutoVarFSM::CompareFloat)},
      {nullptr, FSM_CRC("StateDelayVar"), SFSMTriggerConnection::TCallback(this, &CAutoVarFSM::StateDelayVar)},
      {nullptr, FSM_CRC("StateDelay"), SFSMTriggerConnection::TCallback(this, &CAutoVarFSM::StateDelay)},
      {FSM_NAME("StateDelay"), SFSMTriggerConnection::TCallback(this, &CAutoVarFSM::StateDelay)},
      {FSM_NAME("StateDelay_FromGame"), SFSMTriggerConnection::TCallback(this, &CAutoVarFSM::StateDelay_FromGame)},
      {FSM_NAME("Anim_Delay"), SFSMTriggerConnection::TCallback(this, &CAutoVarFSM::StateDelay)},
      {FSM_NAME("AnimDelay_Fixed"), SFSMTriggerConnection::TCallback(this, &CAutoVarFSM::StateDelay_FromGame)},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));

  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("AssignFloat"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::AssignFloat)},
      {FSM_NAME("VarAddTimeDelta"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::VarAddTimeDelta)},
      {FSM_NAME("VarSubtractTimeDelta"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::VarSubtractTimeDelta)},
      {FSM_NAME("RandomRange"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::RandomRange)},
      {FSM_NAME("Trunc"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::Trunc)},
      {FSM_NAME("GetDebugMenuReal"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::GetDebugMenuReal)},
      {FSM_NAME("GetDebugMenuInt"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::GetDebugMenuInt)},
      {FSM_NAME("GetDebugMenuBool"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::GetDebugMenuBool)},
      {FSM_NAME("AddFrameTime"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::VarAddTimeDelta)},
      {FSM_NAME("SubtractFrameTime"), SFSMFunctionConnection::TCallback(this, &CAutoVarFSM::VarSubtractTimeDelta)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));

  if (machine.GetStateMachine() != nullptr) {
    AddVariablesForFSM(machine.GetStateMachine());
  }
}

bool CAutoVarFSM::CompareFloat(CStateManager&, const CFSMProperties& properties) const {
  if (properties.IsDataType(FSM_CRC("FloatValueOperation"))) {
    if (const SLdrFSMEditorFloatValueOperation* data = SLdrFSMEditorFloatValueOperation::GetProperties(properties)) {
      if (const float* const value = mValues.find(data->mVariable)) {
        return Compare(data->mOperation, *value, data->mValue);
      }
    }
  } else if (properties.IsDataType(FSM_CRC("FloatVarOperation"))) {
    if (const SLdrFSMEditorFloatVarOperation* data = SLdrFSMEditorFloatVarOperation::GetProperties(properties)) {
      const float* const value = mValues.find(data->mVariable);
      const float* const other = mValues.find(data->mOtherVariable);
      if (value != nullptr && other != nullptr) {
        return Compare(data->mOperation, *value, *other);
      }
    }
  } else if (properties.IsDataType(FSM_CRC("FloatDataEnumOperation"))) {
    if (const SLdrFSMEditorFloatDataEnumOperation* data = SLdrFSMEditorFloatDataEnumOperation::GetProperties(properties)) {
      if (const float* const value = mValues.find(data->mVariable)) {
        return data->mValue.GetId() == *reinterpret_cast< const uint* >(value);
      }
    }
  }
  return false;
}

bool CAutoVarFSM::StateDelayVar(CStateManager&, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorStateDelayVar* data = SLdrFSMEditorStateDelayVar::GetProperties(properties)) {
    if (const float* const value = mValues.find(data->mVariable)) {
      const float delay = *value;
      return mStateMachine->GetActualCurrentState().GetTime() >= delay;
    }
  }
  return false;
}

bool CAutoVarFSM::StateDelay(CStateManager&, const CFSMProperties& properties) const {
  const float* delay;
  if (const SLdrFSMEditorStateDelay* data = SLdrFSMEditorStateDelay::GetProperties(properties)) {
    delay = &data->mDelay;
  } else if (const SLdrFSMEditorTriggerWithReal32Data* other =
                 SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties)) {
    delay = &other->mValue;
  } else {
    return false;
  }
  return mStateMachine->GetActualCurrentState().GetTime() >= *delay;
}

bool CAutoVarFSM::StateDelay_FromGame(CStateManager&, const CFSMProperties&) const {
  const float time = mStateMachine->GetActualCurrentState().GetTime();
  return time >= mStateMachine->GetActualCurrentState().GetFixedDelay();
}

void CAutoVarFSM::AssignFloat(CStateManager&, const CFSMProperties& properties, float) {
  if (properties.IsDataType(FSM_CRC("FloatValueOperation"))) {
    if (const SLdrFSMEditorFloatValueOperation* data = SLdrFSMEditorFloatValueOperation::GetProperties(properties)) {
      const float* const value = mValues.find(data->mVariable);
      SetVar(data->mVariable, Calculate(data->mOperation, value != nullptr ? *value : 0.f, data->mValue));
    }
  } else if (properties.IsDataType(FSM_CRC("FloatVarOperation"))) {
    if (const SLdrFSMEditorFloatVarOperation* data = SLdrFSMEditorFloatVarOperation::GetProperties(properties)) {
      if (const float* const other = mValues.find(data->mOtherVariable)) {
        const float* const value = mValues.find(data->mVariable);
        SetVar(data->mVariable, Calculate(data->mOperation, value != nullptr ? *value : 0.f, *other));
      }
    }
  } else if (properties.IsDataType(FSM_CRC("FloatDataEnumOperation"))) {
    if (const SLdrFSMEditorFloatDataEnumOperation* data = SLdrFSMEditorFloatDataEnumOperation::GetProperties(properties)) {
      const uint id = data->mValue.GetId();
      SetVar(data->mVariable, *reinterpret_cast< const float* >(&id));
    }
  }
}

void CAutoVarFSM::VarAddTimeDelta(CStateManager&, const CFSMProperties& properties, float dt) {
  if (properties.IsDataType(FSM_CRC("AutoVarFunction"))) {
    if (const SLdrFSMEditorAutoVarFunction* data = SLdrFSMEditorAutoVarFunction::GetProperties(properties)) {
      AddToVar(data->mVariable, dt);
    }
  }
}

void CAutoVarFSM::VarSubtractTimeDelta(CStateManager&, const CFSMProperties& properties, float dt) {
  if (properties.IsDataType(FSM_CRC("AutoVarFunction"))) {
    if (const SLdrFSMEditorAutoVarFunction* data = SLdrFSMEditorAutoVarFunction::GetProperties(properties)) {
      AddToVar(data->mVariable, -dt);
    }
  }
}

void CAutoVarFSM::RandomRange(CStateManager&, const CFSMProperties& properties, float) {
  if (properties.IsDataType(FSM_CRC("AutoVarRandomRange"))) {
    if (const SLdrFSMEditorAutoVarRandomRange* data = SLdrFSMEditorAutoVarRandomRange::GetProperties(properties)) {
      SetVar(data->mVariable, data->mWhole ? float(mRandom.RangeI(int(data->mMin), int(data->mMax)))
                                           : mRandom.RangeF(data->mMin, data->mMax));
    }
  } else if (properties.IsDataType(FSM_CRC("RandomRangeVar"))) {
    if (const SLdrFSMEditorRandomRangeVar* data = SLdrFSMEditorRandomRangeVar::GetProperties(properties)) {
      const float* const min = mValues.find(data->mMinVariable);
      const float* const max = mValues.find(data->mMaxVariable);
      if (min != nullptr && max != nullptr) {
        SetVar(data->mVariable,
               data->mWhole ? float(mRandom.RangeI(int(*min), int(*max))) : mRandom.RangeF(*min, *max));
      }
    }
  }
}

void CAutoVarFSM::Trunc(CStateManager&, const CFSMProperties& properties, float) {
  if (properties.IsDataType(FSM_CRC("AutoVarFunction"))) {
    if (const SLdrFSMEditorAutoVarFunction* data = SLdrFSMEditorAutoVarFunction::GetProperties(properties)) {
      if (float* const value = mValues.find(data->mVariable)) {
        *value = float(int(*value));
      }
    }
  }
}

// These three don't look into any menu, they take the value that is meant for when there is none.
void CAutoVarFSM::GetDebugMenuReal(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorGetDebugMenuValue* data = SLdrFSMEditorGetDebugMenuValue::GetProperties(properties)) {
    if (const float* const value = mValues.find(data->mDefaultVariable)) {
      SetVar(data->mVariable, *value);
    }
  }
}

void CAutoVarFSM::GetDebugMenuInt(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorGetDebugMenuValue* data = SLdrFSMEditorGetDebugMenuValue::GetProperties(properties)) {
    if (const float* const value = mValues.find(data->mDefaultVariable)) {
      SetVar(data->mVariable, *value);
    }
  }
}

void CAutoVarFSM::GetDebugMenuBool(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorGetDebugMenuValue* data = SLdrFSMEditorGetDebugMenuValue::GetProperties(properties)) {
    if (const float* const value = mValues.find(data->mDefaultVariable)) {
      SetVar(data->mVariable, __builtin_fabsf(*value) < 0.00001f ? 0.f : 1.f);
    }
  }
}

rstl::optional_object< float > CAutoVarFSM::GetReal32FromVar(uint name) const {
  if (const float* const value = mValues.find(name)) {
    return *value;
  }
  return rstl::optional_object< float >();
}

void CAutoVarFSM::AddMissingReal32Var(uint name, float value) {
  if (!mLocked) {
    mValues.insert(Variables::value_type(name, value));
  }
}

void CAutoVarFSM::OverrideVar(uint name, float value, const CFiniteStateMachineInstance& machine) {
  const CFSMFloatVariable* const variable = GetFSMFloatVar(name, machine);
  if (variable != nullptr && variable->Get_x4()) {
    SetVar(name, value);
  }
}

const CFSMFloatVariable* CAutoVarFSM::GetFSMFloatVar(uint name, const CFiniteStateMachineInstance& machine) const {
  if (const CFiniteStateMachine* const outer = machine.GetStateMachine()) {
    for (const CFSMFloatVariable& variable : outer->GetVariables()) {
      if (variable.GetName().GetValue() == name) {
        return &variable;
      }
    }
  }
  const CFiniteStateMachineInstance::SSubflows subflows = machine.GetSubflows();
  for (long i = 0; i != subflows.mCount; ++i) {
    if (subflows.mItems[i].mInstance != nullptr) {
      if (const CFSMFloatVariable* const variable = GetFSMFloatVar(name, *subflows.mItems[i].mInstance)) {
        return variable;
      }
    }
  }
  return nullptr;
}

const CFSMFloatVariable* CAutoVarFSM::GetFSMFloatVar(uint name, const CFiniteStateMachine* machine) const {
  if (machine == nullptr) {
    return nullptr;
  }
  for (const CFSMFloatVariable& variable : machine->GetVariables()) {
    if (variable.GetName().GetValue() == name) {
      return &variable;
    }
  }
  for (const CFSMSubFlowObject& subflow : machine->GetSubFlows()) {
    if (const CFiniteStateMachine* const inner = subflow.GetSubFlow()) {
      if (const CFSMFloatVariable* const variable = GetFSMFloatVar(name, inner)) {
        return variable;
      }
    }
  }
  return nullptr;
}

void CAutoVarFSM::AddToVar(uint name, float value) {
  if (float* const at = mValues.find(name)) {
    *at += value;
  } else {
    AddMissingReal32Var(name, value);
  }
}

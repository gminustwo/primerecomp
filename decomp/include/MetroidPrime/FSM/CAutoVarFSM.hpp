#pragma once

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/NContainerUtils.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CFSMFloatVariable;
class CFSMProperties;
class CFiniteStateMachine;
class CFiniteStateMachineInstance;
class CStateManager;
class CStringCRC32;

// The numbers a state machine and its sub flows keep for themselves, by the checksums of their names, and what the
// machine's editor offers to do with them.
class CAutoVarFSM {
public:
  inline explicit CAutoVarFSM(CRandom16& random) : mLocked(false), mRandom(random), mStateMachine(nullptr) {}

  void ConnectToStateMachine(CFiniteStateMachineInstance& machine);

  void AddMissingReal32Var(const CStringCRC32& name, float value);
  void AddMissingReal32Var(uint name, float value);
  void SetVar(uint name, float value);
  void AddToVar(uint name, float value);
  void OverrideVar(uint name, float value, const CFiniteStateMachineInstance& machine);
  void ResetVariable(uint name, const CFiniteStateMachineInstance& machine);
  void ResetVariables(const CFiniteStateMachineInstance& machine);
  rstl::optional_object< float > GetReal32FromVar(uint name) const;

private:
  void AddVariablesForFSM(const CFiniteStateMachine* machine);
  const CFSMFloatVariable* GetFSMFloatVar(uint name, const CFiniteStateMachineInstance& machine) const;
  const CFSMFloatVariable* GetFSMFloatVar(uint name, const CFiniteStateMachine* machine) const;

  bool CompareFloat(CStateManager& mgr, const CFSMProperties& properties) const;
  bool StateDelayVar(CStateManager& mgr, const CFSMProperties& properties) const;
  bool StateDelay(CStateManager& mgr, const CFSMProperties& properties) const;
  bool StateDelay_FromGame(CStateManager& mgr, const CFSMProperties& properties) const;

  void AssignFloat(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void VarAddTimeDelta(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void VarSubtractTimeDelta(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void RandomRange(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Trunc(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void GetDebugMenuReal(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void GetDebugMenuInt(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void GetDebugMenuBool(CStateManager& mgr, const CFSMProperties& properties, float dt);

  // The names of the members are guesses.
  typedef NContainerUtils::vector_map< uint, float > Variables;

  Variables mValues;
  Variables mDefaults; // as the machine's file has them
  bool mLocked;        // no more can be added
  CRandom16& mRandom;
  const CFiniteStateMachineInstance* mStateMachine; // the outermost

  friend struct SAutoVarFSMLayout;
};
CHECK_SIZEOF(CAutoVarFSM, 0x38);

struct SAutoVarFSMLayout {
  CHECK_OFFSETOF(CAutoVarFSM, mDefaults, 0x10);
  CHECK_OFFSETOF(CAutoVarFSM, mLocked, 0x20);
  CHECK_OFFSETOF(CAutoVarFSM, mRandom, 0x28);
  CHECK_OFFSETOF(CAutoVarFSM, mStateMachine, 0x30);
};

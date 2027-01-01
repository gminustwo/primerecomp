#pragma once

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/FSM/CAutoVarFSM.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMVariableOverride.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CObjectId;
class CStateManager;

// Loads a state machine and runs it, with its variables and what every machine can ask for.
class CFSMController {
public:
  enum EStartFSM { kSF_Yes, kSF_No }; // names are guesses
  typedef TFunctorR< void, CStateManager&, const float > TPostThinkCallback;
  typedef TSLdrVector< SLdrFSMVariableOverride > VariableOverrides; // the name is a guess

  CFSMController(const CObjectId& machine, CRandom16& random, const CObjectId& area, int version);

  void Initialize(const CObjectId& machine, const CObjectId& area); // does nothing if there is one already
  void InitializeStateMachine(CStateManager& mgr, EStartFSM start);
  void ConnectDefaultFSMUtilities(CFiniteStateMachineInstance& machine);

  void Think(CStateManager& mgr, float dt);
  void ConnectPostThinkCallback(const TPostThinkCallback& callback);
  void DisconnectPostThinkCallback(const TPostThinkCallback& callback); // only if it's this one

  void ResetStateMachine(CStateManager& mgr, const rstl::optional_object< VariableOverrides >& overrides);
  void ResetAndStartStateMachine(CStateManager& mgr, const rstl::optional_object< VariableOverrides >& overrides);
  void ApplyVariableOverrides(const VariableOverrides& overrides);

  // The game inlines these; the names are guesses.
  inline CFiniteStateMachineInstance& StateMachine() { return mStateMachine; }
  inline CAutoVarFSM& Variables() { return mVariables; }
  inline bool IsInitialized() const { return mInitialized; }

private:
  bool Delay(CStateManager& mgr, const CFSMProperties& properties) const;
  bool FixedDelay(CStateManager& mgr, const CFSMProperties& properties) const;
  bool VersionGTE(CStateManager& mgr, const CFSMProperties& properties) const;
  bool VersionLTE(CStateManager& mgr, const CFSMProperties& properties) const;
  bool VersionGT(CStateManager& mgr, const CFSMProperties& properties) const;
  bool VersionLT(CStateManager& mgr, const CFSMProperties& properties) const;
  bool VersionEQ(CStateManager& mgr, const CFSMProperties& properties) const;
  void Wait(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);

  rstl::optional_object< CToken > mToken;
  CFiniteStateMachineInstance mStateMachine;
  CAutoVarFSM mVariables;
  int mVersion; // the name comes from who asks for it
  bool mInitialized;
  TPostThinkCallback mPostThinkCallback;

  friend struct SFSMControllerLayout;
};
CHECK_SIZEOF(CFSMController, 0x2b0);

struct SFSMControllerLayout {
  CHECK_OFFSETOF(CFSMController, mStateMachine, 0x18);
  CHECK_OFFSETOF(CFSMController, mVariables, 0x250);
  CHECK_OFFSETOF(CFSMController, mVersion, 0x288);
  CHECK_OFFSETOF(CFSMController, mInitialized, 0x28c);
  CHECK_OFFSETOF(CFSMController, mPostThinkCallback, 0x290);
};

#pragma once

#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFSMEventObject;
class CFSMFunctionObject;
class CFSMObject;
class CFSMOutput;
class CFSMStateObject;
class CFSMSubFlowObject;
class CFSMTriggerObject;
class CFiniteStateMachine;
class CStateManager;

// What a state is called for. The names are guesses.
enum EFSMStateMsg : int {
  kFSM_Activate,
  kFSM_Update,
  kFSM_Deactivate,
};

// A name and its checksum, made while compiling. The names of these are guesses.
constexpr uint fsm_name_crc(const char* name) {
  uint crc = 0xffffffff;
  for (; *name != '\0'; ++name) {
    crc ^= uchar(*name);
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1) ^ ((crc & 1) != 0 ? 0xedb88320 : 0);
    }
  }
  return crc;
}
template < uint CRC >
struct TFSMNameCRC {
  enum : uint { kValue = CRC };
};
#define FSM_NAME(name) name, TFSMNameCRC< fsm_name_crc(name) >::kValue
#define FSM_CRC(name) uint(TFSMNameCRC< fsm_name_crc(name) >::kValue)

// What a state machine's states, questions and actions are called, and who answers. Without a name it's for all whose
// attached data is of the type in mNameCRC.
struct SFSMStateConnection {
  typedef TFunctorR< void, CStateManager&, const EFSMStateMsg, const CFSMProperties&, const float > TCallback;

  const char* mName;
  uint mNameCRC;
  TCallback mCallback;
};
CHECK_SIZEOF(SFSMStateConnection, 0x30);

struct SFSMSubFlowConnection {
  typedef SFSMStateConnection::TCallback TCallback;

  const char* mName;
  uint mNameCRC;
  TCallback mCallback;
};
CHECK_SIZEOF(SFSMSubFlowConnection, 0x30);

struct SFSMTriggerConnection {
  typedef TFunctorR< bool, CStateManager&, const CFSMProperties& > TCallback;

  const char* mName;
  uint mNameCRC;
  TCallback mCallback;
};
CHECK_SIZEOF(SFSMTriggerConnection, 0x30);

struct SFSMFunctionConnection {
  typedef TFunctorR< void, CStateManager&, const CFSMProperties&, const float > TCallback;

  const char* mName;
  uint mNameCRC;
  TCallback mCallback;
};
CHECK_SIZEOF(SFSMFunctionConnection, 0x30);

// A state machine at work, and those inside it. Names of members, parameters and enum values are guesses.
class CFiniteStateMachineInstance {
public:
  typedef rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > Allocator;

  enum EFindRecursive { kFR_No, kFR_Yes };
  enum EHotSwapMemory { kHSM_Move, kHSM_Keep }; // whether the new one goes where the old one was

  // The one block for everything the machine and those inside it need, and how many nodes there are in all.
  struct SAllocHelper {
    SAllocHelper();
    void Allocate(const rstl::memory_description& memory);
    Allocator GetSharedAllocator();

    rstl::owned_memory_arena_allocator mMemory;
    uint mNumStates;
    uint mNumSubFlows;
    uint mNumFunctions;
    uint mNumTriggers;
  };
  CHECK_SIZEOF(SAllocHelper, 0x30);

  // A sub flow and the machine that is run for it: its own or one swapped in.
  struct SSubflowPtrPair {
    const CFSMSubFlowObject* mObject;
    CFiniteStateMachineInstance* mInstance;

    inline SSubflowPtrPair(const CFSMSubFlowObject* object, CFiniteStateMachineInstance* instance)
    : mObject(object), mInstance(instance) {}
  };
  struct SSubflows {
    const SSubflowPtrPair* mItems;
    long mCount;
  };

  explicit CFiniteStateMachineInstance(CFiniteStateMachineInstance* parent);
  CFiniteStateMachineInstance(CFiniteStateMachineInstance&& other) = default;
  ~CFiniteStateMachineInstance();
  CFiniteStateMachineInstance& operator=(CFiniteStateMachineInstance&& other);

  void SetupFSM(const CFiniteStateMachine* machine);
  void ShutdownFSM(CStateManager& mgr);
  bool ResetFSM(CStateManager& mgr); // whether there is a "Start" to begin from
  bool ResetAndStartFSM(CStateManager& mgr);
  void Update(CStateManager& mgr, float dt);

  void ConnectStates(const SFSMStateConnection* connections, uint count);
  void ConnectState(const SFSMStateConnection& connection);
  void ConnectSubFlows(const SFSMSubFlowConnection* connections, uint count);
  void ConnectSubFlow(const SFSMSubFlowConnection& connection);
  void ConnectTriggers(const SFSMTriggerConnection* connections, uint count);
  void ConnectTrigger(const SFSMTriggerConnection& connection);
  void ConnectFunctions(const SFSMFunctionConnection* connections, uint count);
  void ConnectFunction(const SFSMFunctionConnection& connection);

  int GetEventIndex(const rstl::string& name) const; // -1 when there is none
  int GetEnterJunctionIndex(const rstl::string& name) const;
  bool SetEnterJunction(const rstl::string& name);
  void OnFSMEvent(CStateManager& mgr, float dt, const CFSMObject& event, const rstl::vector< CFSMOutput >& outputs);

  bool IsInitialized() const;
  const CFSMSubFlowObject* GetCurrentSubFlow() const;
  const CFSMStateObject* GetCurrentState() const;
  const CFSMFunctionObject* GetCurrentFunction() const;
  // These four look into the sub flow that is active.
  const char* GetCurrentStateName() const;
  float GetTime() const; // since the state began
  CFiniteStateMachineInstance& ActualCurrentState();
  const CFiniteStateMachineInstance& GetActualCurrentState() const;
  // Null when no function is being called.
  CFiniteStateMachineInstance* ActualCurrentSubflowForFunction();
  const CFiniteStateMachineInstance* GetActualCurrentSubflowForFunction() const;

  SSubflows GetSubflows() const;
  int GetSubflowIndex(const CFiniteStateMachineInstance& parent, const CFiniteStateMachineInstance& subflow) const;
  void GetAllSubflowsByName(const rstl::string& name, rstl::reserved_vector< SSubflowPtrPair*, 16 >& out,
                            EFindRecursive recursive);
  void FindAllSubFlowPtrsByName(const rstl::string& name, rstl::reserved_vector< SSubflowPtrPair*, 16 >& out,
                                EFindRecursive recursive);
  SSubflowPtrPair* FindSubFlowPtrByName(const rstl::string& name, EFindRecursive recursive);

  // Puts another machine in a sub flow's place. False when there is no such sub flow.
  bool HotSwapAndSetupSubFlowByName(CStateManager& mgr, const rstl::string& name, EFindRecursive recursive,
                                    CFiniteStateMachineInstance&& machine);
  bool HotSwapAndSetupSubFlowByName(CStateManager& mgr, const rstl::string& name, EFindRecursive recursive,
                                    CFiniteStateMachineInstance& machine);
  void HotSwapAndSetupSubFlow(CStateManager& mgr, SSubflowPtrPair* subflow, CFiniteStateMachineInstance&& machine);
  void HotSwapAndSetupSubFlow(CStateManager& mgr, SSubflowPtrPair* subflow, CFiniteStateMachineInstance& machine);

  // The game inlines these; the names are guesses.
  inline const CFiniteStateMachine* GetStateMachine() const { return mMachine; }
  inline CFiniteStateMachineInstance* GetParent() const { return mParent; }
  inline void SetParent(CFiniteStateMachineInstance* parent) { mParent = parent; }
  inline float GetFixedDelay() const { return mFixedDelay; }
  inline void SetFixedDelay(float delay) { mFixedDelay = delay; }

private:
  template < typename T >
  using Items = rstl::vector< T, Allocator >;
  template < typename T >
  using Table = Items< rstl::pair< uint, T* > >; // in the order of the numbers

  void RecursiveSetupFSM(const CFiniteStateMachine* machine, SAllocHelper& memory);
  void BuildFunctorLookupTables(SAllocHelper& memory);

  void LeaveCurrentState(CStateManager& mgr, float dt);
  void UpdateFlow(CStateManager& mgr, float dt);
  void ExecuteState(const CFSMStateObject& state, CStateManager& mgr, EFSMStateMsg msg, float dt);
  void ExecuteSubFlow(const CFSMSubFlowObject& subflow, const rstl::string& enterJunction, CStateManager& mgr,
                      EFSMStateMsg msg, float dt);
  bool ExecuteTrigger(const CFSMTriggerObject& trigger, CStateManager& mgr) const;
  void ExecuteFunction(const CFSMFunctionObject& function, CStateManager& mgr, float dt);
  // These say whether another state was entered.
  bool EvaluateOutputs(CStateManager& mgr, float dt, const rstl::vector< CFSMOutput >& outputs);
  bool EvaluateOutput(CStateManager& mgr, float dt, const CFSMOutput& output);
  bool EvaluateExitJunctionOutputs(CStateManager& mgr, float dt, const rstl::vector< CFSMOutput >& outputs,
                                   const rstl::string& exitJunction);

  bool HotSwapAndSetupSubFlowByName_Internal(CStateManager& mgr, const rstl::string& name, EFindRecursive recursive,
                                             CFiniteStateMachineInstance& machine, EHotSwapMemory memory);
  void HotSwapAndSetupSubFlow_Internal(CStateManager& mgr, SSubflowPtrPair* subflow,
                                       CFiniteStateMachineInstance& machine, EHotSwapMemory memory);

  SAllocHelper mMemory;
  const CFiniteStateMachine* mMachine;
  // By the node's index.
  Items< SFSMStateConnection::TCallback > mStateCallbacks;
  Items< SFSMSubFlowConnection::TCallback > mSubFlowCallbacks;
  Items< SFSMFunctionConnection::TCallback > mFunctionCallbacks;
  Items< SFSMTriggerConnection::TCallback > mTriggerCallbacks;
  Items< SSubflowPtrPair > mSubFlowPtrs;
  Items< CFiniteStateMachineInstance > mSubFlows;
  const CFSMObject* mCurrent; // a state, a sub flow or the junction it starts from
  CFiniteStateMachineInstance* mParent;
  const CFSMFunctionObject* mCurrentFunction; // while it's being called
  const CFSMEventObject* mOnSubFlowEnter;
  const CFSMEventObject* mOnSubFlowPreUpdate;
  const CFSMEventObject* mOnSubFlowPostUpdate;
  const CFSMEventObject* mOnSubFlowExit;
  float mTime;
  float mFixedDelay;
  bool mInitialized;
  // By the checksum of the name or by the type of the data: those of the sub flows, too. Only the outermost has them.
  Table< SFSMStateConnection::TCallback > mStatesByName;
  Table< SFSMStateConnection::TCallback > mStatesByData;
  Table< SFSMTriggerConnection::TCallback > mTriggersByName;
  Table< SFSMTriggerConnection::TCallback > mTriggersByData;
  Table< SFSMFunctionConnection::TCallback > mFunctionsByName;

  friend struct SFiniteStateMachineInstanceLayout;
};
CHECK_SIZEOF(CFiniteStateMachineInstance, 0x238);

struct SFiniteStateMachineInstanceLayout {
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mMachine, 0x30);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mStateCallbacks, 0x38);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mSubFlowCallbacks, 0x60);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mFunctionCallbacks, 0x88);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mTriggerCallbacks, 0xb0);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mSubFlowPtrs, 0xd8);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mSubFlows, 0x100);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mCurrent, 0x128);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mParent, 0x130);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mOnSubFlowEnter, 0x140);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mTime, 0x160);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mInitialized, 0x168);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mStatesByName, 0x170);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mStatesByData, 0x198);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mTriggersByName, 0x1c0);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mTriggersByData, 0x1e8);
  CHECK_OFFSETOF(CFiniteStateMachineInstance, mFunctionsByName, 0x210);
};

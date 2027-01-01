#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"

#include "MetroidPrime/FSM/CFSMObject.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"

// The names of what is in here are guesses.
namespace {

// Hands out memory from the stack. Doesn't look whether there is any left.
class CStackAllocator {
public:
  inline explicit CStackAllocator(void* memory) : mMemory(static_cast< uchar* >(memory)), mUsed(0) {}

  template < typename T >
  inline void allocate(T*& out, ulong count) {
    const ulong start = ulong(mMemory) + mUsed;
    const ulong at = (start + alignof(T) - 1) & -ulong(alignof(T));
    mUsed += at - start + count * sizeof(T);
    out = reinterpret_cast< T* >(at);
  }
  template < typename T >
  inline void deallocate(T*) {}

private:
  uchar* mMemory;
  ulong mUsed;
};

template < typename T >
inline bool IsValidIndex(int index, const CFiniteStateMachine* machine, const T& nodes) {
  return index >= 0 && machine != nullptr && index < nodes.size();
}

template < typename Table, typename Callback >
inline void SetCallbacks(Table& table, uint key, const Callback& callback) {
  typedef rstl::pair< uint, Callback* > TItem;
  typename Table::iterator it = rstl::lower_bound(table.begin(), table.end(), key,
                                                  rstl::pair_sorter_finder< TItem, rstl::less< uint > >());
  for (; it != table.end() && it->first == key; ++it) {
    *it->second = Callback(callback);
  }
}

template < typename Table >
inline void SortTable(Table& table) {
  typedef typename Table::value_type TItem;
  rstl::sort(table.begin(), table.end(), rstl::pair_sorter_finder< TItem, rstl::less< uint > >());
}

template < typename Nodes >
inline int FindNode(const Nodes& nodes, const rstl::string& name) {
  for (int i = 0; i < nodes.size(); ++i) {
    if (nodes[i].GetName() == name) {
      return i;
    }
  }
  return -1;
}

} // namespace

CFiniteStateMachineInstance::CFiniteStateMachineInstance(CFiniteStateMachineInstance* parent)
: mMachine(nullptr)
, mCurrent(nullptr)
, mParent(parent)
, mCurrentFunction(nullptr)
, mOnSubFlowEnter(nullptr)
, mOnSubFlowPreUpdate(nullptr)
, mOnSubFlowPostUpdate(nullptr)
, mOnSubFlowExit(nullptr)
, mTime(0.f)
, mFixedDelay(0.f)
, mInitialized(false) {}

CFiniteStateMachineInstance& CFiniteStateMachineInstance::operator=(CFiniteStateMachineInstance&& other) {
  mMachine = other.mMachine;
  mStateCallbacks = rstl::move(other.mStateCallbacks);
  mSubFlowCallbacks = rstl::move(other.mSubFlowCallbacks);
  mFunctionCallbacks = rstl::move(other.mFunctionCallbacks);
  mTriggerCallbacks = rstl::move(other.mTriggerCallbacks);
  mSubFlowPtrs = rstl::move(other.mSubFlowPtrs);
  mSubFlows = rstl::move(other.mSubFlows);
  mCurrent = other.mCurrent;
  mParent = other.mParent;
  mCurrentFunction = other.mCurrentFunction;
  mOnSubFlowEnter = other.mOnSubFlowEnter;
  mOnSubFlowPreUpdate = other.mOnSubFlowPreUpdate;
  mOnSubFlowPostUpdate = other.mOnSubFlowPostUpdate;
  mOnSubFlowExit = other.mOnSubFlowExit;
  mTime = other.mTime;
  mFixedDelay = other.mFixedDelay;
  mInitialized = other.mInitialized;
  mStatesByName = rstl::move(other.mStatesByName);
  mStatesByData = rstl::move(other.mStatesByData);
  mTriggersByName = rstl::move(other.mTriggersByName);
  mTriggersByData = rstl::move(other.mTriggersByData);
  mFunctionsByName = rstl::move(other.mFunctionsByName);
  mMemory = rstl::move(other.mMemory); // last: the old block held all of the above
  return *this;
}

CFiniteStateMachineInstance::~CFiniteStateMachineInstance() = default;

CFiniteStateMachineInstance::SAllocHelper::SAllocHelper()
: mNumStates(0), mNumSubFlows(0), mNumFunctions(0), mNumTriggers(0) {}

void CFiniteStateMachineInstance::SAllocHelper::Allocate(const rstl::memory_description& memory) {
  mMemory = rstl::owned_memory_arena_allocator(memory);
}

CFiniteStateMachineInstance::Allocator CFiniteStateMachineInstance::SAllocHelper::GetSharedAllocator() {
  return Allocator(&mMemory);
}

void CFiniteStateMachineInstance::SetupFSM(const CFiniteStateMachine* machine) {
  rstl::reserved_vector< const CFiniteStateMachine*, 16 > machines;
  machines.push_back(machine);
  do {
    const CFiniteStateMachine* const next = machines.back();
    machines.pop_back();
    for (const CFSMSubFlowObject& subflow : next->GetSubFlows()) {
      machines.push_back(subflow.GetSubFlow());
    }
    mMemory.mNumTriggers += next->GetTriggers().size();
    mMemory.mNumStates += next->GetStates().size();
    mMemory.mNumSubFlows += next->GetSubFlows().size();
    mMemory.mNumFunctions += next->GetFunctions().size();
  } while (!machines.empty());

  typedef rstl::memory_description Memory;
  mMemory.Allocate(rstl::calc_memory_size({
      Memory::of< SFSMTriggerConnection::TCallback >(mMemory.mNumTriggers),
      Memory::of< SFSMStateConnection::TCallback >(mMemory.mNumStates),
      Memory::of< SFSMSubFlowConnection::TCallback >(mMemory.mNumSubFlows),
      Memory::of< SFSMFunctionConnection::TCallback >(mMemory.mNumFunctions),
      Memory::of< SSubflowPtrPair >(mMemory.mNumSubFlows),
      Memory::of< CFiniteStateMachineInstance >(mMemory.mNumSubFlows),
      Memory::of< SSubflowPtrPair >(mMemory.mNumSubFlows), // twice
      Memory::of< rstl::pair< uint, SFSMStateConnection::TCallback* > >(mMemory.mNumStates),
      Memory::of< rstl::pair< uint, SFSMStateConnection::TCallback* > >(mMemory.mNumStates),
      Memory::of< rstl::pair< uint, SFSMTriggerConnection::TCallback* > >(mMemory.mNumTriggers),
      Memory::of< rstl::pair< uint, SFSMTriggerConnection::TCallback* > >(mMemory.mNumTriggers),
      Memory::of< rstl::pair< uint, SFSMFunctionConnection::TCallback* > >(mMemory.mNumFunctions),
  }));
  if (mMachine == nullptr) {
    RecursiveSetupFSM(machine, mMemory);
    BuildFunctorLookupTables(mMemory);
  }
}

void CFiniteStateMachineInstance::RecursiveSetupFSM(const CFiniteStateMachine* machine, SAllocHelper& memory) {
  mMachine = machine;
  mTriggerCallbacks = Items< SFSMTriggerConnection::TCallback >(memory.GetSharedAllocator());
  mTriggerCallbacks.resize(machine->GetTriggers().size());
  mStateCallbacks = Items< SFSMStateConnection::TCallback >(memory.GetSharedAllocator());
  mStateCallbacks.resize(machine->GetStates().size());
  mSubFlowCallbacks = Items< SFSMSubFlowConnection::TCallback >(memory.GetSharedAllocator());
  mSubFlowCallbacks.resize(machine->GetSubFlows().size());
  mFunctionCallbacks = Items< SFSMFunctionConnection::TCallback >(memory.GetSharedAllocator());
  mFunctionCallbacks.resize(machine->GetFunctions().size());

  mSubFlowPtrs = Items< SSubflowPtrPair >(memory.GetSharedAllocator());
  mSubFlowPtrs.reserve(machine->GetSubFlows().size());
  mSubFlows = Items< CFiniteStateMachineInstance >(memory.GetSharedAllocator());
  mSubFlows.reserve(machine->GetSubFlows().size());
  for (const CFSMSubFlowObject& subflow : machine->GetSubFlows()) {
    mSubFlows.emplace_back(this);
    mSubFlows.back().RecursiveSetupFSM(subflow.GetSubFlow(), memory);
    mSubFlowPtrs.push_back(SSubflowPtrPair(&subflow, &mSubFlows.back()));
  }

  int event = GetEventIndex(rstl::string_l("OnSubFlowEnter"));
  if (event != -1) {
    mOnSubFlowEnter = &machine->GetEvents()[event];
  }
  event = GetEventIndex(rstl::string_l("OnSubFlowPreUpdate"));
  if (event != -1) {
    mOnSubFlowPreUpdate = &machine->GetEvents()[event];
  }
  event = GetEventIndex(rstl::string_l("OnSubFlowPostUpdate"));
  if (event != -1) {
    mOnSubFlowPostUpdate = &machine->GetEvents()[event];
  }
  event = GetEventIndex(rstl::string_l("OnSubFlowExit"));
  if (event != -1) {
    mOnSubFlowExit = &machine->GetEvents()[event];
  }
  mInitialized = true;
}

void CFiniteStateMachineInstance::BuildFunctorLookupTables(SAllocHelper& memory) {
  mStatesByName = Table< SFSMStateConnection::TCallback >(memory.GetSharedAllocator());
  mStatesByName.reserve(memory.mNumStates);
  mStatesByData = Table< SFSMStateConnection::TCallback >(memory.GetSharedAllocator());
  mStatesByData.reserve(memory.mNumStates);
  mTriggersByName = Table< SFSMTriggerConnection::TCallback >(memory.GetSharedAllocator());
  mTriggersByName.reserve(memory.mNumTriggers);
  mTriggersByData = Table< SFSMTriggerConnection::TCallback >(memory.GetSharedAllocator());
  mTriggersByData.reserve(memory.mNumTriggers);
  mFunctionsByName = Table< SFSMFunctionConnection::TCallback >(memory.GetSharedAllocator());
  mFunctionsByName.reserve(memory.mNumFunctions);

  const uint most = memory.mNumSubFlows + 1;
  rstl::vector< CFiniteStateMachineInstance*, CStackAllocator > machines(
      CStackAllocator(__builtin_alloca(most * sizeof(CFiniteStateMachineInstance*))));
  machines.reserve(most);
  machines.push_back(this);
  do {
    CFiniteStateMachineInstance* const machine = machines.back();
    machines.pop_back();
    for (const SSubflowPtrPair& subflow : machine->mSubFlowPtrs) {
      machines.push_back(subflow.mInstance);
    }

    const CFiniteStateMachine::Nodes< CFSMStateObject >& states = machine->mMachine->GetStates();
    for (int i = 0; i < states.size(); ++i) {
      mStatesByName.emplace_back(states[i].GetNameCRC().GetValue(), &machine->mStateCallbacks[i]);
      if (states[i].GetProperties().GetDataTypeCRC32() != uint(-1)) {
        mStatesByData.emplace_back(states[i].GetProperties().GetDataTypeCRC32(), &machine->mStateCallbacks[i]);
      }
    }
    const CFiniteStateMachine::Nodes< CFSMTriggerObject >& triggers = machine->mMachine->GetTriggers();
    for (int i = 0; i < triggers.size(); ++i) {
      mTriggersByName.emplace_back(triggers[i].GetNameCRC().GetValue(), &machine->mTriggerCallbacks[i]);
      if (triggers[i].GetProperties().GetDataTypeCRC32() != uint(-1)) {
        mTriggersByData.emplace_back(triggers[i].GetProperties().GetDataTypeCRC32(),
                                     &machine->mTriggerCallbacks[i]);
      }
    }
    const CFiniteStateMachine::Nodes< CFSMFunctionObject >& functions = machine->mMachine->GetFunctions();
    for (int i = 0; i < functions.size(); ++i) {
      mFunctionsByName.emplace_back(functions[i].GetNameCRC().GetValue(), &machine->mFunctionCallbacks[i]);
    }
  } while (!machines.empty());

  SortTable(mStatesByName);
  SortTable(mStatesByData);
  SortTable(mTriggersByName);
  SortTable(mTriggersByData);
  SortTable(mFunctionsByName);
}

int CFiniteStateMachineInstance::GetEventIndex(const rstl::string& name) const {
  return mMachine != nullptr ? FindNode(mMachine->GetEvents(), name) : -1;
}

void CFiniteStateMachineInstance::ShutdownFSM(CStateManager& mgr) {
  LeaveCurrentState(mgr, 0.f);
  mCurrent = nullptr;
  mMachine = nullptr;
  mInitialized = false;
  mStateCallbacks.clear();
  mSubFlowCallbacks.clear();
  mTriggerCallbacks.clear();
  mFunctionCallbacks.clear();
  mSubFlowPtrs.clear();
}

void CFiniteStateMachineInstance::LeaveCurrentState(CStateManager& mgr, float dt) {
  if (mCurrent != nullptr) {
    if (const CFSMStateObject* const state = GetCurrentState()) {
      EvaluateOutputs(mgr, dt, state->GetStateOutputs(kFSO_Exit));
      ExecuteState(*state, mgr, kFSM_Deactivate, 0.f);
    }
    if (const CFSMSubFlowObject* const subflow = GetCurrentSubFlow()) {
      ExecuteSubFlow(*subflow, rstl::string_l(""), mgr, kFSM_Deactivate, dt);
    }
  }
  mCurrent = nullptr;
}

void CFiniteStateMachineInstance::ConnectStates(const SFSMStateConnection* connections, uint count) {
  for (uint i = 0; i < count; ++i) {
    ConnectState(connections[i]);
  }
}

void CFiniteStateMachineInstance::ConnectState(const SFSMStateConnection& connection) {
  if (mMachine == nullptr) {
    return;
  }
  if (connection.mName == nullptr) {
    SetCallbacks(mStatesByData, connection.mNameCRC, connection.mCallback);
  } else {
    SetCallbacks(mStatesByName, connection.mNameCRC, connection.mCallback);
  }
}

void CFiniteStateMachineInstance::ConnectSubFlows(const SFSMSubFlowConnection* connections, uint count) {
  for (int i = 0; i < mSubFlowPtrs.size(); ++i) {
    mSubFlowPtrs[i].mInstance->ConnectSubFlows(connections, count);
  }
  for (uint i = 0; i < count; ++i) {
    ConnectSubFlow(connections[i]);
  }
}

void CFiniteStateMachineInstance::ConnectSubFlow(const SFSMSubFlowConnection& connection) {
  if (mMachine == nullptr) {
    return;
  }
  const CFiniteStateMachine::Nodes< CFSMSubFlowObject >& subflows = mMachine->GetSubFlows();
  if (connection.mName == nullptr) {
    for (int i = 0; i < subflows.size(); ++i) {
      if (subflows[i].GetProperties().IsDataType(connection.mNameCRC)) {
        mSubFlowCallbacks[i] = connection.mCallback;
      }
    }
  } else {
    const uint crc = connection.mNameCRC;
    for (int i = 0; i < subflows.size(); ++i) {
      if (subflows[i].GetNameCRC().GetValue() == crc) {
        mSubFlowCallbacks[i] = connection.mCallback;
      }
    }
  }
}

void CFiniteStateMachineInstance::ConnectTriggers(const SFSMTriggerConnection* connections, uint count) {
  for (uint i = 0; i < count; ++i) {
    ConnectTrigger(connections[i]);
  }
}

void CFiniteStateMachineInstance::ConnectTrigger(const SFSMTriggerConnection& connection) {
  if (mMachine == nullptr) {
    return;
  }
  if (connection.mName == nullptr) {
    SetCallbacks(mTriggersByData, connection.mNameCRC, connection.mCallback);
  } else {
    SetCallbacks(mTriggersByName, connection.mNameCRC, connection.mCallback);
  }
}

void CFiniteStateMachineInstance::ConnectFunctions(const SFSMFunctionConnection* connections, uint count) {
  for (uint i = 0; i < count; ++i) {
    ConnectFunction(connections[i]);
  }
}

void CFiniteStateMachineInstance::ConnectFunction(const SFSMFunctionConnection& connection) {
  if (mMachine == nullptr) {
    return;
  }
  if (connection.mName == nullptr) {
    for (int i = 0; i < mSubFlowPtrs.size(); ++i) {
      mSubFlowPtrs[i].mInstance->ConnectFunction(connection);
    }
    const CFiniteStateMachine::Nodes< CFSMFunctionObject >& functions = mMachine->GetFunctions();
    for (int i = 0; i < functions.size(); ++i) {
      if (functions[i].GetProperties().IsDataType(connection.mNameCRC)) {
        mFunctionCallbacks[i] = connection.mCallback;
      }
    }
  } else {
    SetCallbacks(mFunctionsByName, connection.mNameCRC, connection.mCallback);
  }
}

bool CFiniteStateMachineInstance::ResetFSM(CStateManager& mgr) {
  if (mCurrent != nullptr) {
    if (const CFSMStateObject* const state = GetCurrentState()) {
      EvaluateOutputs(mgr, 0.f, state->GetStateOutputs(kFSO_Exit));
      ExecuteState(*state, mgr, kFSM_Deactivate, 0.f);
    } else if (const CFSMSubFlowObject* const subflow = GetCurrentSubFlow()) {
      ExecuteSubFlow(*subflow, rstl::string_l(""), mgr, kFSM_Deactivate, 0.f);
    }
  }
  return SetEnterJunction(rstl::string_l("Start"));
}

const CFSMSubFlowObject* CFiniteStateMachineInstance::GetCurrentSubFlow() const {
  return mCurrent != nullptr && mCurrent->GetType() == CFSMObject::kT_SubFlow
             ? static_cast< const CFSMSubFlowObject* >(mCurrent)
             : nullptr;
}

void CFiniteStateMachineInstance::ExecuteSubFlow(const CFSMSubFlowObject& subflow, const rstl::string& enterJunction,
                                                 CStateManager& mgr, EFSMStateMsg msg, float dt) {
  const int index = subflow.GetIndex();
  if (index == -1 || mMachine == nullptr) {
    return;
  }
  CFiniteStateMachineInstance& machine = *mSubFlowPtrs[index].mInstance;
  const SFSMSubFlowConnection::TCallback& callback = mSubFlowCallbacks[index];
  switch (msg) {
  case kFSM_Activate:
    mCurrent = &subflow;
    mTime = 0.f;
    if (callback) {
      callback(mgr, kFSM_Activate, subflow.GetProperties(), dt);
    }
    if (const CFSMEventObject* const event = machine.mOnSubFlowEnter) {
      machine.OnFSMEvent(mgr, dt, *event, event->GetOutputs());
    }
    EvaluateOutputs(mgr, dt, subflow.GetStateOutputs(kFSO_Enter));
    if (machine.SetEnterJunction(enterJunction)) {
      machine.UpdateFlow(mgr, dt);
    }
    break;
  case kFSM_Update:
    if (callback) {
      callback(mgr, kFSM_Update, subflow.GetProperties(), dt);
    }
    EvaluateOutputs(mgr, dt, subflow.GetStateOutputs(kFSO_PreUpdate));
    machine.Update(mgr, dt);
    EvaluateOutputs(mgr, dt, subflow.GetStateOutputs(kFSO_PostUpdate));
    break;
  case kFSM_Deactivate:
    machine.LeaveCurrentState(mgr, dt);
    if (const CFSMEventObject* const event = machine.mOnSubFlowExit) {
      machine.OnFSMEvent(mgr, dt, *event, event->GetOutputs());
    }
    EvaluateOutputs(mgr, dt, subflow.GetStateOutputs(kFSO_Exit));
    if (callback) {
      callback(mgr, kFSM_Deactivate, subflow.GetProperties(), dt);
    }
    break;
  }
}

const CFSMStateObject* CFiniteStateMachineInstance::GetCurrentState() const {
  return mCurrent != nullptr && mCurrent->GetType() == CFSMObject::kT_State
             ? static_cast< const CFSMStateObject* >(mCurrent)
             : nullptr;
}

void CFiniteStateMachineInstance::OnFSMEvent(CStateManager& mgr, float dt, const CFSMObject&,
                                             const rstl::vector< CFSMOutput >& outputs) {
  EvaluateOutputs(mgr, dt, outputs);
}

void CFiniteStateMachineInstance::ExecuteState(const CFSMStateObject& state, CStateManager& mgr, EFSMStateMsg msg,
                                               float dt) {
  if (msg == kFSM_Activate) {
    mCurrent = &state;
    mTime = 0.f;
  }
  const int index = state.GetIndex();
  if (index >= 0 && mMachine != nullptr && index < mMachine->GetStates().size()) {
    const SFSMStateConnection::TCallback& callback = mStateCallbacks[index];
    if (callback) {
      callback(mgr, msg, state.GetProperties(), dt);
    }
  }
}

bool CFiniteStateMachineInstance::SetEnterJunction(const rstl::string& name) {
  const int index = GetEnterJunctionIndex(name);
  if (index == -1) {
    return false;
  }
  mCurrent = &mMachine->GetEnterJunctions()[index];
  return true;
}

bool CFiniteStateMachineInstance::ResetAndStartFSM(CStateManager& mgr) {
  if (ResetFSM(mgr)) {
    UpdateFlow(mgr, 0.f);
    return true;
  }
  return false;
}

void CFiniteStateMachineInstance::UpdateFlow(CStateManager& mgr, float dt) {
  if (mCurrent == nullptr) {
    return;
  }
  switch (mCurrent->GetType()) {
  case CFSMObject::kT_State:
  case CFSMObject::kT_EnterJunction:
    EvaluateOutputs(mgr, dt, mCurrent->GetOutputs());
    if (const CFSMStateObject* const state = GetCurrentState()) {
      EvaluateOutputs(mgr, dt, state->GetStateOutputs(kFSO_PreUpdate));
      ExecuteState(*state, mgr, kFSM_Update, dt);
      EvaluateOutputs(mgr, dt, state->GetStateOutputs(kFSO_PostUpdate));
    }
    break;
  case CFSMObject::kT_SubFlow:
    EvaluateOutputs(mgr, dt, mCurrent->GetOutputs());
    if (const CFSMSubFlowObject* const subflow = GetCurrentSubFlow()) {
      ExecuteSubFlow(*subflow, rstl::string_l(""), mgr, kFSM_Update, dt);
    }
    break;
  default:
    break;
  }
}

void CFiniteStateMachineInstance::GetAllSubflowsByName(const rstl::string& name,
                                                       rstl::reserved_vector< SSubflowPtrPair*, 16 >& out,
                                                       EFindRecursive recursive) {
  FindAllSubFlowPtrsByName(name, out, recursive);
}

void CFiniteStateMachineInstance::FindAllSubFlowPtrsByName(const rstl::string& name,
                                                           rstl::reserved_vector< SSubflowPtrPair*, 16 >& out,
                                                           EFindRecursive recursive) {
  for (SSubflowPtrPair& subflow : mSubFlowPtrs) {
    if (subflow.mObject != nullptr && subflow.mObject->GetName() == name && out.size() < out.capacity()) {
      out.push_back(&subflow);
    }
    if (recursive == kFR_Yes) {
      subflow.mInstance->FindAllSubFlowPtrsByName(name, out, kFR_Yes);
    }
  }
}

CFiniteStateMachineInstance::SSubflows CFiniteStateMachineInstance::GetSubflows() const {
  const SSubflows subflows = {mSubFlowPtrs.data(), mSubFlowPtrs.size()};
  return subflows;
}

int CFiniteStateMachineInstance::GetSubflowIndex(const CFiniteStateMachineInstance& parent,
                                                 const CFiniteStateMachineInstance& subflow) const {
  int index = 0;
  for (const SSubflowPtrPair& other : parent.mSubFlowPtrs) {
    if (other.mInstance == &subflow) {
      return index;
    }
    ++index;
  }
  return -1;
}

bool CFiniteStateMachineInstance::HotSwapAndSetupSubFlowByName(CStateManager& mgr, const rstl::string& name,
                                                               EFindRecursive recursive,
                                                               CFiniteStateMachineInstance&& machine) {
  return HotSwapAndSetupSubFlowByName_Internal(mgr, name, recursive, machine, kHSM_Move);
}

bool CFiniteStateMachineInstance::HotSwapAndSetupSubFlowByName_Internal(CStateManager& mgr, const rstl::string& name,
                                                                        EFindRecursive recursive,
                                                                        CFiniteStateMachineInstance& machine,
                                                                        EHotSwapMemory memory) {
  if (mMachine == nullptr) {
    return false;
  }
  SSubflowPtrPair* const subflow = FindSubFlowPtrByName(name, recursive);
  if (subflow == nullptr) {
    return false;
  }
  HotSwapAndSetupSubFlow_Internal(mgr, subflow, machine, memory);
  return true;
}

void CFiniteStateMachineInstance::HotSwapAndSetupSubFlow(CStateManager& mgr, SSubflowPtrPair* subflow,
                                                         CFiniteStateMachineInstance&& machine) {
  HotSwapAndSetupSubFlow_Internal(mgr, subflow, machine, kHSM_Move);
}

void CFiniteStateMachineInstance::HotSwapAndSetupSubFlow_Internal(CStateManager& mgr, SSubflowPtrPair* subflow,
                                                                  CFiniteStateMachineInstance& machine,
                                                                  EHotSwapMemory memory) {
  CFiniteStateMachineInstance* added = &machine;
  const CFSMSubFlowObject* const object = subflow->mObject;
  CFiniteStateMachineInstance* const parent = subflow->mInstance->mParent;
  if (memory == kHSM_Move) {
    const int index = GetSubflowIndex(*parent, *subflow->mInstance);
    if (index == -1) {
      return;
    }
    parent->mSubFlows[index] = static_cast< CFiniteStateMachineInstance&& >(machine);
    added = &parent->mSubFlows[index];
    for (CFiniteStateMachineInstance& inner : added->mSubFlows) {
      inner.mParent = added;
    }
  }
  const CFSMSubFlowObject* const current = parent != nullptr ? parent->GetCurrentSubFlow() : nullptr;
  if (current != nullptr && current == object) {
    subflow->mInstance->ResetFSM(mgr);
    added->mParent = parent;
    subflow->mInstance = added;
    added->ResetAndStartFSM(mgr);
  } else {
    added->mParent = parent;
    subflow->mInstance = added;
  }
}

bool CFiniteStateMachineInstance::HotSwapAndSetupSubFlowByName(CStateManager& mgr, const rstl::string& name,
                                                               EFindRecursive recursive,
                                                               CFiniteStateMachineInstance& machine) {
  return HotSwapAndSetupSubFlowByName_Internal(mgr, name, recursive, machine, kHSM_Keep);
}

void CFiniteStateMachineInstance::HotSwapAndSetupSubFlow(CStateManager& mgr, SSubflowPtrPair* subflow,
                                                         CFiniteStateMachineInstance& machine) {
  HotSwapAndSetupSubFlow_Internal(mgr, subflow, machine, kHSM_Keep);
}

CFiniteStateMachineInstance::SSubflowPtrPair*
CFiniteStateMachineInstance::FindSubFlowPtrByName(const rstl::string& name, EFindRecursive recursive) {
  for (SSubflowPtrPair& subflow : mSubFlowPtrs) {
    if (subflow.mObject != nullptr && subflow.mObject->GetName() == name) {
      return &subflow;
    }
  }
  if (recursive == kFR_Yes) {
    for (SSubflowPtrPair& subflow : mSubFlowPtrs) {
      if (SSubflowPtrPair* const found = subflow.mInstance->FindSubFlowPtrByName(name, kFR_Yes)) {
        return found;
      }
    }
  }
  return nullptr;
}

int CFiniteStateMachineInstance::GetEnterJunctionIndex(const rstl::string& name) const {
  return mMachine != nullptr ? FindNode(mMachine->GetEnterJunctions(), name) : -1;
}

bool CFiniteStateMachineInstance::EvaluateOutputs(CStateManager& mgr, float dt,
                                                  const rstl::vector< CFSMOutput >& outputs) {
  for (int i = 0; i < outputs.size(); ++i) {
    // Those of a sub flow that are for one of its exits wait for that.
    if (outputs[i].GetExitJunction().empty() && EvaluateOutput(mgr, dt, outputs[i])) {
      return true;
    }
  }
  return false;
}

bool CFiniteStateMachineInstance::EvaluateOutput(CStateManager& mgr, float dt, const CFSMOutput& output) {
  const CFSMObject* const node = mMachine->GetNodeForIndex(output.GetNode());
  switch (node->GetType()) {
  case CFSMObject::kT_State:
    LeaveCurrentState(mgr, dt);
    ExecuteState(*static_cast< const CFSMStateObject* >(node), mgr, kFSM_Activate, 0.f);
    if (const CFSMStateObject* const state = GetCurrentState()) {
      EvaluateOutputs(mgr, 0.f, state->GetStateOutputs(kFSO_Enter));
    }
    return true;
  case CFSMObject::kT_Trigger: {
    const CFSMTriggerObject* const trigger = static_cast< const CFSMTriggerObject* >(node);
    return EvaluateOutputs(mgr, dt, ExecuteTrigger(*trigger, mgr) ? node->GetOutputs() : trigger->GetFalseOutputs());
  }
  case CFSMObject::kT_Function:
    ExecuteFunction(*static_cast< const CFSMFunctionObject* >(node), mgr, dt);
    return EvaluateOutputs(mgr, dt, node->GetOutputs());
  case CFSMObject::kT_SubFlow:
    LeaveCurrentState(mgr, dt);
    ExecuteSubFlow(*static_cast< const CFSMSubFlowObject* >(node), output.GetEnterJunction(), mgr, kFSM_Activate, dt);
    return true;
  case CFSMObject::kT_ExitJunction:
    if (mParent != nullptr) {
      if (const CFSMSubFlowObject* const subflow = mParent->GetCurrentSubFlow()) {
        return mParent->EvaluateExitJunctionOutputs(mgr, dt, subflow->GetOutputs(), node->GetName());
      }
    }
    return false;
  default:
    return false;
  }
}

bool CFiniteStateMachineInstance::ExecuteTrigger(const CFSMTriggerObject& trigger, CStateManager& mgr) const {
  const int index = trigger.GetIndex();
  if (index >= 0 && mMachine != nullptr && index < mMachine->GetTriggers().size()) {
    const SFSMTriggerConnection::TCallback& callback = mTriggerCallbacks[index];
    const bool inverted = trigger.IsInverted();
    return inverted != (callback ? callback(mgr, trigger.GetProperties()) : false);
  }
  return false;
}

void CFiniteStateMachineInstance::ExecuteFunction(const CFSMFunctionObject& function, CStateManager& mgr, float dt) {
  const int index = function.GetIndex();
  if (index >= 0 && mMachine != nullptr && index < mMachine->GetFunctions().size()) {
    const SFSMFunctionConnection::TCallback& callback = mFunctionCallbacks[index];
    if (callback) {
      mCurrentFunction = &function;
      callback(mgr, function.GetProperties(), dt);
      mCurrentFunction = nullptr;
    }
  }
}

bool CFiniteStateMachineInstance::EvaluateExitJunctionOutputs(CStateManager& mgr, float dt,
                                                              const rstl::vector< CFSMOutput >& outputs,
                                                              const rstl::string& exitJunction) {
  for (int i = 0; i < outputs.size(); ++i) {
    if (outputs[i].GetExitJunction() == exitJunction && EvaluateOutput(mgr, dt, outputs[i])) {
      return true;
    }
  }
  return false;
}

void CFiniteStateMachineInstance::Update(CStateManager& mgr, float dt) {
  if (mOnSubFlowPreUpdate != nullptr) {
    OnFSMEvent(mgr, dt, *mOnSubFlowPreUpdate, mOnSubFlowPreUpdate->GetOutputs());
  }
  if (mCurrent != nullptr) {
    mTime += dt;
    UpdateFlow(mgr, dt);
  }
  if (mOnSubFlowPostUpdate != nullptr) {
    OnFSMEvent(mgr, dt, *mOnSubFlowPostUpdate, mOnSubFlowPostUpdate->GetOutputs());
  }
}

const char* CFiniteStateMachineInstance::GetCurrentStateName() const {
  if (const CFSMSubFlowObject* const subflow = GetCurrentSubFlow()) {
    return mSubFlowPtrs[subflow->GetIndex()].mInstance->GetCurrentStateName();
  }
  const CFSMStateObject* const state = GetCurrentState();
  return state != nullptr ? state->GetName().data() : nullptr;
}

bool CFiniteStateMachineInstance::IsInitialized() const { return mInitialized; }

float CFiniteStateMachineInstance::GetTime() const {
  if (const CFSMSubFlowObject* const subflow = GetCurrentSubFlow()) {
    return mSubFlowPtrs[subflow->GetIndex()].mInstance->GetTime();
  }
  return mTime;
}

const CFSMFunctionObject* CFiniteStateMachineInstance::GetCurrentFunction() const { return mCurrentFunction; }

CFiniteStateMachineInstance& CFiniteStateMachineInstance::ActualCurrentState() {
  if (const CFSMSubFlowObject* const current = GetCurrentSubFlow()) {
    for (int i = 0; i < mSubFlowPtrs.size(); ++i) {
      if (mSubFlowPtrs[i].mObject == current) {
        return mSubFlowPtrs[i].mInstance->ActualCurrentState();
      }
    }
  }
  return *this;
}

const CFiniteStateMachineInstance& CFiniteStateMachineInstance::GetActualCurrentState() const {
  if (const CFSMSubFlowObject* const current = GetCurrentSubFlow()) {
    for (int i = 0; i < mSubFlowPtrs.size(); ++i) {
      if (mSubFlowPtrs[i].mObject == current) {
        return mSubFlowPtrs[i].mInstance->GetActualCurrentState();
      }
    }
  }
  return *this;
}

CFiniteStateMachineInstance* CFiniteStateMachineInstance::ActualCurrentSubflowForFunction() {
  if (mCurrentFunction != nullptr) {
    return this;
  }
  const CFSMSubFlowObject* const current = GetCurrentSubFlow();
  for (int i = 0; i < mSubFlowPtrs.size(); ++i) {
    if (mSubFlowPtrs[i].mObject == current) {
      return mSubFlowPtrs[i].mInstance->ActualCurrentSubflowForFunction();
    }
  }
  return nullptr;
}

const CFiniteStateMachineInstance* CFiniteStateMachineInstance::GetActualCurrentSubflowForFunction() const {
  if (mCurrentFunction != nullptr) {
    return this;
  }
  const CFSMSubFlowObject* const current = GetCurrentSubFlow();
  for (int i = 0; i < mSubFlowPtrs.size(); ++i) {
    if (mSubFlowPtrs[i].mObject == current) {
      return mSubFlowPtrs[i].mInstance->GetActualCurrentSubflowForFunction();
    }
  }
  return nullptr;
}

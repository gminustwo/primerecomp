#pragma once

#include "MetroidPrime/FSM/CFSMObject.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CObjectId;

// A state machine as it was made in the editor. CFiniteStateMachineInstance runs it.
class CFiniteStateMachine {
public:
  // An object made in the block or on the heap, whichever had room.
  class TSharedPtr {
  public:
    inline TSharedPtr(SLdrAllocator&& allocator, SLdrFSMEditorData* data)
    : mAllocator(rstl::move(allocator)), mData(data) {}
    // A copy doesn't count: the first of them to go takes the object along. The vector never grows, luckily.
    TSharedPtr(const TSharedPtr&) = default;
    inline ~TSharedPtr() {
      mData->~SLdrFSMEditorData();
      mAllocator.deallocate(mData);
    }

  private:
    SLdrAllocator mAllocator;
    SLdrFSMEditorData* mData;
  };
  CHECK_SIZEOF(TSharedPtr, 0x20);

  template < typename T >
  using Nodes = rstl::vector< T, SLdrAllocator >;

  CFiniteStateMachine(CInputStream& in, const CObjectId& requester);
  ~CFiniteStateMachine();

  static uint ResType();
  const CFSMObject* GetNodeForIndex(int index) const; // as in CFSMOutput

  // The names of these are guesses.
  inline const Nodes< CFSMStateObject >& GetStates() const { return mStates; }
  inline const Nodes< CFSMTriggerObject >& GetTriggers() const { return mTriggers; }
  inline const Nodes< CFSMFunctionObject >& GetFunctions() const { return mFunctions; }
  inline const Nodes< CFSMSubFlowObject >& GetSubFlows() const { return mSubFlows; }
  inline const Nodes< CFSMEnterJunctionObject >& GetEnterJunctions() const { return mEnterJunctions; }
  inline const Nodes< CFSMExitJunctionObject >& GetExitJunctions() const { return mExitJunctions; }
  inline const Nodes< CFSMEventObject >& GetEvents() const { return mEvents; }
  inline const Nodes< CFSMFloatVariable >& GetVariables() const { return mVariables; }

private:
  void ReadStates(CInputStream& in);
  void ReadTriggers(CInputStream& in);
  void ReadFunctions(CInputStream& in);
  void ReadSubFlows(CInputStream& in, const CObjectId& requester);
  void ReadEnterJunctions(CInputStream& in);
  void ReadExitJunctions(CInputStream& in);
  void ReadEvents(CInputStream& in);
  void ReadVariables(CInputStream& in);
  const CFSMProperties AllocateAndReadProperties(CInputStream& in);

  rstl::owned_memory_arena_allocator mMemory; // what everything below is in
  Nodes< TSharedPtr > mProperties;
  Nodes< CFSMStateObject > mStates;
  Nodes< CFSMTriggerObject > mTriggers;
  Nodes< CFSMFunctionObject > mFunctions;
  Nodes< CFSMSubFlowObject > mSubFlows;
  Nodes< CFSMEnterJunctionObject > mEnterJunctions;
  Nodes< CFSMExitJunctionObject > mExitJunctions;
  Nodes< CFSMEventObject > mEvents;
  Nodes< CFSMFloatVariable > mVariables;

  friend struct SFiniteStateMachineLayout;
};
CHECK_SIZEOF(CFiniteStateMachine, 0x188);

struct SFiniteStateMachineLayout {
  CHECK_OFFSETOF(CFiniteStateMachine, mProperties, 0x20);
  CHECK_OFFSETOF(CFiniteStateMachine, mStates, 0x48);
  CHECK_OFFSETOF(CFiniteStateMachine, mTriggers, 0x70);
  CHECK_OFFSETOF(CFiniteStateMachine, mFunctions, 0x98);
  CHECK_OFFSETOF(CFiniteStateMachine, mSubFlows, 0xc0);
  CHECK_OFFSETOF(CFiniteStateMachine, mEnterJunctions, 0xe8);
  CHECK_OFFSETOF(CFiniteStateMachine, mExitJunctions, 0x110);
  CHECK_OFFSETOF(CFiniteStateMachine, mEvents, 0x138);
  CHECK_OFFSETOF(CFiniteStateMachine, mVariables, 0x160);
};

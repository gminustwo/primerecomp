#pragma once

#include "nn/os.hpp"
#include "types.h"

class CSynchronizationEvent {
public:
  enum EState { kS_Signaled, kS_Cleared };
  enum EMode { kM_Manual, kM_Automatic }; // whether waiting for it clears it

  CSynchronizationEvent(EState state, EMode mode);
  ~CSynchronizationEvent();

  void Wait();
  bool Wait(uint ms);
  void Signal();
  void Clear();

private:
  nn::os::LightEventType mEvent;
};
CHECK_SIZEOF(CSynchronizationEvent, 0xc);

// One that a CMultiWaitEvent can wait for.
class CMultiWaitSynchronizationEvent {
public:
  enum EState { kS_Signaled, kS_Cleared };
  enum EMode { kM_Manual, kM_Automatic };

  CMultiWaitSynchronizationEvent(EState state, EMode mode);
  ~CMultiWaitSynchronizationEvent();

  void Wait();
  bool Wait(uint ms);
  void Signal();
  void Clear();

private:
  friend class CMultiWaitEvent;

  nn::os::EventType mEvent;
};
CHECK_SIZEOF(CMultiWaitSynchronizationEvent, 0x28);

// Up to two events, whichever comes first.
class CMultiWaitEvent {
public:
  CMultiWaitEvent();
  ~CMultiWaitEvent();

  void AddEvent(CMultiWaitSynchronizationEvent& event);
  // Which event it was; null when time ran out.
  CMultiWaitSynchronizationEvent* WaitAny();
  CMultiWaitSynchronizationEvent* TimedWaitAny(uint ms);
  CMultiWaitSynchronizationEvent* TryWaitAny();

private:
  enum { kMaxEvents = 2 };

  inline CMultiWaitSynchronizationEvent* TakeEvent(const nn::os::MultiWaitHolderType* holder);

  uint mCount;
  nn::os::MultiWaitHolderType mHolders[kMaxEvents];
  nn::os::MultiWaitType mMultiWait;
};
CHECK_SIZEOF(CMultiWaitEvent, 0x98);

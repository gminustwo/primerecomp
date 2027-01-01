#include "Kyoto/Threads/CSynchronizationEvent.hpp"

CSynchronizationEvent::CSynchronizationEvent(EState state, EMode mode) : mEvent() {
  nn::os::InitializeLightEvent(&mEvent, state == kS_Signaled, nn::os::EventClearMode(mode != kM_Manual));
}

CSynchronizationEvent::~CSynchronizationEvent() { nn::os::FinalizeLightEvent(&mEvent); }

void CSynchronizationEvent::Wait() { nn::os::WaitLightEvent(&mEvent); }

bool CSynchronizationEvent::Wait(uint ms) {
  return nn::os::TimedWaitLightEvent(&mEvent, nn::TimeSpan::FromMilliSeconds(ms));
}

void CSynchronizationEvent::Signal() { nn::os::SignalLightEvent(&mEvent); }

void CSynchronizationEvent::Clear() { nn::os::ClearLightEvent(&mEvent); }

CMultiWaitSynchronizationEvent::CMultiWaitSynchronizationEvent(EState state, EMode mode) : mEvent() {
  nn::os::InitializeEvent(&mEvent, state == kS_Signaled, nn::os::EventClearMode(mode != kM_Manual));
}

CMultiWaitSynchronizationEvent::~CMultiWaitSynchronizationEvent() {
  nn::os::FinalizeEvent(&mEvent);
}

void CMultiWaitSynchronizationEvent::Wait() { nn::os::WaitEvent(&mEvent); }

bool CMultiWaitSynchronizationEvent::Wait(uint ms) {
  return nn::os::TimedWaitEvent(&mEvent, nn::TimeSpan::FromMilliSeconds(ms));
}

void CMultiWaitSynchronizationEvent::Signal() { nn::os::SignalEvent(&mEvent); }

void CMultiWaitSynchronizationEvent::Clear() { nn::os::ClearEvent(&mEvent); }

CMultiWaitEvent::CMultiWaitEvent() : mCount(0) { nn::os::InitializeMultiWait(&mMultiWait); }

CMultiWaitEvent::~CMultiWaitEvent() {
  nn::os::UnlinkAllMultiWaitHolder(&mMultiWait);
  for (uint i = 0; i < mCount; ++i) {
    nn::os::FinalizeMultiWaitHolder(&mHolders[i]);
  }
  mCount = 0;
  nn::os::FinalizeMultiWait(&mMultiWait);
}

void CMultiWaitEvent::AddEvent(CMultiWaitSynchronizationEvent& event) {
  nn::os::InitializeMultiWaitHolder(&mHolders[mCount], &event.mEvent);
  nn::os::SetMultiWaitHolderUserData(&mHolders[mCount], reinterpret_cast< ulong >(&event));
  nn::os::LinkMultiWaitHolder(&mMultiWait, &mHolders[mCount]);
  ++mCount;
}

// Waiting only says that an event was signaled: another thread may have been faster in taking it.
inline CMultiWaitSynchronizationEvent*
CMultiWaitEvent::TakeEvent(const nn::os::MultiWaitHolderType* holder) {
  for (uint i = 0; i < mCount; ++i) {
    if (holder == &mHolders[i]) {
      CMultiWaitSynchronizationEvent* event = reinterpret_cast< CMultiWaitSynchronizationEvent* >(
          nn::os::GetMultiWaitHolderUserData(holder));
      return nn::os::TryWaitEvent(&event->mEvent) ? event : nullptr;
    }
  }
  return nullptr;
}

CMultiWaitSynchronizationEvent* CMultiWaitEvent::WaitAny() {
  CMultiWaitSynchronizationEvent* event = nullptr;
  while (event == nullptr) {
    const nn::os::MultiWaitHolderType* holder = nn::os::WaitAny(&mMultiWait);
    if (holder == nullptr) {
      return nullptr;
    }
    event = TakeEvent(holder);
  }
  return event;
}

CMultiWaitSynchronizationEvent* CMultiWaitEvent::TimedWaitAny(uint ms) {
  CMultiWaitSynchronizationEvent* event = nullptr;
  while (event == nullptr) {
    const nn::os::MultiWaitHolderType* holder =
        nn::os::TimedWaitAny(&mMultiWait, nn::TimeSpan::FromMilliSeconds(ms));
    if (holder == nullptr) {
      return nullptr;
    }
    event = TakeEvent(holder);
  }
  return event;
}

CMultiWaitSynchronizationEvent* CMultiWaitEvent::TryWaitAny() {
  CMultiWaitSynchronizationEvent* event = nullptr;
  while (event == nullptr) {
    const nn::os::MultiWaitHolderType* holder = nn::os::TryWaitAny(&mMultiWait);
    if (holder == nullptr) {
      return nullptr;
    }
    event = TakeEvent(holder);
  }
  return event;
}

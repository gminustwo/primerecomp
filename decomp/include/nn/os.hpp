#pragma once

#include "types.h"

// The few functions of the console's system library the engine calls directly.
namespace nn {

class Result {
public:
  inline bool IsSuccess() const { return mValue == 0; }
  inline bool IsFailure() const { return mValue != 0; }
  inline uint GetDescription() const { return mValue >> 9 & 0x1fff; }

private:
  uint mValue;
};

namespace result {
namespace detail {
[[noreturn]] void OnUnhandledResult(Result result);
}
} // namespace result

class TimeSpan {
public:
  static inline TimeSpan FromNanoSeconds(long ns) {
    TimeSpan result;
    result.mNanoSeconds = ns;
    return result;
  }
  static inline TimeSpan FromMilliSeconds(long ms) {
    TimeSpan result;
    result.mNanoSeconds = ms * 1000000;
    return result;
  }
  static inline TimeSpan FromSeconds(long seconds) {
    TimeSpan result;
    result.mNanoSeconds = seconds * 1000000000;
    return result;
  }
  inline long GetMilliSeconds() const { return mNanoSeconds / 1000000; }

private:
  long mNanoSeconds;
};

namespace os {

// How the program was started.
int GetHostArgc();
char** GetHostArgv();

// Their sizes are the system's, what is in them is not known.
struct ThreadType { char x0_[0x1c0]; };
struct MutexType { ulong x0_[4]; };
struct BusyMutexType { ulong x0_[3]; };
struct SemaphoreType { ulong x0_[5]; };
struct ReaderWriterLockType { ulong x0_[6]; };
struct ConditionVariableType { ulong x0_; };
struct LightEventType { uint x0_[3]; };
struct EventType { ulong x0_[5]; };
struct MultiWaitType { ulong x0_[2]; };
struct MultiWaitHolderType { ulong x0_[8]; };
enum EventClearMode { EventClearMode_ManualClear, EventClearMode_AutoClear };

ThreadType* GetCurrentThread();
const char* GetThreadNamePointer(const ThreadType* thread);
int GetThreadCurrentPriority(const ThreadType* thread);
Result CreateThread(ThreadType* thread, void (*function)(void*), void* arg, void* stack,
                    size_t stackLen, int priority, int core);
void SetThreadName(ThreadType* thread, const char* name);
void StartThread(ThreadType* thread);
void WaitThread(ThreadType* thread);
void DestroyThread(ThreadType* thread);
int ChangeThreadPriority(ThreadType* thread, int priority);
void YieldThread();
void SleepThread(TimeSpan time);

class Tick {
public:
  inline long GetInt64Value() const { return mValue; }

private:
  long mValue;
};
Tick GetSystemTick();
long GetSystemTickFrequency();
Tick ConvertToTick(TimeSpan time);

void InitializeMutex(MutexType* mutex, bool recursive, int lockLevel);
void FinalizeMutex(MutexType* mutex);
void LockMutex(MutexType* mutex);
void UnlockMutex(MutexType* mutex);
void InitializeBusyMutex(BusyMutexType* mutex);
void FinalizeBusyMutex(BusyMutexType* mutex);
void LockBusyMutex(BusyMutexType* mutex);
void UnlockBusyMutex(BusyMutexType* mutex);
void InitializeSemaphore(SemaphoreType* semaphore, int count, int maxCount);
void FinalizeSemaphore(SemaphoreType* semaphore);
void AcquireSemaphore(SemaphoreType* semaphore);
void ReleaseSemaphore(SemaphoreType* semaphore);
void InitializeReaderWriterLock(ReaderWriterLockType* lock);
void FinalizeReaderWriterLock(ReaderWriterLockType* lock);
void AcquireReadLock(ReaderWriterLockType* lock);
void AcquireWriteLock(ReaderWriterLockType* lock);
bool TryAcquireReadLock(ReaderWriterLockType* lock);
bool TryAcquireWriteLock(ReaderWriterLockType* lock);
void ReleaseReadLock(ReaderWriterLockType* lock);
void ReleaseWriteLock(ReaderWriterLockType* lock);
void InitializeConditionVariable(ConditionVariableType* variable);
void FinalizeConditionVariable(ConditionVariableType* variable);
void WaitConditionVariable(ConditionVariableType* variable, MutexType* mutex);
void SignalConditionVariable(ConditionVariableType* variable);
void BroadcastConditionVariable(ConditionVariableType* variable);

void InitializeLightEvent(LightEventType* event, bool signaled, EventClearMode mode);
void FinalizeLightEvent(LightEventType* event);
void WaitLightEvent(LightEventType* event);
bool TimedWaitLightEvent(LightEventType* event, TimeSpan time);
void SignalLightEvent(LightEventType* event);
void ClearLightEvent(LightEventType* event);
void InitializeEvent(EventType* event, bool signaled, EventClearMode mode);
void FinalizeEvent(EventType* event);
void WaitEvent(EventType* event);
bool TryWaitEvent(EventType* event);
bool TimedWaitEvent(EventType* event, TimeSpan time);
void SignalEvent(EventType* event);
void ClearEvent(EventType* event);

struct TlsSlot { uint x0_; };
Result AllocateTlsSlot(TlsSlot* slot, void (*destructor)(ulong));
void FreeTlsSlot(TlsSlot slot);
void SetTlsValue(TlsSlot slot, ulong value);
ulong GetTlsValue(TlsSlot slot);

void InitializeMultiWait(MultiWaitType* multiWait);
void FinalizeMultiWait(MultiWaitType* multiWait);
void InitializeMultiWaitHolder(MultiWaitHolderType* holder, EventType* event);
void FinalizeMultiWaitHolder(MultiWaitHolderType* holder);
void SetMultiWaitHolderUserData(MultiWaitHolderType* holder, ulong data);
ulong GetMultiWaitHolderUserData(const MultiWaitHolderType* holder);
void LinkMultiWaitHolder(MultiWaitType* multiWait, MultiWaitHolderType* holder);
void UnlinkAllMultiWaitHolder(MultiWaitType* multiWait);
MultiWaitHolderType* WaitAny(MultiWaitType* multiWait);
MultiWaitHolderType* TimedWaitAny(MultiWaitType* multiWait, TimeSpan time);
MultiWaitHolderType* TryWaitAny(MultiWaitType* multiWait);

Result SetMemoryHeapSize(size_t len);
Result AllocateMemoryBlock(size_t* outAddress, size_t len);
void FreeMemoryBlock(size_t address, size_t len);

} // namespace os
} // namespace nn

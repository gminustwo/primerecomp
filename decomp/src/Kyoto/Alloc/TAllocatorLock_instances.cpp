#include "Kyoto/Alloc/TAllocatorLock.hpp"

extern "C" int vsnprintf(char* buf, size_t len, const char* format, __builtin_va_list args);

CHECK_SIZEOF(TNonRecursiveLock, 0x2c0);
CHECK_SIZEOF(TBusyLock, 0x2b8);

// A busy mutex can't be taken twice: whoever is called back has to know that it is held.
struct SLockedEnumeration {
  IAllocatorEnumerate::FEnumCallback mCallback;
  const void* mContext;

  static bool Callback(int heap, const IAllocatorEnumerate::SAllocInfo& info, const void* context) {
    const SLockedEnumeration* self = static_cast< const SLockedEnumeration* >(context);
    IAllocatorEnumerate::SAllocInfo locked = info;
    locked.mFlags |= IAllocatorEnumerate::SAllocInfo::kAIF_Locked;
    return self->mCallback(heap, locked, self->mContext);
  }
};

struct SLockedPrint {
  IAllocatorStatistics::FPrintCallback mPrint;
  const void* mContext;

  static void Callback(int heap, IAllocatorStatistics::EFlag flag, const void* context,
                       const char* format, ...) {
    const SLockedPrint* self = static_cast< const SLockedPrint* >(context);
    char text[1024];
    __builtin_va_list args;
    __builtin_va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    __builtin_va_end(args);
    self->mPrint(heap, IAllocatorStatistics::EFlag(flag | IAllocatorStatistics::kSF_Locked),
                 self->mContext, "%s", text);
  }
};

template <>
int TBusyLock::CLockEnumerate::EnumAllocations(IAllocatorEnumerate::FEnumCallback callback,
                                               const void* context, bool all) const {
  CScopedBusyMutexLock lock(mMutex);
  const SLockedEnumeration locked = {callback, context};
  return mLink->EnumAllocations(SLockedEnumeration::Callback, &locked, all);
}

// The pair's second lock keeps the others out, and the one called back may still get in.
template <>
int TPairLock::CLockEnumerate::EnumAllocations(IAllocatorEnumerate::FEnumCallback callback,
                                               const void* context, bool all) const {
  CScopedWriterLock lock(mMutex.mRWLock);
  return mLink->EnumAllocations(callback, context, all);
}

template <>
void TBusyLock::CLockStatistics::DumpStatistics(IAllocatorStatistics::FPrintCallback print,
                                                const void* context, uint flags) const {
  CScopedBusyMutexLock lock(mMutex);
  const SLockedPrint locked = {print, context};
  mLink->DumpStatistics(SLockedPrint::Callback, &locked, flags);
}

template <>
void TPairLock::CLockStatistics::DumpStatistics(IAllocatorStatistics::FPrintCallback print,
                                                const void* context, uint flags) const {
  CScopedWriterLock lock(mMutex.mRWLock);
  mLink->DumpStatistics(print, context, flags);
}

template class TAllocatorLock< CLightMutex, CScopedLightMutexLock >;
template class TAllocatorLock< CNonRecursiveMutex, CScopedNonRecursiveMutexLock >;
template class TAllocatorLock< CBusyMutex, CScopedBusyMutexLock >;
template class TAllocatorLock< CBusyMutexAndRWLockPair, CScopedBusyMutexAndRWLockPair >;

typedef TAllocatorLock< CNonRecursiveMutex, CScopedNonRecursiveMutexLock > TNonRecursiveLock;
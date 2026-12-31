#pragma once

#include "Kyoto/Alloc/CAllocatorLayer.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "types.h"

// Holds a mutex for as long as it lives.
template < typename Mutex >
class TScopedMutexLock {
public:
  inline explicit TScopedMutexLock(Mutex& mutex) : mMutex(mutex) { mMutex.Lock(); }
  inline ~TScopedMutexLock() { mMutex.Unlock(); }

private:
  Mutex& mMutex;
};
class CScopedLightMutexLock : public TScopedMutexLock< CLightMutex > {
public:
  using TScopedMutexLock::TScopedMutexLock;
};
class CScopedNonRecursiveMutexLock : public TScopedMutexLock< CNonRecursiveMutex > {
public:
  using TScopedMutexLock::TScopedMutexLock;
};
class CScopedBusyMutexLock : public TScopedMutexLock< CBusyMutex > {
public:
  using TScopedMutexLock::TScopedMutexLock;
};

// The one who wants every allocator to stand still takes the first lock for writing.
struct CBusyMutexAndRWLockPair {
  CReaderWriterLock mRWLock;
  CBusyMutex mMutex;
};
CHECK_SIZEOF(CBusyMutexAndRWLockPair, 0x48);

class CScopedBusyMutexAndRWLockPair {
public:
  inline explicit CScopedBusyMutexAndRWLockPair(CBusyMutexAndRWLockPair& pair) : mPair(pair) {
    mPair.mRWLock.AcquireReaderLock();
    mPair.mMutex.Lock();
  }
  inline ~CScopedBusyMutexAndRWLockPair() {
    mPair.mMutex.Unlock();
    mPair.mRWLock.ReleaseReaderLock();
  }

private:
  CBusyMutexAndRWLockPair& mPair;
};

// A layer that lets one thread at a time into the allocator below, through each of its interfaces.
template < typename Mutex, typename Guard >
class TAllocatorLock : public CAllocatorLayer {
public:
  class CLockSecondary : public IAllocator {
  public:
    typedef IAllocator Interface;

    CLockSecondary(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocator* Link(IAllocator* link) {
      mLink = link;
      return this;
    }

    bool Initialize() override {
      Guard lock(mMutex);
      return mLink->Initialize();
    }
    void Startup() override {
      Guard lock(mMutex);
      mLink->Startup();
    }
    void Shutdown() override {
      Guard lock(mMutex);
      mLink->Shutdown();
    }
    void* Alloc(size_t len, size_t align, IAllocator::EHint hint, IAllocator::EScope scope,
                IAllocator::SDebugInfo* info) override {
      Guard lock(mMutex);
      return mLink->Alloc(len, align, hint, scope, info);
    }
    bool Free(void* ptr) override {
      Guard lock(mMutex);
      return mLink->Free(ptr);
    }
    bool Contains(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->Contains(ptr);
    }
    size_t GetSize(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->GetSize(ptr);
    }
    IAllocator::SDebugInfo GetDebugInfo(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->GetDebugInfo(ptr);
    }
    void* Resize(const void* ptr, size_t len, IAllocator::EPosition position) override {
      Guard lock(mMutex);
      return mLink->Resize(ptr, len, position);
    }
    bool ReleaseAll() override {
      Guard lock(mMutex);
      return mLink->ReleaseAll();
    }
    bool QueryInterface(IAllocator::EInterfaceId id, void** out) override {
      Guard lock(mMutex);
      return mLink->QueryInterface(id, out);
    }
    void Think(float dt) override {
      Guard lock(mMutex);
      mLink->Think(dt);
    }
    bool CreateNestedHeap(void* ptr, uint len) override {
      Guard lock(mMutex);
      return mLink->CreateNestedHeap(ptr, len);
    }
    bool CanDestroyNestedHeap() override {
      Guard lock(mMutex);
      return mLink->CanDestroyNestedHeap();
    }
    bool DestroyNestedHeap() override {
      Guard lock(mMutex);
      return mLink->DestroyNestedHeap();
    }
    IAllocator::IMapped* AllocMapped(size_t len, size_t align, IAllocator::EHint hint,
                                     IAllocator::EScope scope, size_t tagLen) override {
      Guard lock(mMutex);
      return mLink->AllocMapped(len, align, hint, scope, tagLen);
    }
    bool FreeMapped(IAllocator::IMapped* mapped) override {
      Guard lock(mMutex);
      return mLink->FreeMapped(mapped);
    }
    void* GetMappedMemAddr(const IAllocator::IMapped* mapped) const override {
      Guard lock(mMutex);
      return mLink->GetMappedMemAddr(mapped);
    }
    size_t GetMappedMemSize(const IAllocator::IMapped* mapped) const override {
      Guard lock(mMutex);
      return mLink->GetMappedMemSize(mapped);
    }
    void* GetMappedTagAddr(const IAllocator::IMapped* mapped) const override {
      Guard lock(mMutex);
      return mLink->GetMappedTagAddr(mapped);
    }
    size_t GetMappedTagSize(const IAllocator::IMapped* mapped) const override {
      Guard lock(mMutex);
      return mLink->GetMappedTagSize(mapped);
    }

  private:
    Mutex& mMutex;
    IAllocator* mLink;
  };

  class CLockContext : public IAllocatorContext {
  public:
    typedef IAllocatorContext Interface;

    CLockContext(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorContext* Link(IAllocatorContext* link) {
      mLink = link;
      return this;
    }

    uint GetCategoryCount(IAllocator::ECategory category) const override {
      Guard lock(mMutex);
      return mLink->GetCategoryCount(category);
    }
    size_t GetCategorySize(IAllocator::ECategory category) const override {
      Guard lock(mMutex);
      return mLink->GetCategorySize(category);
    }
    uint GetHeapCategoryCount(int heap, IAllocator::ECategory category) const override {
      Guard lock(mMutex);
      return mLink->GetHeapCategoryCount(heap, category);
    }
    size_t GetHeapCategorySize(int heap, IAllocator::ECategory category) const override {
      Guard lock(mMutex);
      return mLink->GetHeapCategorySize(heap, category);
    }

  private:
    Mutex& mMutex;
    IAllocatorContext* mLink;
  };

  class CLockEnumerate : public IAllocatorEnumerate {
  public:
    typedef IAllocatorEnumerate Interface;

    CLockEnumerate(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorEnumerate* Link(IAllocatorEnumerate* link) {
      mLink = link;
      return this;
    }

    void SetNoLeak(const void* ptr) const override {
      Guard lock(mMutex);
      mLink->SetNoLeak(ptr);
    }
    void ClrNoLeak(const void* ptr) const override {
      Guard lock(mMutex);
      mLink->ClrNoLeak(ptr);
    }
    bool GetNoLeak(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->GetNoLeak(ptr);
    }
    IAllocatorEnumerate::SAllocInfo GetAllocInfo(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->GetAllocInfo(ptr);
    }
    int EnumAllocations(IAllocatorEnumerate::FEnumCallback callback, const void* context,
                        bool all) const override {
      Guard lock(mMutex);
      return mLink->EnumAllocations(callback, context, all);
    }

  private:
    Mutex& mMutex;
    IAllocatorEnumerate* mLink;
  };

  class CLockExpandable : public IAllocatorExpandable {
  public:
    typedef IAllocatorExpandable Interface;

    CLockExpandable(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorExpandable* Link(IAllocatorExpandable* link) {
      mLink = link;
      return this;
    }

    bool Expand(void* ptr, size_t len) override {
      Guard lock(mMutex);
      return mLink->Expand(ptr, len);
    }
    void* Contract(size_t* len) override {
      Guard lock(mMutex);
      return mLink->Contract(len);
    }
    bool HasExpansions() const override {
      Guard lock(mMutex);
      return mLink->HasExpansions();
    }

  private:
    Mutex& mMutex;
    IAllocatorExpandable* mLink;
  };

  class CLockFailure : public IAllocatorFailure {
  public:
    typedef IAllocatorFailure Interface;

    CLockFailure(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorFailure* Link(IAllocatorFailure* link) {
      mLink = link;
      return this;
    }

    void SetOutOfMemoryCallback(IAllocatorFailure::FOutOfMemoryCallback callback,
                                void* context) override {
      Guard lock(mMutex);
      mLink->SetOutOfMemoryCallback(callback, context);
    }

  private:
    Mutex& mMutex;
    IAllocatorFailure* mLink;
  };

  class CLockFrame : public IAllocatorFrame {
  public:
    typedef IAllocatorFrame Interface;

    CLockFrame(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorFrame* Link(IAllocatorFrame* link) {
      mLink = link;
      return this;
    }

    bool ContainsLower(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->ContainsLower(ptr);
    }
    void* GetTopLower() const override {
      Guard lock(mMutex);
      return mLink->GetTopLower();
    }
    void* GetBottomLower() const override {
      Guard lock(mMutex);
      return mLink->GetBottomLower();
    }
    size_t GetCountLower() const override {
      Guard lock(mMutex);
      return mLink->GetCountLower();
    }
    bool ContainsUpper(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->ContainsUpper(ptr);
    }
    void* GetTopUpper() const override {
      Guard lock(mMutex);
      return mLink->GetTopUpper();
    }
    void* GetBottomUpper() const override {
      Guard lock(mMutex);
      return mLink->GetBottomUpper();
    }
    size_t GetCountUpper() const override {
      Guard lock(mMutex);
      return mLink->GetCountUpper();
    }

  private:
    Mutex& mMutex;
    IAllocatorFrame* mLink;
  };

  class CLockHeapMetrics : public IAllocatorHeapMetrics {
  public:
    typedef IAllocatorHeapMetrics Interface;

    CLockHeapMetrics(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorHeapMetrics* Link(IAllocatorHeapMetrics* link) {
      mLink = link;
      return this;
    }

    int GetNumHeaps() const override {
      Guard lock(mMutex);
      return mLink->GetNumHeaps();
    }
    char* GetHeapName(int heap, void* buf, size_t len) const override {
      Guard lock(mMutex);
      return mLink->GetHeapName(heap, buf, len);
    }
    IAllocatorHeapMetrics::SHeapMetrics GetHeapMetrics(int heap,
                                                       IAllocatorHeapMetrics::EHeapMetricsFlags flags) const override {
      Guard lock(mMutex);
      return mLink->GetHeapMetrics(heap, flags);
    }
    int GetHeapIndex(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->GetHeapIndex(ptr);
    }

  private:
    Mutex& mMutex;
    IAllocatorHeapMetrics* mLink;
  };

  template < typename T >
  class CLockHistogram : public IAllocatorHistogram< T > {
  public:
    typedef IAllocatorHistogram< T > Interface;

    CLockHistogram(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorHistogram< T >* Link(IAllocatorHistogram< T >* link) {
      mLink = link;
      return this;
    }

    int NumBuckets() const override {
      Guard lock(mMutex);
      return mLink->NumBuckets();
    }
    int GetMinimum(int bucket) const override {
      Guard lock(mMutex);
      return mLink->GetMinimum(bucket);
    }
    int GetMaximum(int bucket) const override {
      Guard lock(mMutex);
      return mLink->GetMaximum(bucket);
    }
    int GetCount(int bucket) const override {
      Guard lock(mMutex);
      return mLink->GetCount(bucket);
    }
    int GetMaxCount() const override {
      Guard lock(mMutex);
      return mLink->GetMaxCount();
    }
    int GetMinCount() const override {
      Guard lock(mMutex);
      return mLink->GetMinCount();
    }
    T GetSum(int bucket) const override {
      Guard lock(mMutex);
      return mLink->GetSum(bucket);
    }
    T GetMaxSum() const override {
      Guard lock(mMutex);
      return mLink->GetMaxSum();
    }
    T GetMinSum() const override {
      Guard lock(mMutex);
      return mLink->GetMinSum();
    }

  private:
    Mutex& mMutex;
    IAllocatorHistogram< T >* mLink;
  };

  class CLockMappedMemory : public IAllocatorMappedMemory {
  public:
    typedef IAllocatorMappedMemory Interface;

    CLockMappedMemory(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorMappedMemory* Link(IAllocatorMappedMemory* link) {
      mLink = link;
      return this;
    }

    IMappedMemory* AllocMappedMemory(size_t len, size_t align, IAllocator::EHint hint,
                                     IMappedMemory::EType type,
                                     IAllocator::SDebugInfo* info) override {
      Guard lock(mMutex);
      return mLink->AllocMappedMemory(len, align, hint, type, info);
    }
    bool FreeMappedMemory(IMappedMemory* memory) override {
      Guard lock(mMutex);
      return mLink->FreeMappedMemory(memory);
    }
    bool ContainsMappedMemory(const IMappedMemory* memory) const override {
      Guard lock(mMutex);
      return mLink->ContainsMappedMemory(memory);
    }
    IAllocator::SDebugInfo GetDebugInfoMappedMemory(const IMappedMemory* memory) const override {
      Guard lock(mMutex);
      return mLink->GetDebugInfoMappedMemory(memory);
    }

  private:
    Mutex& mMutex;
    IAllocatorMappedMemory* mLink;
  };

  class CLockMetrics : public IAllocatorMetrics {
  public:
    typedef IAllocatorMetrics Interface;

    CLockMetrics(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorMetrics* Link(IAllocatorMetrics* link) {
      mLink = link;
      return this;
    }

    IAllocatorMetrics::SMetrics GetMetrics() const override {
      Guard lock(mMutex);
      return mLink->GetMetrics();
    }

  private:
    Mutex& mMutex;
    IAllocatorMetrics* mLink;
  };

  class CLockStack : public IAllocatorStack {
  public:
    typedef IAllocatorStack Interface;

    CLockStack(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorStack* Link(IAllocatorStack* link) {
      mLink = link;
      return this;
    }

    void SetFileAndLine(const char* fileAndLine) override {
      Guard lock(mMutex);
      mLink->SetFileAndLine(fileAndLine);
    }
    const void* GetStackInfo(const void* ptr) const override {
      Guard lock(mMutex);
      return mLink->GetStackInfo(ptr);
    }
    void SetStackCaptureLowerBound() override {
      Guard lock(mMutex);
      mLink->SetStackCaptureLowerBound();
    }

  private:
    Mutex& mMutex;
    IAllocatorStack* mLink;
  };

  class CLockStatistics : public IAllocatorStatistics {
  public:
    typedef IAllocatorStatistics Interface;

    CLockStatistics(Mutex& mutex) : mMutex(mutex), mLink(nullptr) {}

    IAllocatorStatistics* Link(IAllocatorStatistics* link) {
      mLink = link;
      return this;
    }

    void NamedEvent(const char* name) override {
      Guard lock(mMutex);
      mLink->NamedEvent(name);
    }
    void DumpStatistics(IAllocatorStatistics::FPrintCallback print, const void* context,
                        uint flags) const override {
      Guard lock(mMutex);
      mLink->DumpStatistics(print, context, flags);
    }
    void FlushLogs() override {
      Guard lock(mMutex);
      mLink->FlushLogs();
    }

  private:
    Mutex& mMutex;
    IAllocatorStatistics* mLink;
  };

  TAllocatorLock()
  : mMutex()
  , mSecondary(mMutex)
  , mContext(mMutex)
  , mEnumerate(mMutex)
  , mExpandable(mMutex)
  , mFailure(mMutex)
  , mFrame(mMutex)
  , mHeapMetrics(mMutex)
  , mSizeHistogram1(mMutex)
  , mSizeHistogram2(mMutex)
  , mSizeHistogram3(mMutex)
  , mSizeHistogram4(mMutex)
  , mSizeHistogram5(mMutex)
  , mSizeHistogram6(mMutex)
  , mSizeHistogram7(mMutex)
  , mSizeHistogram8(mMutex)
  , mTimeHistogram1(mMutex)
  , mTimeHistogram2(mMutex)
  , mTimeHistogram3(mMutex)
  , mTimeHistogram4(mMutex)
  , mTimeHistogram5(mMutex)
  , mTimeHistogram6(mMutex)
  , mTimeHistogram7(mMutex)
  , mTimeHistogram8(mMutex)
  , mMappedMemory(mMutex)
  , mMetrics(mMutex)
  , mStack(mMutex)
  , mStatistics(mMutex) {}

  void* Alloc(size_t len, size_t align, IAllocator::EHint hint, IAllocator::EScope scope,
              IAllocator::SDebugInfo* info) override {
    Guard lock(mMutex);
    return mAllocator->Alloc(len, align, hint, scope, info);
  }
  bool Free(void* ptr) override {
    Guard lock(mMutex);
    return mAllocator->Free(ptr);
  }
  bool Contains(const void* ptr) const override {
    Guard lock(mMutex);
    return mAllocator->Contains(ptr);
  }
  size_t GetSize(const void* ptr) const override {
    Guard lock(mMutex);
    return mAllocator->GetSize(ptr);
  }
  IAllocator::SDebugInfo GetDebugInfo(const void* ptr) const override {
    Guard lock(mMutex);
    return mAllocator->GetDebugInfo(ptr);
  }
  void* Resize(const void* ptr, size_t len, IAllocator::EPosition position) override {
    Guard lock(mMutex);
    return mAllocator->Resize(ptr, len, position);
  }
  bool ReleaseAll() override {
    Guard lock(mMutex);
    return mAllocator->ReleaseAll();
  }
  void Think(float dt) override {
    Guard lock(mMutex);
    mAllocator->Think(dt);
  }
  IAllocator::IMapped* AllocMapped(size_t len, size_t align, IAllocator::EHint hint,
                                   IAllocator::EScope scope, size_t tagLen) override {
    Guard lock(mMutex);
    return mAllocator->AllocMapped(len, align, hint, scope, tagLen);
  }
  bool FreeMapped(IAllocator::IMapped* mapped) override {
    Guard lock(mMutex);
    return mAllocator->FreeMapped(mapped);
  }
  void* GetMappedMemAddr(const IAllocator::IMapped* mapped) const override {
    Guard lock(mMutex);
    return mAllocator->GetMappedMemAddr(mapped);
  }
  size_t GetMappedMemSize(const IAllocator::IMapped* mapped) const override {
    Guard lock(mMutex);
    return mAllocator->GetMappedMemSize(mapped);
  }
  void* GetMappedTagAddr(const IAllocator::IMapped* mapped) const override {
    Guard lock(mMutex);
    return mAllocator->GetMappedTagAddr(mapped);
  }
  size_t GetMappedTagSize(const IAllocator::IMapped* mapped) const override {
    Guard lock(mMutex);
    return mAllocator->GetMappedTagSize(mapped);
  }

  bool QueryInterface(EInterfaceId id, void** out) override {
    Guard lock(mMutex);
    switch (id) {
    case kIID_Allocator:
      return LinkInterface(id, mSecondary, out);
    case kIID_Context:
      return LinkInterface(id, mContext, out);
    case kIID_Enumerate:
      return LinkInterface(id, mEnumerate, out);
    case kIID_Expandable:
      return LinkInterface(id, mExpandable, out);
    case kIID_Failure:
      return LinkInterface(id, mFailure, out);
    case kIID_Frame:
      return LinkInterface(id, mFrame, out);
    case kIID_HeapMetrics:
      return LinkInterface(id, mHeapMetrics, out);
    case kIID_SizeHistogram1:
      return LinkInterface(id, mSizeHistogram1, out);
    case kIID_SizeHistogram2:
      return LinkInterface(id, mSizeHistogram2, out);
    case kIID_SizeHistogram3:
      return LinkInterface(id, mSizeHistogram3, out);
    case kIID_SizeHistogram4:
      return LinkInterface(id, mSizeHistogram4, out);
    case kIID_SizeHistogram5:
      return LinkInterface(id, mSizeHistogram5, out);
    case kIID_SizeHistogram6:
      return LinkInterface(id, mSizeHistogram6, out);
    case kIID_SizeHistogram7:
      return LinkInterface(id, mSizeHistogram7, out);
    case kIID_SizeHistogram8:
      return LinkInterface(id, mSizeHistogram8, out);
    case kIID_TimeHistogram1:
      return LinkInterface(id, mTimeHistogram1, out);
    case kIID_TimeHistogram2:
      return LinkInterface(id, mTimeHistogram2, out);
    case kIID_TimeHistogram3:
      return LinkInterface(id, mTimeHistogram3, out);
    case kIID_TimeHistogram4:
      return LinkInterface(id, mTimeHistogram4, out);
    case kIID_TimeHistogram5:
      return LinkInterface(id, mTimeHistogram5, out);
    case kIID_TimeHistogram6:
      return LinkInterface(id, mTimeHistogram6, out);
    case kIID_TimeHistogram7:
      return LinkInterface(id, mTimeHistogram7, out);
    case kIID_TimeHistogram8:
      return LinkInterface(id, mTimeHistogram8, out);
    case kIID_MappedMemory:
      return LinkInterface(id, mMappedMemory, out);
    case kIID_Metrics:
      return LinkInterface(id, mMetrics, out);
    case kIID_Stack:
      return LinkInterface(id, mStack, out);
    case kIID_Statistics:
      return LinkInterface(id, mStatistics, out);
    default:
      return mAllocator->QueryInterface(id, out);
    }
  }

private:
  typedef CLockHistogram< NAllocatorHistogram::CAllocationSize > CLockSizeHistogram;
  typedef CLockHistogram< NAllocatorHistogram::CAllocationTime > CLockTimeHistogram;

  template < typename Lock >
  inline bool LinkInterface(EInterfaceId id, Lock& lock, void** out) {
    typename Lock::Interface* link;
    if (!mAllocator->QueryInterface(id, reinterpret_cast< void** >(&link))) {
      return false;
    }
    *out = lock.Link(link);
    return true;
  }

  mutable Mutex mMutex;
  CLockSecondary mSecondary;
  CLockContext mContext;
  CLockEnumerate mEnumerate;
  CLockExpandable mExpandable;
  CLockFailure mFailure;
  CLockFrame mFrame;
  CLockHeapMetrics mHeapMetrics;
  CLockSizeHistogram mSizeHistogram1;
  CLockSizeHistogram mSizeHistogram2;
  CLockSizeHistogram mSizeHistogram3;
  CLockSizeHistogram mSizeHistogram4;
  CLockSizeHistogram mSizeHistogram5;
  CLockSizeHistogram mSizeHistogram6;
  CLockSizeHistogram mSizeHistogram7;
  CLockSizeHistogram mSizeHistogram8;
  CLockTimeHistogram mTimeHistogram1;
  CLockTimeHistogram mTimeHistogram2;
  CLockTimeHistogram mTimeHistogram3;
  CLockTimeHistogram mTimeHistogram4;
  CLockTimeHistogram mTimeHistogram5;
  CLockTimeHistogram mTimeHistogram6;
  CLockTimeHistogram mTimeHistogram7;
  CLockTimeHistogram mTimeHistogram8;
  CLockMappedMemory mMappedMemory;
  CLockMetrics mMetrics;
  CLockStack mStack;
  CLockStatistics mStatistics;
};

typedef TAllocatorLock< CNonRecursiveMutex, CScopedNonRecursiveMutexLock > TNonRecursiveLock;
typedef TAllocatorLock< CBusyMutex, CScopedBusyMutexLock > TBusyLock;
typedef TAllocatorLock< CBusyMutexAndRWLockPair, CScopedBusyMutexAndRWLockPair > TPairLock;

template <>
int TBusyLock::CLockEnumerate::EnumAllocations(IAllocatorEnumerate::FEnumCallback callback,
                                               const void* context, bool all) const;
template <>
int TPairLock::CLockEnumerate::EnumAllocations(IAllocatorEnumerate::FEnumCallback callback,
                                               const void* context, bool all) const;
template <>
void TBusyLock::CLockStatistics::DumpStatistics(IAllocatorStatistics::FPrintCallback print,
                                                const void* context, uint flags) const;
template <>
void TPairLock::CLockStatistics::DumpStatistics(IAllocatorStatistics::FPrintCallback print,
                                                const void* context, uint flags) const;

extern template class TAllocatorLock< CLightMutex, CScopedLightMutexLock >;
extern template class TAllocatorLock< CNonRecursiveMutex, CScopedNonRecursiveMutexLock >;
extern template class TAllocatorLock< CBusyMutex, CScopedBusyMutexLock >;
extern template class TAllocatorLock< CBusyMutexAndRWLockPair, CScopedBusyMutexAndRWLockPair >;

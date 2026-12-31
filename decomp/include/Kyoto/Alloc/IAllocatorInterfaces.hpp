#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "types.h"

// What an allocator can offer besides allocating: see IAllocator::QueryInterface.

class IMappedMemory {
public:
  enum EType { kMT_None = 0, kMT_Audio = 0x15 };

  virtual ~IMappedMemory() {}
  virtual bool Contains(const void* ptr) const = 0;
  virtual size_t GetSize() const = 0;
  virtual const void* GetAddress() const = 0;
  virtual void* Write(size_t offset, const void* data, size_t len) = 0; // where to, or null
  virtual void* Address() = 0;
  virtual bool IsType(EType type) const = 0;
};

class IAllocatorMappedMemory {
public:
  virtual ~IAllocatorMappedMemory() {}
  virtual IMappedMemory* AllocMappedMemory(size_t len, size_t align, IAllocator::EHint hint,
                                           IMappedMemory::EType type,
                                           IAllocator::SDebugInfo* info) = 0;
  virtual bool FreeMappedMemory(IMappedMemory* memory) = 0;
  virtual bool ContainsMappedMemory(const IMappedMemory* memory) const = 0;
  virtual IAllocator::SDebugInfo GetDebugInfoMappedMemory(const IMappedMemory* memory) const = 0;
};

class IAllocatorExpandable {
public:
  virtual ~IAllocatorExpandable() {}
  virtual bool Expand(void* ptr, size_t len) = 0;
  virtual void* Contract(size_t* len) = 0; // gives back one block, its size in len
  virtual bool HasExpansions() const = 0;
};

class IAllocatorFailure {
public:
  // Returns whether it freed something, so trying again makes sense.
  typedef bool (*FOutOfMemoryCallback)(void* context, size_t len);

  virtual ~IAllocatorFailure() {}
  virtual void SetOutOfMemoryCallback(FOutOfMemoryCallback callback, void* context) = 0;
};

class IAllocatorMetrics {
public:
  // Field names are guesses.
  struct SMetrics {
    inline SMetrics()
    : x0_(0), x4_(0), x8_(0), xc_(0), x10_(0), x14_(0), x18_(0), x1c_(0), x20_(0), mHeapSize(0)
    , mUsed(0) {}

    uint x0_;
    uint x4_;
    uint x8_;
    uint xc_;
    uint x10_;
    uint x14_;
    uint x18_;
    uint x1c_;
    uint x20_;
    ulong mHeapSize;
    ulong mUsed;
  };

  virtual ~IAllocatorMetrics() {}
  virtual SMetrics GetMetrics() const = 0;
};
CHECK_SIZEOF(IAllocatorMetrics::SMetrics, 0x38);

class IAllocatorHeapMetrics {
public:
  enum EHeapMetricsFlags { // bits
    kHMF_None = 0,
    kHMF_ResetRecentPeak = 1,
    kHMF_ResetPeak = 2,
    kHMF_LargestFree = 4, // look for it
  };
  enum { kAllHeaps = 0x7fffffff };

  // Names from what the heaps do with them. Nothing sets the others.
  struct SHeapMetrics {
    inline SHeapMetrics()
    : mHeapSize(0)
    , mNumAllocs(0)
    , mCurAllocs(0)
    , x10_(0)
    , mUsed(0)
    , mFree(0)
    , mLargestFree(0)
    , mPeakAllocs(0)
    , mPeakUsed(0)
    , mRecentPeakUsed(0)
    , mSmallestAlloc(0)
    , mLargestAlloc(0)
    , mAverageAlloc(0)
    , mRecentAllocs(0)
    , x64_(0)
    , x68_(0)
    , x6c_(0)
    , x70_(0)
    , x74_(0)
    , x78_(0)
    , x7c_(0)
    , x80_(0) {}

    SHeapMetrics& Combine(const SHeapMetrics& other);

    ulong mHeapSize;
    uint mNumAllocs; // ever
    uint mCurAllocs;
    uint x10_;
    ulong mUsed;
    ulong mFree;
    ulong mLargestFree;
    uint mPeakAllocs;
    ulong mPeakUsed;
    ulong mRecentPeakUsed; // since somebody asked for it to start again
    ulong mSmallestAlloc;
    ulong mLargestAlloc;
    ulong mAverageAlloc;
    uint mRecentAllocs;
    uint x64_;
    uint x68_;
    uint x6c_;
    uint x70_;
    uint x74_;
    uint x78_;
    uint x7c_;
    uint x80_;
  };

  virtual ~IAllocatorHeapMetrics() {}
  virtual int GetNumHeaps() const = 0;
  virtual char* GetHeapName(int heap, void* buf, size_t len) const = 0;
  virtual SHeapMetrics GetHeapMetrics(int heap, EHeapMetricsFlags flags) const = 0;
  virtual int GetHeapIndex(const void* ptr) const = 0;
};
CHECK_SIZEOF(IAllocatorHeapMetrics::SHeapMetrics, 0x88);
CHECK_OFFSETOF(IAllocatorHeapMetrics::SHeapMetrics, mRecentAllocs, 0x60);

class IAllocatorContext {
public:
  virtual ~IAllocatorContext() {}
  virtual uint GetCategoryCount(IAllocator::ECategory category) const = 0;
  virtual size_t GetCategorySize(IAllocator::ECategory category) const = 0;
  virtual uint GetHeapCategoryCount(int heap, IAllocator::ECategory category) const = 0;
  virtual size_t GetHeapCategorySize(int heap, IAllocator::ECategory category) const = 0;
};

class IAllocatorEnumerate {
public:
  struct SAllocInfo {
    enum EFlag { kAIF_Allocated = 1, kAIF_Internal = 2, kAIF_Locked = 4 }; // bits

    inline SAllocInfo() : mPtr(nullptr), mSize(0), mFlags(0), mDebugInfo(nullptr) {}

    const void* mPtr;
    size_t mSize;
    int mFlags;
    const IAllocator::SDebugInfo* mDebugInfo;
  };
  typedef bool (*FEnumCallback)(int heap, const SAllocInfo& info, const void* context);

  virtual ~IAllocatorEnumerate() {}
  virtual void SetNoLeak(const void* ptr) const = 0;
  virtual void ClrNoLeak(const void* ptr) const = 0;
  virtual bool GetNoLeak(const void* ptr) const = 0;
  virtual SAllocInfo GetAllocInfo(const void* ptr) const = 0;
  virtual int EnumAllocations(FEnumCallback callback, const void* context, bool) const = 0;
};
CHECK_SIZEOF(IAllocatorEnumerate::SAllocInfo, 0x20);

class IAllocatorStatistics {
public:
  enum EFlag {
    kSF_None = 0,
    kSF_Locked = 1, // printed while the allocator is locked
  };
  typedef void (*FPrintCallback)(int heap, EFlag flag, const void* context, const char* format, ...);

  virtual ~IAllocatorStatistics() {}
  virtual void NamedEvent(const char* name) = 0;
  virtual void DumpStatistics(FPrintCallback print, const void* context, uint flags) const = 0;
  virtual void FlushLogs() = 0;
};

class IAllocatorFrame {
public:
  virtual ~IAllocatorFrame() {}
  virtual bool ContainsLower(const void* ptr) const = 0;
  virtual void* GetTopLower() const = 0;
  virtual void* GetBottomLower() const = 0;
  virtual size_t GetCountLower() const = 0;
  virtual bool ContainsUpper(const void* ptr) const = 0;
  virtual void* GetTopUpper() const = 0;
  virtual void* GetBottomUpper() const = 0;
  virtual size_t GetCountUpper() const = 0;
};

class IAllocatorStack {
public:
  virtual ~IAllocatorStack() {}
  virtual void SetFileAndLine(const char* fileAndLine) = 0;
  virtual const void* GetStackInfo(const void* ptr) const = 0;
  virtual void SetStackCaptureLowerBound() = 0;
};

// Nothing in the game has a histogram: what these are made of is a guess from how they are returned.
namespace NAllocatorHistogram {
class CAllocationSize {
private:
  ulong x0_;
  ulong x8_;
};
class CAllocationTime {
private:
  float x0_;
  float x4_;
  float x8_;
};
} // namespace NAllocatorHistogram

template < typename T >
class IAllocatorHistogram {
public:
  virtual ~IAllocatorHistogram() {}
  virtual int NumBuckets() const = 0;
  virtual int GetMinimum(int bucket) const = 0;
  virtual int GetMaximum(int bucket) const = 0;
  virtual int GetCount(int bucket) const = 0;
  virtual int GetMaxCount() const = 0;
  virtual int GetMinCount() const = 0;
  virtual T GetSum(int bucket) const = 0;
  virtual T GetMaxSum() const = 0;
  virtual T GetMinSum() const = 0;
};

// The interface of an allocator that may be missing, or null.
template < typename T >
inline T* QueryAllocator(IAllocator* allocator, IAllocator::EInterfaceId id) {
  T* out = nullptr;
  if (allocator != nullptr &&
      allocator->QueryInterface(id, reinterpret_cast< void** >(&out))) {
    return out;
  }
  return nullptr;
}

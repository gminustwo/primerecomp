#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "types.h"

// The heap everything uses. It passes the work on to one IAllocator, the game's or one of its own.
class CMemory {
public:
  enum EHeapFlags { kHF_None = 0 };
  enum EOptionFlags { kOF_None = 0, kOF_ShutdownCheck = 1 };

  typedef IAllocatorFailure::FOutOfMemoryCallback FOutOfMemoryCallback;
  typedef IAllocatorEnumerate::FEnumCallback FEnumCallback;

  // What an allocation is for.
  struct SContextInfo {
    inline SContextInfo() : mCategory(IAllocator::kCA_None), mContext(nullptr) {}
    inline SContextInfo(IAllocator::ECategory category, const char* context)
    : mCategory(category), mContext(context) {}

    IAllocator::ECategory mCategory;
    const char* mContext;
  };

  // While one of these exists, what its thread allocates gets something more. They nest: each puts back what it found.
  class COverrideAllocationHintPusher {
  public:
    COverrideAllocationHintPusher(IAllocator::EHint hint);
    ~COverrideAllocationHintPusher();

  private:
    IAllocator::EHint mPrevious;
  };

  class CScopedAllocatorPusher {
  public:
    CScopedAllocatorPusher(IAllocator* allocator, const uint& type, const CObjectId& id,
                           const CObjectId& requester);
    ~CScopedAllocatorPusher();

    const CObjectTag& PreviousObjectTag();

  private:
    CObjectTag mPrevious;
  };

  class CScopedContextPusher {
  public:
    CScopedContextPusher(IAllocator::ECategory category, const char* context);
    ~CScopedContextPusher();

    const SContextInfo& PreviousContextInfo();

  private:
    SContextInfo mPrevious;
  };

  static void Startup(IAllocator& allocator);
  static void Shutdown();
  static void SetAllocator(IAllocator& allocator);

  static void* Alloc(size_t len, IAllocator::EHint hint, IAllocator::EScope scope, size_t alignment,
                     const char* file, const char* type);
  static void* Realloc(void* ptr, size_t len, IAllocator::EHint hint, IAllocator::EScope scope,
                       size_t alignment, const char* file, const char* type);
  static void Free(void* ptr);
  static bool ReleaseAll();
  static bool ValidatePtr(void* ptr, int);
  static IAllocator* FindAllocatorForAllocation(const void* ptr);

  // What the pushers of the calling thread have set.
  static IAllocator::EHint GetOverrideAllocationHint();
  static IAllocator* GetScopedAllocator();
  static const uint& GetScopedAssetType();
  static const CObjectId& GetScopedAssetId();
  static const CObjectId& GetScopedRequesterId();
  static const CObjectTag& GetScopedObjectTag();
  static IAllocator::ECategory GetScopedCategory();
  static const char* GetScopedContext();
  static const SContextInfo& GetScopedContextInfo();

  static bool AddNestedAllocator(IAllocator* allocator, const void* ptr, size_t len);
  static bool RemoveNestedAllocator(IAllocator* allocator, const void* ptr, size_t len);
  static bool IsFromNestedAllocator(const void* ptr);
  static bool CreateNestedHeap(void* ptr, uint len);
  static bool CanDestroyNestedHeap();
  static bool DestroyNestedHeap();

  static bool QueryInterface(IAllocator::EInterfaceId id, void** out);
  static IAllocator::IMapped* AllocMapped(size_t len, IAllocator::EHint hint, IAllocator::EScope scope,
                                          size_t alignment, const char* file, const char* type);
  static void FreeMapped(IAllocator::IMapped* mapped);
  static IMappedMemory* AllocMappedMemory(size_t len, IAllocator::EHint hint,
                                          IMappedMemory::EType memoryType, IAllocator::EScope scope,
                                          size_t alignment, const char* file, const char* type);
  static void FreeMappedMemory(IMappedMemory* memory);

  static void SetOutOfMemoryCallback(FOutOfMemoryCallback callback, void* context);
  static int EnumAllocations(FEnumCallback callback, const void* context, bool);
  static int MemoryCheck();
  static void Think(float dt);
  static IAllocatorMetrics::SMetrics GetMetrics();
  static void PrintAllocations(EHeapFlags heaps, EOptionFlags options);
  static void PrintAllocations(const IAllocator* allocator, EOptionFlags options);
  static void DumpAllocations(EHeapFlags heaps, EOptionFlags options, const char* file);
  static void DumpAllocations(const IAllocator* allocator, EOptionFlags options, const char* file);

  // The console's own memory. InitHeap gets as much as there is; the blocks come out of that.
  static void InitHeap();
  static void* AllocateHeapBlock(size_t len, size_t& outLen);
  static void FreeHeapBlock(void* ptr, size_t len);
  static size_t GetLargestHeapBlock();

  // Not before Startup, when nothing can be allocated yet.
  static inline bool HasAllocator() { return mpAllocator != nullptr; }

private:
  friend class CMemorySys;

  struct SNestedAllocator {
    IAllocator* mAllocator;
    const void* mStart;
    const void* mEnd;
  };

  static IAllocator* mpAllocator;
  static size_t mHeapSize; // what is left of it

  // Nothing uses these any more: CGameAllocator keeps the nested ones.
  static IAllocator* mpFailSafeAllocator;
  static SNestedAllocator mNestedAllocators[128];
  static int mNumNestedAllocators;
  static const void* mpNestedMemStart;
  static const void* mpNestedMemEnd;
};
CHECK_SIZEOF(CMemory::SContextInfo, 0x10);

// With more to say about the block. They don't throw: a null result comes back as it is.
void* operator new(size_t size, const char* file, const char* type, IAllocator::EHint hint);
void* operator new(size_t size, const char* file, const char* type, IAllocator::EHint hint,
                   IAllocator::ECategory category);
void* operator new[](size_t size, const char* file, const char* type, IAllocator::EHint hint);
void* operator new[](size_t size, const char* file, const char* type, IAllocator::EHint hint,
                     IAllocator::ECategory category);

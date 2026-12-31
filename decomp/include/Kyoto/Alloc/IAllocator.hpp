#pragma once

#include "Kyoto/CObjectId.hpp"
#include "types.h"

// Where memory comes from. The enums' and their values' names are guesses except for the enums' own.
class IAllocator {
public:
  enum EHint { // bits
    kHI_None = 0,
    kHI_TopOfHeap = 1,
    kHI_Aligned = 2, // use the alignment given instead of 8
    kHI_Internal = 0x10,
    kHI_MayFail = 0x40, // don't call the out of memory callback
    kHI_Object = 0x100,
    kHI_AnyHeap = 0x200,
    kHI_ScopedAllocator = 0x400,
  };
  enum EScope { kSC_None = 0, kSC_Default = 1 };
  enum ECategory {
    kCA_None = 0,
    kCA_Debug = 0x11,
    kCA_Expansion = 0x14,
    kCA_FileSystem = 0x16,
    kCA_Unknown37 = 37, // the highest there is
  };
  enum EPosition { kPO_Front, kPO_Back }; // of a stack: its upper and its lower end
  enum EHeap {
    kHE_Default,
    kHE_Pooled,
    kHE_Debug,
    kHE_Nested,
    kHE_Count,
    kHE_Invalid = 0xff, // in the heap table
  };
  enum EInterfaceId {
    kIID_Allocator = 0, // another one
    kIID_Context = 1,
    kIID_Enumerate = 2,
    kIID_Expandable = 3,
    kIID_Failure = 4,
    kIID_Frame = 5,
    kIID_HeapMetrics = 6,
    kIID_SizeHistogram1 = 7, // of what isn't known
    kIID_SizeHistogram2,
    kIID_SizeHistogram3,
    kIID_SizeHistogram4,
    kIID_SizeHistogram5,
    kIID_SizeHistogram6,
    kIID_SizeHistogram7,
    kIID_SizeHistogram8,
    kIID_TimeHistogram1,
    kIID_TimeHistogram2,
    kIID_TimeHistogram3,
    kIID_TimeHistogram4,
    kIID_TimeHistogram5,
    kIID_TimeHistogram6,
    kIID_TimeHistogram7,
    kIID_TimeHistogram8,
    kIID_MappedMemory = 0x17,
    kIID_Metrics = 0x18,
    kIID_Stack = 0x19,
    kIID_Statistics = 0x1a,
  };

  class IMapped {
  public:
    virtual ~IMapped() {}
  };

  // Who allocated what.
  struct SDebugInfo {
    inline SDebugInfo()
    : mSize(0)
    , mAlign(0)
    , mFile(nullptr)
    , mType(nullptr)
    , x20_(0)
    , x28_(0)
    , x30_(0)
    , mCategory(kCA_None)
    , x38_(0)
    , x40_(0)
    , mObjectType(0)
    , mObjectId() {}
    inline SDebugInfo(size_t size, size_t align, const char* file, const char* type,
                      ECategory category)
    : mSize(size)
    , mAlign(align)
    , mFile(file)
    , mType(type)
    , x20_(0)
    , x28_(0)
    , x30_(0)
    , mCategory(category)
    , x38_(0)
    , x40_(0)
    , mObjectType(0)
    , mObjectId() {}

    size_t mSize;
    size_t mAlign;
    const char* mFile;
    const char* mType;
    ulong x20_;
    ulong x28_;
    uint x30_;
    ECategory mCategory;
    ulong x38_;
    uint x40_;
    uint mObjectType;
    CObjectId mObjectId;
  };

  virtual ~IAllocator() {}
  virtual bool Initialize() = 0;
  virtual void Startup() = 0;
  virtual void Shutdown() = 0;
  virtual void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) = 0;
  virtual bool Free(void* ptr) = 0;
  virtual bool Contains(const void* ptr) const = 0;
  virtual size_t GetSize(const void* ptr) const = 0;
  virtual SDebugInfo GetDebugInfo(const void* ptr) const = 0;
  virtual void* Resize(const void* ptr, size_t len, EPosition position) = 0;
  virtual bool ReleaseAll() = 0;
  virtual bool QueryInterface(EInterfaceId id, void** out) = 0;
  virtual void Think(float dt) = 0;
  virtual bool CreateNestedHeap(void* ptr, uint len) = 0;
  virtual bool CanDestroyNestedHeap() = 0;
  virtual bool DestroyNestedHeap() = 0;
  virtual IMapped* AllocMapped(size_t len, size_t align, EHint hint, EScope scope, size_t tagLen) = 0;
  virtual bool FreeMapped(IMapped* mapped) = 0;
  virtual void* GetMappedMemAddr(const IMapped* mapped) const = 0;
  virtual size_t GetMappedMemSize(const IMapped* mapped) const = 0;
  virtual void* GetMappedTagAddr(const IMapped* mapped) const = 0;
  virtual size_t GetMappedTagSize(const IMapped* mapped) const = 0;
};
CHECK_SIZEOF(IAllocator::SDebugInfo, 0x58);
CHECK_OFFSETOF(IAllocator::SDebugInfo, mCategory, 0x34);
CHECK_OFFSETOF(IAllocator::SDebugInfo, mObjectType, 0x44);
CHECK_OFFSETOF(IAllocator::SDebugInfo, mObjectId, 0x48);

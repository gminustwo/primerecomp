#pragma once

#include "Kyoto/Alloc/CAllocatorFrameExpandable.hpp"
#include "Kyoto/Alloc/CAllocatorLayerMappedGraphics.hpp"
#include "types.h"

// Swizzled memory (see kMT_Swizzled) all comes from one stack at the end of the allocator's memory, so that it is in one
// piece. It is only given back once everything allocated after it is free, too.
class CAllocatorLayerMappedGraphicsFrame : public CAllocatorLayerMappedGraphics,
                                           public IAllocatorEnumerate {
public:
  enum ETrackDebugInfo { kTDI_No, kTDI_Yes }; // the values' names are guesses

  CAllocatorLayerMappedGraphicsFrame(void* memory, ulong size, IMappedMemory::EType type,
                                     ETrackDebugInfo track); // the last isn't used
  ~CAllocatorLayerMappedGraphicsFrame() override;

  IAllocator* Link(IAllocator* allocator, ELayerOwnsLinkedAllocator owns) override;
  bool ReleaseAll() override;
  bool QueryInterface(EInterfaceId id, void** out) override;

  IMappedMemory* AllocMappedMemory(size_t len, size_t align, EHint hint, IMappedMemory::EType type,
                                   SDebugInfo* info) override;
  bool FreeMappedMemory(IMappedMemory* memory) override;
  bool ContainsMappedMemory(const IMappedMemory* memory) const override;
  SDebugInfo GetDebugInfoMappedMemory(const IMappedMemory* memory) const override;

  void SetNoLeak(const void* ptr) const override;
  void ClrNoLeak(const void* ptr) const override;
  bool GetNoLeak(const void* ptr) const override;
  SAllocInfo GetAllocInfo(const void* ptr) const override;
  int EnumAllocations(FEnumCallback callback, const void* context, bool) const override;

private:
  friend class CAllocatorLayerMappedGraphicsFrameHelper;

  class CMappedSwizzled; // the name is a guess

  // What the two callbacks get.
  struct SEnumContext {
    const CAllocatorLayerMappedGraphicsFrame* mLayer;
    IAllocatorEnumerate::FEnumCallback mCallback;
    const void* mContext;
    bool x18_;
    mutable const CMappedSwizzled* mNext; // null until the free memory has been seen
  };

  static ulong SizeCallbackMappedSwizzled(const void* ptr, const void* context);
  static bool EnumCallbackSwizzledFrame(int heap, const SAllocInfo& info, const void* context);
  static bool EnumCallbackAllocInfo(int heap, const SAllocInfo& info, const void* context);

  IMappedMemory* AllocMappedSwizzled(size_t len, size_t align, EHint hint, SDebugInfo* info);
  bool FreeMappedSwizzled(IMappedMemory* memory);
  bool ContainsMappedSwizzled(const IMappedMemory* memory) const;
  SDebugInfo GetDebugInfoMappedSwizzled(const IMappedMemory* memory) const;
  inline bool QueryNext(IAllocatorEnumerate** next) const;
  int EnumAllocationsAllocInfo(FEnumCallback callback, const void* context, bool) const;

  CAllocatorFrameExpandable mFrame;
  IAllocator* mFrameAllocator; // the same
  CMappedSwizzled* mHead;      // the newest
};
CHECK_SIZEOF(CAllocatorLayerMappedGraphicsFrame, 0x1c0);

class CAllocatorLayerMappedGraphicsFrameHelper : public CAllocatorLayerMappedGraphicsHelper {
public:
  explicit CAllocatorLayerMappedGraphicsFrameHelper(CAllocatorHelper* next);

  void Alloc(size_t len, size_t align, uint hint, uint type) override;
  size_t CalcHeapSize(size_t len, size_t align) const override;

private:
  CAllocatorHelper mFrame;
};
CHECK_SIZEOF(CAllocatorLayerMappedGraphicsFrameHelper, 0x30);

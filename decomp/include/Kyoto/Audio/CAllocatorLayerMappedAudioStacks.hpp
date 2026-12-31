#pragma once

#include "Kyoto/Alloc/CAllocatorLayer.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAllocatorMappedAudioStack.hpp"
#include "rstl/intrusive_list.hpp"
#include "types.h"

// Lets an allocator hand out memory that the audio renderer may read from. That comes from stacks, each in a block from
// the allocator: a new one when the others are full, gone again when it is empty.
class CAllocatorLayerMappedAudioStacks : public CAllocatorLayer,
                                         public IAllocatorMappedMemory,
                                         public IAllocatorEnumerate {
public:
  CAllocatorLayerMappedAudioStacks(void* memory, size_t len, size_t stackSize);
  ~CAllocatorLayerMappedAudioStacks() override;

  static size_t GetAlignment();
  static size_t GetGranularity();
  inline void* Memory() { return mMemory; }
  inline size_t GetMemorySize() const { return mSize; }

  void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) override;
  bool Free(void* ptr) override;
  size_t GetSize(const void* ptr) const override;
  SDebugInfo GetDebugInfo(const void* ptr) const override;
  void* Resize(const void* ptr, size_t len, EPosition position) override;
  bool ReleaseAll() override;
  bool QueryInterface(EInterfaceId id, void** out) override;
  void Think(float dt) override;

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
  struct SAudioStack : CAllocatorMappedAudioStack {
    typedef rstl::intrusive_list_hook< SAudioStack, 0, false > Hook;

    inline SAudioStack(void* memory, size_t len) : CAllocatorMappedAudioStack(memory, len, kTDI_Yes) {}
    ~SAudioStack() override;

    Hook mHook;
  };
  typedef rstl::intrusive_list<
      rstl::intrusive_member_hook_accessor< SAudioStack, SAudioStack::Hook, &SAudioStack::mHook > >
      Stacks;

  // What EnumCallbackAudioStack gets.
  struct SEnumContext {
    const CAllocatorLayerMappedAudioStacks* mLayer;
    IAllocatorEnumerate::FEnumCallback mCallback;
    const void* mContext;
    bool x18_;
  };

  SAudioStack* Expand(size_t len, size_t align, EHint hint);
  bool Contract(); // returns whether there was an empty one
  static bool EnumCallbackAudioStack(int heap, const SAllocInfo& info, const void* context);

  Stacks mStacks;
  size_t mStackSize;
  void* mMemory;
  size_t mSize;
};
CHECK_SIZEOF(CAllocatorLayerMappedAudioStacks, 0x58);

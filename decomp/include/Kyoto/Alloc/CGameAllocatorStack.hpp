#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/CAllocatorLayerMappedGraphicsFrame.hpp"
#include "Kyoto/Alloc/CAllocatorStack.hpp"
#include "Kyoto/Audio/CAllocatorLayerMappedAudioStacks.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

// Two stacks in one block that the graphics card and the audio renderer may read from.
class CGameAllocatorStack : public CAllocatorBase {
public:
  enum EDebugFlags { kDF_All = 8 }; // what they are for isn't known: nothing asks for them
  typedef rstl::enum_bit_field< EDebugFlags, signed char, kDF_All > CDebugFlags;

  static const CDebugFlags skDefaultDebugFlags;

  CGameAllocatorStack(void* memory, size_t len, CDebugFlags flags);
  ~CGameAllocatorStack() override;

  void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) override;
  bool Free(void* ptr) override;
  bool Contains(const void* ptr) const override;
  size_t GetSize(const void* ptr) const override;
  SDebugInfo GetDebugInfo(const void* ptr) const override;
  void* Resize(const void* ptr, size_t len, EPosition position) override;
  bool ReleaseAll() override;
  bool QueryInterface(EInterfaceId id, void** out) override;
  void Think(float dt) override;

  inline bool HasAllocations() const { return mStack.HasAllocations(); }
  inline size_t GetUsableSize() const { return mStack.GetUsableSize(); }
  inline void* GetMemory() const { return mMemory; }
  inline size_t GetMemorySize() const { return mSize; }

private:
  CDebugFlags mDebugFlags;
  CAllocatorLayerMappedAudioStacks mAudio;
  CAllocatorLayerMappedGraphicsFrame mGraphics;
  CAllocatorStack mStack;
  IAllocator* mAllocator; // the first of the layers
  void* mMemory;
  size_t mSize;
};
CHECK_SIZEOF(CGameAllocatorStack, 0x2a0);

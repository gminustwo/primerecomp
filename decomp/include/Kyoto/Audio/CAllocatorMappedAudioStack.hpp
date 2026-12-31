#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/CAllocatorStack.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAllocatorLayerMappedAudio.hpp"
#include "types.h"

// Two stacks in one block of memory that the audio renderer may read from.
class CAllocatorMappedAudioStack : public CAllocatorBase, public IAllocatorMappedMemory, public IAllocatorEnumerate {
public:
  enum ETrackDebugInfo { kTDI_No, kTDI_Yes }; // the values' names are guesses

  CAllocatorMappedAudioStack(void* memory, size_t len, ETrackDebugInfo track); // the last isn't used
  ~CAllocatorMappedAudioStack() override;

  void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) override;
  bool Free(void* ptr) override;
  bool Contains(const void* ptr) const override;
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

  inline bool HasAllocations() const { return mStack.HasAllocations(); }
  inline void* GetMemory() const { return mMemory; }

private:
  CAllocatorLayerMappedAudio mLayer;
  CAllocatorStack mStack;
  IAllocator* mAllocator; // the layer on the stack
  void* mMemory;
  size_t mSize;
};
CHECK_SIZEOF(CAllocatorMappedAudioStack, 0xd0);

class CAllocatorMappedAudioStackHelper : public CAllocatorHelper {
public:
  CAllocatorMappedAudioStackHelper();

  void Alloc(size_t len, size_t align, uint hint, uint type) override;
  size_t CalcHeapSize(size_t len, size_t align) const override;

private:
  CAllocatorStackHelper mStack;
  CAllocatorLayerMappedAudioHelper mLayer;
  CAllocatorHelper* mHelper;
};
CHECK_SIZEOF(CAllocatorMappedAudioStackHelper, 0x50);

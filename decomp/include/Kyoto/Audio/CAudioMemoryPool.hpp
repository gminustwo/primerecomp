#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "nn/audio.hpp"
#include "types.h"

// Memory that the audio renderer may read from. It is made of whole pages.
class CAudioMemoryPool {
public:
  inline CAudioMemoryPool() : mMemory(nullptr), mSize(0), mPool() {}
  CAudioMemoryPool(void* memory, size_t len);
  ~CAudioMemoryPool();

  void Init(void* memory, size_t len);
  void Shutdown();

  static size_t CalcMinSize(size_t len, size_t align);
  static size_t GetAlignment();
  static size_t GetGranularity();

  size_t GetMemorySize() const;
  const void* GetMemoryBegin() const;
  const void* GetMemoryEnd() const;
  void* Memory();
  size_t SizeOfMapped() const;
  IAllocator::IMapped* InitMapped(void* mapped, void* memory, size_t len); // makes one in place
  void* Write(size_t offset, const void* data, size_t len);

  bool HasAttachBeenRequested() const;
  bool IsRequestingAttach() const;
  bool IsAttached() const;
  bool IsRequestingDetach() const;
  bool IsDetached() const;

private:
  inline void Acquire(void* memory, size_t len); // the name is a guess

  void* mMemory;
  size_t mSize;
  nn::audio::MemoryPoolType mPool;
};
CHECK_SIZEOF(CAudioMemoryPool, 0x18);

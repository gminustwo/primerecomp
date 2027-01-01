#pragma once

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "types.h"

class CAudioMemoryPool;

// A part of a memory pool.
class CMappedAudio : public IMappedMemory {
public:
  CMappedAudio(CAudioMemoryPool& pool, void* memory, size_t len);
  ~CMappedAudio() override;

  bool Contains(const void* ptr) const override;
  size_t GetSize() const override;
  const void* GetAddress() const override;
  void* Write(size_t offset, const void* data, size_t len) override;
  void* Address() override;
  bool IsType(EType type) const override;

  // These ask about the whole pool.
  bool HasAttachBeenRequested() const;
  bool IsRequestingAttach() const;
  bool IsAttached() const;
  bool IsRequestingDetach() const;
  bool IsDetached() const;

private:
  CAudioMemoryPool& mPool;
  uint mOffset;
  uint mSize;
};
CHECK_SIZEOF(CMappedAudio, 0x18);

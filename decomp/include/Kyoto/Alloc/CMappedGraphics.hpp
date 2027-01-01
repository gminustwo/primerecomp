#pragma once

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Graphics/CGraphicsMemoryPool.hpp"
#include "types.h"

// Memory for the graphics card: a piece of a pool.
class CMappedGraphics : public IMappedMemory {
public:
  CMappedGraphics(CGraphicsMemoryPool& pool, void* ptr, ulong size);
  ~CMappedGraphics() override;

  void Flush(ulong offset, ulong size);
  void Invalidate(ulong offset, ulong size);

  bool Contains(const void* ptr) const override;
  size_t GetSize() const override;
  const void* GetAddress() const override;
  void* Write(size_t offset, const void* data, size_t len) override;
  void* Address() override;
  bool IsType(EType type) const override;

  inline CGraphicsMemoryPool& Pool() { return mPool; }
  inline const CGraphicsMemoryPool& GetPool() const { return mPool; }
  inline uint GetOffset() const { return mOffset; }

private:
  CGraphicsMemoryPool& mPool;
  uint mOffset; // in the pool
  uint mSize;
};
CHECK_SIZEOF(CMappedGraphics, 0x18);

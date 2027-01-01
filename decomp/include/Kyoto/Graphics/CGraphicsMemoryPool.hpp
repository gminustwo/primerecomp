#pragma once

#include "Kyoto/Graphics/NVNManaged.hpp"
#include "types.h"

// A pool of the graphics card made in memory that belongs to somebody else.
class CGraphicsMemoryPool {
public:
  CGraphicsMemoryPool(void* memory, ulong size, uint flags); // SGraphicsPoolAttrs' flags
  ~CGraphicsMemoryPool();

  static ulong GetAlignment();
  static ulong GetGranularity();

  ulong GetMemorySize() const;
  const void* GetMemoryBegin() const;
  const void* GetMemoryEnd() const;
  void* Memory();
  void* Write(ulong offset, const void* data, ulong size); // where to
  void Flush(ulong offset, ulong size);
  void Invalidate(ulong offset, ulong size);

  inline NVNManaged::CMemPool& Pool() { return mPool; }
  inline const NVNManaged::CMemPool& GetPool() const { return mPool; }

private:
  NVNManaged::CMemPool mPool;
};

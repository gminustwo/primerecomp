#pragma once

#include "nvn/nvn.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CGraphicsDevice_NVN;
class CInputStream;

// Two kinds of memory, counted apart. The names of the values aren't known.
enum EGraphicsMemType : int { kGMT_None = -1, kGMT_0, kGMT_1 };
enum EGraphicsMemCategory : int { kGMC_0, kGMC_1, kGMC_2, kGMC_3, kGMC_4, kGMC_5, kGMC_Count };

struct SGraphicsPoolAttrs {
  // Some of the flags of NVN's memory pools.
  enum EFlags { kF_CpuCached = 4, kF_ShaderCode = 0x40, kF_Physical = 0x100, kF_Virtual = 0x200 };

  SGraphicsPoolAttrs();
  SGraphicsPoolAttrs(EGraphicsMemType type, uint flags);

  bool operator==(const SGraphicsPoolAttrs& other) const;

  EGraphicsMemType mType;
  uint mFlags;
};
CHECK_SIZEOF(SGraphicsPoolAttrs, 0x8);

struct SGraphicsAllocCtx {
  SGraphicsAllocCtx(EGraphicsMemCategory category, const rstl::string& name);

  EGraphicsMemCategory mCategory;
  rstl::string mName;
};
CHECK_SIZEOF(SGraphicsAllocCtx, 0x20);

// Some memory of a pool of the graphics card. The functions' names are guesses.
class IGraphicsPoolAlloc {
public:
  virtual ~IGraphicsPoolAlloc() {}
  virtual NVNmemoryPool& GetMemoryPool() = 0;
  virtual const NVNmemoryPool& GetMemoryPool() const = 0;
  // These four write from the offset, false when the memory can't be reached.
  virtual bool CopyFrom(const void* data, ulong size, ulong offset, bool flush) = 0;
  virtual bool ReadFrom(CInputStream& in, ulong offset, ulong size, bool flush) = 0;
  virtual void Zero(ulong offset, ulong size, bool flush) = 0;
  virtual void Fill(ulong offset, ulong size, uchar value, bool flush) = 0;
  virtual void Flush(ulong offset, ulong size) = 0;
  virtual void Invalidate(ulong offset, ulong size) = 0;
  virtual ulong GetOffset() const = 0; // in the pool
  virtual ulong GetSize() const = 0;
  virtual const SGraphicsPoolAttrs& GetAttrs() const = 0;
  virtual const SGraphicsAllocCtx& GetContext() const = 0;
  virtual void* GetPointer() = 0;
  virtual const void* GetPointer() const = 0;
};

// Hands out memory of the graphics card: small blocks from pools of blocks of one size, big ones
// from a pool each.
class CGraphicsPoolAllocator {
public:
  static void Initialize(const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device);
  static void Shutdown();
  static bool IsInitialized();
  static rstl::ncrc_ptr< IGraphicsPoolAlloc > Alloc(ulong size, ulong align,
                                                    const SGraphicsAllocCtx& context,
                                                    const SGraphicsPoolAttrs& attrs);
};

// The allocator is there as long as one of these is.
class CGraphicsPoolAllocatorRef {
public:
  CGraphicsPoolAllocatorRef(const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device);
  ~CGraphicsPoolAllocatorRef();
};

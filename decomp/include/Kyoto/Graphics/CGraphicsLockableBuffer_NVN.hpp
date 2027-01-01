#pragma once

#include "Kyoto/Graphics/CGraphicsBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

// Buffers of the same size to take turns with, so that one can be written while the graphics card
// still reads another.
class CGraphicsBufferCache_NVN {
public:
  CGraphicsBufferCache_NVN();
  ~CGraphicsBufferCache_NVN();

  void ClearCachedBuffers();
  rstl::ncrc_ptr< NVNManaged::CBuffer > GetCachedBuffer() const; // one nobody else has, or none
  void AddCachedBuffer(const rstl::ncrc_ptr< NVNManaged::CBuffer >& buffer);

private:
  rstl::growable_reserved_vector< rstl::ncrc_ptr< NVNManaged::CBuffer >, 3, TGraphicsAllocator >
      mBuffers;
};
CHECK_SIZEOF(CGraphicsBufferCache_NVN, 0x58);

// A buffer the processor can read or write. Names of values and fields are guesses.
class CGraphicsLockableBuffer_NVN {
public:
  enum EFlags { kF_Readable = 1, kF_Writable = 2, kF_Cached = 4 };

  CGraphicsLockableBuffer_NVN();
  ~CGraphicsLockableBuffer_NVN();

  void Destroy();
  bool AllocBuffer(CGraphicsDevice_NVN& device, uint size, NVNUtil::TAccess access,
                   const SGraphicsAllocCtx& context, const SGraphicsPoolAttrs& attrs,
                   const uchar* data, uint dataSize);
  bool CreateBufferFromMemory(CGraphicsDevice_NVN& device,
                              const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory,
                              NVNUtil::TAccess access, const uchar* data, uint dataSize);
  bool AssignBuffer(const rstl::ncrc_ptr< NVNManaged::CBuffer >& buffer, NVNUtil::TAccess access);
  // Another buffer in its place, with this data in it.
  bool ReplaceBuffer(CGraphicsDevice_NVN& device, const uchar* data, uint size);

  // Null when it can't.
  void* LockBufferForRead(const SGraphicsBufferLockRange& range);
  void* LockBufferForReadNoFlush(const SGraphicsBufferLockRange& range);
  void* LockBufferForWriteDiscard(CGraphicsDevice_NVN& device,
                                  const SGraphicsBufferLockRange& range);
  void* LockBufferForWriteNoOverlap(const SGraphicsBufferLockRange& range);
  void UnlockBuffer(const SGraphicsBufferLockRange& range);
  bool IsValidLockRange(const SGraphicsBufferLockRange& range) const;

  inline const rstl::ncrc_ptr< NVNManaged::CBuffer >& GetBuffer() const { return mBuffer; }
  inline bool HasBuffer() const { return mBuffer.get() != nullptr; }
  // The graphics card's, 0 without a buffer.
  inline ulong GetAddress() const { return HasBuffer() ? mBuffer->GetAddress() : 0; }
  inline ulong GetSize() const { return HasBuffer() ? mBuffer->GetSize() : 0; }
  inline SGraphicsBufferLockRange GetFullRange() const {
    const SGraphicsBufferLockRange range = {0, uint(GetSize())};
    return range;
  }
  inline void AddFlags(uchar flags) { mFlags |= flags; }
  inline void SetFlags(uchar flags) { mFlags = flags; }
  inline uchar GetFlags() const { return mFlags; }
  inline void SetFlag(EFlags flag, bool on) { mFlags = uchar((mFlags & ~flag) | (on ? flag : 0)); }
  // Whether to take turns with several buffers. The ones of another size are of no use then.
  inline void SetupCache(bool cached, uint size) {
    SetFlag(kF_Cached, cached);
    if (!cached || (HasBuffer() && mBuffer->GetSize() != size)) {
      mCache.ClearCachedBuffers();
    }
  }

private:
  enum ELockType : int { kLT_None = -1, kLT_Read, kLT_WriteDiscard, kLT_WriteNoOverlap };

  void DestroyCurrentBuffer();

  rstl::ncrc_ptr< NVNManaged::CBuffer > mBuffer;
  CGraphicsBufferCache_NVN mCache;
  NVNUtil::TAccess mAccess;
  ELockType mLockType;
  uchar mFlags;
};
CHECK_SIZEOF(CGraphicsLockableBuffer_NVN, 0x78);

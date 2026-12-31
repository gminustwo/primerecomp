#pragma once

#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "types.h"

class CGraphicsTextureBufferToken;
class CGraphicsTextureToken;

// Memory that the game can read a texture from once the graphics card has copied it there.
class CStagingBufferPool {
public:
  typedef rstl::ncrc_ptr< CGraphicsTextureBufferToken > TBuffer; // the name is a guess

  CStagingBufferPool() = default;
  ~CStagingBufferPool();
  bool IsInit() const;
  void InitForExpectedTexture(const CGraphicsTextureToken& texture);
  TBuffer Acquire();
  TBuffer RetrieveCompleted(); // null when the oldest isn't there yet
  TBuffer RetrieveLastCompleted();

private:
  typedef rstl::growable_reserved_vector< TBuffer, 3,
                                          rstl::tracked_allocator< (IAllocator::ECategory)6, (IAllocator::EHint)0, 8 > >
      TBuffers;

  TBuffers mFree;
  TBuffers mPending; // the oldest first
};
CHECK_SIZEOF(CStagingBufferPool, 0xb0);

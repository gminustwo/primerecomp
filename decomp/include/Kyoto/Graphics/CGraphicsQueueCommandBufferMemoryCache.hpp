#pragma once

#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Pages for the commands of the graphics card, kept when a command buffer is done with them.
class CCommandBufferMemoryCache {
public:
  CCommandBufferMemoryCache(ulong pageSize);

  rstl::ncrc_ptr< IGraphicsPoolAlloc > AllocPage();
  void FreePages(rstl::ncrc_ptr< IGraphicsPoolAlloc >* pages, uint count);

  inline ulong GetPageSize() const { return mPageSize; }

private:
  CMutex mMutex;
  rstl::vector< rstl::ncrc_ptr< IGraphicsPoolAlloc >, TGraphicsAllocator > mPages;
  ulong mPageSize;
};
CHECK_SIZEOF(CCommandBufferMemoryCache, 0x38);

// The same for what the processor keeps with them.
class CControlBufferMemoryCache {
public:
  CControlBufferMemoryCache(ulong pageSize);

  rstl::single_ptr< uchar > AllocPage();
  void FreePages(rstl::single_ptr< uchar >* pages, uint count);

  inline ulong GetPageSize() const { return mPageSize; }

private:
  CMutex mMutex;
  rstl::vector< rstl::single_ptr< uchar >, TGraphicsAllocator > mPages;
  ulong mPageSize;
};
CHECK_SIZEOF(CControlBufferMemoryCache, 0x38);

class CGraphicsQueueCommandBufferMemoryCache {
public:
  inline CGraphicsQueueCommandBufferMemoryCache(ulong commandPageSize, ulong controlPageSize)
  : mCommands(commandPageSize), mControl(controlPageSize) {}

  inline CCommandBufferMemoryCache& Commands() { return mCommands; }
  inline CControlBufferMemoryCache& Control() { return mControl; }

private:
  CCommandBufferMemoryCache mCommands;
  CControlBufferMemoryCache mControl;
};
CHECK_SIZEOF(CGraphicsQueueCommandBufferMemoryCache, 0x70);

#pragma once

#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

// Memory for what a command buffer's drawing needs once, such as shader variables. It comes from
// pages that are free again when the graphics card is done with the recording.
class alignas(64) CGraphicsMemoryFrameAllocator_NVN {
public:
  struct SFrameAllocPage {
    inline SFrameAllocPage() {}
    inline explicit SFrameAllocPage(NVNManaged::CBuffer* buffer) : mBuffer(buffer) {}

    rstl::single_ptr< NVNManaged::CBuffer > mBuffer;
  };
  // The name is a guess.
  struct SAllocation {
    void* mPointer; // ours
    ulong mAddress; // the graphics card's
  };

  CGraphicsMemoryFrameAllocator_NVN();
  ~CGraphicsMemoryFrameAllocator_NVN();

  bool Initialize(const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device,
                  const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands,
                  ulong pageSize, uint numPages);
  void Shutdown();
  SAllocation Alloc(ulong size, ulong align);
  void CheckGpuFences();

private:
  SFrameAllocPage AllocNewPage();

  uint mOffset; // in the current page
  uint mPageSize;
  ulong mAddress;
  uchar* mPointer;
  SFrameAllocPage mCurrent;
  rstl::vector< SFrameAllocPage, TGraphicsAllocator > mUsed;
  rstl::vector< TCommandBufferId, TGraphicsAllocator > mUsedIds; // of the last recording with it
  rstl::vector< SFrameAllocPage, TGraphicsAllocator > mFree;
  rstl::ncrc_ptr< CGraphicsDevice_NVN > mDevice;
  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > mCommands;
};
CHECK_SIZEOF(CGraphicsMemoryFrameAllocator_NVN, 0x80);

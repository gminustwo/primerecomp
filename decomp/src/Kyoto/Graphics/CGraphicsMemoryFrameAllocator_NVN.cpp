#include "Kyoto/Graphics/CGraphicsMemoryFrameAllocator_NVN.hpp"

#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGraphicsMemoryFrameAllocator_NVN::CGraphicsMemoryFrameAllocator_NVN()
: mOffset(0), mPageSize(0), mAddress(0), mPointer(nullptr) {}

CGraphicsMemoryFrameAllocator_NVN::~CGraphicsMemoryFrameAllocator_NVN() { Shutdown(); }

void CGraphicsMemoryFrameAllocator_NVN::Shutdown() {
  CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mCurrent.mBuffer));
  for (SFrameAllocPage& page : mUsed) {
    CFrameDelayedKiller_NVN::AddBuffer(rstl::move(page.mBuffer));
  }
  mUsed.clear();
  for (SFrameAllocPage& page : mFree) {
    CFrameDelayedKiller_NVN::AddBuffer(rstl::move(page.mBuffer));
  }
  mFree.clear();
  mDevice.reset();
  mCommands.reset();
}

bool CGraphicsMemoryFrameAllocator_NVN::Initialize(
    const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device,
    const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands, ulong pageSize,
    uint numPages) {
  Shutdown();
  mDevice = device;
  mCommands = commands;
  // At the end of a page: the first allocation gets one.
  mOffset = uint(pageSize);
  mPageSize = uint(pageSize);
  mAddress = 0;
  mPointer = nullptr;
  mUsed.reserve(numPages);
  mFree.reserve(numPages);
  mUsedIds.reserve(numPages);
  return true;
}

CGraphicsMemoryFrameAllocator_NVN::SAllocation
CGraphicsMemoryFrameAllocator_NVN::Alloc(ulong size, ulong align) {
  ulong offset = (mOffset + align - 1) & -align;
  if (offset + size > mPageSize) {
    if (mCurrent.mBuffer.get() != nullptr) {
      rstl::reserve_by_doubling(mUsed, ulong(long(mUsed.size()) + 1), 1);
      mUsed.push_back(rstl::move(mCurrent));
      rstl::reserve_by_doubling(mUsedIds, ulong(long(mUsedIds.size()) + 1), 1);
      mUsedIds.push_back(mCommands->GetCurrentId());
    }
    if (mFree.empty()) {
      mFree.push_back(AllocNewPage());
    }
    mCurrent = rstl::move(mFree.back());
    mFree.pop_back();
    mOffset = 0;
    mAddress = mCurrent.mBuffer->GetAddress();
    mPointer = static_cast< uchar* >(mCurrent.mBuffer->GetPointer());
    offset = 0;
  }
  const SAllocation result = {mPointer + offset, mAddress + offset};
  mOffset = uint(offset + size);
  return result;
}

CGraphicsMemoryFrameAllocator_NVN::SFrameAllocPage
CGraphicsMemoryFrameAllocator_NVN::AllocNewPage() {
  const uint size = mPageSize;
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, 0x1000, SGraphicsAllocCtx(kGMC_5, rstl::string_l("CGraphicsMemoryFrameAllocator")),
      SGraphicsPoolAttrs(kGMT_0, 0x22));
  if (memory.get() == nullptr) {
    return SFrameAllocPage();
  }
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  rstl::single_ptr< NVNManaged::CBuffer > buffer(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CBuffer);
  if (!buffer->Init(*mDevice, builder, memory, size)) {
    return SFrameAllocPage();
  }
  return SFrameAllocPage(buffer.release());
}

void CGraphicsMemoryFrameAllocator_NVN::CheckGpuFences() {
  rstl::reserve_by_doubling(mFree, ulong(long(mFree.size())) + ulong(long(mUsedIds.size())),
                            ulong(long(mUsedIds.size())));
  int done = 0;
  for (; done < mUsedIds.size(); ++done) {
    if (mUsedIds[ulong(long(done))].mValue > mCommands->GetCompletedId().mValue) {
      break;
    }
    mFree.push_back(rstl::move(mUsed[ulong(long(done))]));
  }
  if (done != 0) {
    mUsed.erase(mUsed.begin(), mUsed.begin() + long(done));
    mUsedIds.erase(mUsedIds.begin(), mUsedIds.begin() + long(done));
  }
}

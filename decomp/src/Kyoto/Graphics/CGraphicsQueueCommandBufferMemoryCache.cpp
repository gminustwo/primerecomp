#include "Kyoto/Graphics/CGraphicsQueueCommandBufferMemoryCache.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "rstl/reserve_by_doubling.hpp"

CCommandBufferMemoryCache::CCommandBufferMemoryCache(ulong pageSize)
: mMutex(CMutex::kR_No), mPageSize(pageSize) {}

rstl::ncrc_ptr< IGraphicsPoolAlloc > CCommandBufferMemoryCache::AllocPage() {
  mMutex.Lock();
  if (mPages.empty()) {
    rstl::ncrc_ptr< IGraphicsPoolAlloc > page = CGraphicsPoolAllocator::Alloc(
        mPageSize, 4,
        SGraphicsAllocCtx(kGMC_5, rstl::string_l("CCommandBufferMemoryCache::AllocPage")),
        SGraphicsPoolAttrs(kGMT_0, 0x22));
    rstl::reserve_by_doubling(mPages, ulong(long(mPages.size()) + 1), 1);
    mPages.push_back(rstl::move(page));
  }
  rstl::ncrc_ptr< IGraphicsPoolAlloc > page(rstl::move(mPages.back()));
  mPages.pop_back();
  mMutex.Unlock();
  return page;
}

void CCommandBufferMemoryCache::FreePages(rstl::ncrc_ptr< IGraphicsPoolAlloc >* pages, uint count) {
  mMutex.Lock();
  rstl::reserve_by_doubling(mPages, ulong(long(mPages.size())) + count, count);
  for (uint i = 0; i < count; ++i) {
    mPages.push_back(rstl::move(pages[i]));
  }
  mMutex.Unlock();
}

CControlBufferMemoryCache::CControlBufferMemoryCache(ulong pageSize)
: mMutex(CMutex::kR_No), mPageSize(pageSize) {}

rstl::single_ptr< uchar > CControlBufferMemoryCache::AllocPage() {
  mMutex.Lock();
  if (mPages.empty()) {
    rstl::single_ptr< uchar > page(static_cast< uchar* >(CMemory::Alloc(
        mPageSize, IAllocator::EHint(2), IAllocator::EScope(1), 8, "NA", "uint8")));
    rstl::reserve_by_doubling(mPages, ulong(long(mPages.size()) + 1), 1);
    mPages.push_back(rstl::move(page));
  }
  rstl::single_ptr< uchar > page(rstl::move(mPages.back()));
  mPages.pop_back();
  mMutex.Unlock();
  return page;
}

void CControlBufferMemoryCache::FreePages(rstl::single_ptr< uchar >* pages, uint count) {
  mMutex.Lock();
  rstl::reserve_by_doubling(mPages, ulong(long(mPages.size())) + count, count);
  for (uint i = 0; i < count; ++i) {
    mPages.push_back(rstl::move(pages[i]));
  }
  mMutex.Unlock();
}

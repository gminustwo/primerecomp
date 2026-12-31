#include "Kyoto/Alloc/TCachedPageAllocator.hpp"

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "rstl/tracked_allocator.hpp"

typedef TCachedPageAllocator< rstl::tracked_allocator< IAllocator::ECategory(16), IAllocator::EHint(0), 8 > > TTrackedPages;
typedef TCachedPageAllocator< rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(7) > > TPooledPages;

template void TTrackedPages::allocate(uchar*&, ulong);
template void TTrackedPages::deallocate(uchar*);
template void TPooledPages::allocate(uchar*&, ulong);
template void TPooledPages::deallocate(uchar*);

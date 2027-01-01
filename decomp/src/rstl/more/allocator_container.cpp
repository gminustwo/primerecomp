// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "rstl/allocator_container.hpp"
#include "rstl/tracked_allocator.hpp"

template rstl::allocator_container<rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>, true>::allocator_container(rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> const&);
template void rstl::allocator_container<rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>, true>::__allocator_allocate<unsigned char>(unsigned char*&, unsigned long);
template void rstl::allocator_container<rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>, true>::__allocator_deallocate<unsigned char>(unsigned char*);

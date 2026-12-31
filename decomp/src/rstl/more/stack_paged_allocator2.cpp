// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "rstl/stack_paged_allocator.hpp"
#include "rstl/tracked_allocator.hpp"

template void rstl::stack_paged_allocator<rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>, 8ul>::deallocate_all_pages();

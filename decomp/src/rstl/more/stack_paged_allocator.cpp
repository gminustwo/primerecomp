// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "rstl/stack_paged_allocator.hpp"
#include "rstl/tracked_allocator.hpp"

// Only their names matter here.

template rstl::stack_paged_allocator<rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>, 8ul>::stack_paged_allocator(unsigned long, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> const&);
template rstl::stack_paged_allocator<rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>, 8ul>::~stack_paged_allocator();

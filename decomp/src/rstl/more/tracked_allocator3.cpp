// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "rstl/tracked_allocator.hpp"

template rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>::tracked_allocator();

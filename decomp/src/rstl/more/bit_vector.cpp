// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/tracked_allocator.hpp"

template void rstl::bit_vector<rstl::growable_reserved_vector<unsigned int, 4, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> > >::insert(rstl::bit_vector<rstl::growable_reserved_vector<unsigned int, 4, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> > >::iterator, unsigned long, bool);

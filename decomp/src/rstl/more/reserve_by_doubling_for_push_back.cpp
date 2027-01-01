// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Graphics/NTextureStreaming.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

template void rstl::reserve_by_doubling_for_push_back<rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> > >(rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >&, rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::size_type);

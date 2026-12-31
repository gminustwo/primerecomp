// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Graphics/NTextureStreaming.hpp"
#include "rstl/tracked_allocator.hpp"

template void rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>::allocate<unsigned char>(unsigned char*&, unsigned long);
template void rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>::deallocate<NTextureStreaming::THandle>(NTextureStreaming::THandle*);
template void rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul>::deallocate<unsigned char>(unsigned char*);

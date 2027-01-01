#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/functional.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsVertexBufferToken;
struct SBuildVertexBufferParams;

namespace NRenderDecal {
// Keeps the vertex buffers of decals that nobody needs any more, for the next ones.
class CDecalMemoryManager {
public:
  typedef rstl::ncrc_ptr< CGraphicsVertexBufferToken > TBuffer;

  // One of the kept ones if there is one like that. The key is for AddToCache.
  TBuffer BuildVertexBufferFromParams(SBuildVertexBufferParams& params, uint& key);
  void AddToCache(TBuffer&& buffer, uint key);

private:
  typedef rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > TAllocator;
  typedef rstl::vector< TBuffer, TAllocator > TBuffers;

  rstl::key_value_vector< uint, TBuffers, rstl::less< uint >, TAllocator > mCache; // the name is a guess
};

void pre_allocate_decal_memory();
void release_decal_memory();
void pre_cache_decal_buffer(SBuildVertexBufferParams& params);

extern rstl::optional_object< CDecalMemoryManager > gpDecalMemoryManager;
} // namespace NRenderDecal

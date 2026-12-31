#pragma once

#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CFileSystemRequest;
class CGraphicsDevice_NVN;
class CGraphicsTextureToken_NVN;

// Reads the big sizes of textures while the small ones are already in use.
namespace NTextureStreaming {
enum THandle : int { kInvalidHandle = -1 }; // the value's name is a guess

bool initialize_system(); // false when it can't
bool shutdown_system();
void tick_streaming_entries(CGraphicsDevice_NVN& device, float dt);
// It takes over the request and the memory that is read into; the last two numbers say where in the pool's memory the
// unpacked data goes.
THandle register_streaming_entry(CGraphicsTextureToken_NVN* texture,
                                 rstl::ncrc_ptr< CFileSystemRequest >&& request,
                                 rstl::single_ptr< uchar >&& data, uint packedSize,
                                 const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory, uint offset,
                                 uint size);
void free_streaming_entry(THandle handle);
} // namespace NTextureStreaming

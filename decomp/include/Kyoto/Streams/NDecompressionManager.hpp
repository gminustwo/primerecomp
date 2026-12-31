#pragma once

#include "types.h"

// Decompresses on other threads.
namespace NDecompressionManager {

struct THandle {
  int mValue; // -1 for none
};

struct SRequest {
  const uchar* mSource;
  uint mSourceLen;
  uchar* mDest;
  uint mDestLen;
};
CHECK_SIZEOF(SRequest, 0x20);

void initialize();
void shutdown();
void enable_async_decompression(bool enable);
bool is_async_decompression_is_enabled();
bool is_decompression_complete(const THandle* handles, uint count);
THandle async_decompress(SRequest& request);
void free_async_decompress_handles(const THandle* handles, uint count);
void wait_until_decompression_complete(const THandle* handles, uint count);
// Does one of the jobs itself.
void sync_decompress_assist();

} // namespace NDecompressionManager

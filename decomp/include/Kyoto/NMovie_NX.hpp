#pragma once

#include "Kyoto/NMovie.hpp"
#include "nn/movie.hpp"
#include "types.h"

// What the parts of a movie player hand on, in the console's words. The names of the fields are guesses.
namespace NMovie {

struct SConfig {
  inline SConfig() {}
  inline SConfig(const SConfig& other) : mData(other.mData) {}
  inline ~SConfig() { mData.Clear(); }

  movie::MediaData mData;
};
CHECK_SIZEOF(SConfig, 0x8);

struct SBuffer {
  enum EFlags { kF_EndOfStream = 4 };

  inline SBuffer() : mTime(0), mFlags(0), mIndex(-1) {}
  inline SBuffer(void* memory, ulong size) : mData(memory, size), mTime(0), mFlags(0), mIndex(-1) {}
  inline ~SBuffer() {
    mInfo.Clear();
    mFormat.Clear();
  }

  movie::Buffer mData;
  movie::MediaData mInfo;
  movie::MediaData mFormat;
  long mTime; // microseconds
  uint mFlags;
  int mIndex; // of the decoder's buffer
};
CHECK_SIZEOF(SBuffer, 0x60);

} // namespace NMovie

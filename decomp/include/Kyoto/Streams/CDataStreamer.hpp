#pragma once

#include "rstl/auto_ptr.hpp"
#include "types.h"

// Writes one value after the other into memory, without looking whether there is room. The names of the members are
// guesses.
class CDataStreamer {
public:
  inline CDataStreamer() : mCursor(nullptr), mSize(0) {}
  inline CDataStreamer(uchar* data, uint size) : mCursor(data), mData(data, false), mSize(size) {}

  inline void Reset(uchar* data, uint size) {
    mSize = size;
    mData = rstl::auto_ptr< uchar >(data, false);
    mCursor = data;
  }
  template < typename T >
  inline void Put(const T& value) {
    __builtin_memcpy(mCursor, &value, sizeof(T));
    mCursor += sizeof(T);
  }
  inline uchar* GetCursor() const { return mCursor; }
  inline void Skip(uint size) { mCursor += size; }

private:
  uchar* mCursor;
  rstl::auto_ptr< uchar > mData; // only what it owns is freed
  uint mSize;
};
CHECK_SIZEOF(CDataStreamer, 0x20);

#pragma once

#include "Kyoto/CFourCC.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// The head of a part of a file: what it is and how long. The names of the fields are guesses.
class CChunkDescriptor {
public:
  CChunkDescriptor(CInputStream& in);
  explicit CChunkDescriptor(const CFourCC& type);

  void PutTo(COutputStream& out) const;

  inline const CFourCC& GetType() const { return mType; }
  inline ulong GetSize() const { return mSize; }
  // To where the next one begins.
  inline ulong GetWholeSize() const { return mSkip + skChunkDescSize + mSize; }

  static const size_t skChunkDescSize;

private:
  CFourCC mType;
  ulong mSize; // without the head
  uint mVersion;
  ulong mSkip; // bytes between the head and what it's the head of
};
CHECK_SIZEOF(CChunkDescriptor, 0x20);

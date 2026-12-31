#pragma once

#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/vector.hpp"
#include "types.h"


// The texts of a level's script objects, in a few big blocks. A place in the pool is a block's number above an offset
// in it. Member names are guesses.
class CScriptStringPoolBase {
public:
  inline CScriptStringPoolBase() : mBlockShift(0), mOffsetMask(0) {}
  inline explicit CScriptStringPoolBase(int shift) : mBlockShift(shift), mOffsetMask(~(-1 << (shift & 31))) {}

  static void SkipStringPoolInStream(CInputStream& in);
  void ValidateStringPoolLookup(int offset, int length, int blockLength) const;

protected:
  int mBlockShift;
  int mOffsetMask;
};

template < typename String >
class CScriptStringPool : public CScriptStringPoolBase {
public:
  inline CScriptStringPool() {}
  inline CScriptStringPool(CInputStream& in) {
    const CChunkDescriptor chunk(in);
    static_cast< CScriptStringPoolBase& >(*this) = CScriptStringPoolBase(in.ReadInt32());
    mBlocks.push_back(in, rstl::false_type());
  }

  inline String Lookup(int place, int length) const {
    const int offset = place & mOffsetMask;
    const String& block = mBlocks[place >> mBlockShift];
    ValidateStringPoolLookup(offset, length, int(block.size()));
    return block.substr_shared(ulong(long(offset)), ulong(long(length)));
  }

private:
  rstl::vector< String > mBlocks;
};

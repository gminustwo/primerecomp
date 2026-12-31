#include "Kyoto/Graphics/CGraphicsHandleIndexer_NVN.hpp"

namespace {

const uint kFull = ~0u;

inline uint LowestClearBit(uint word) {
  uint bit = 0;
  if ((word & 0xffff) == 0xffff) {
    word >>= 16;
    bit = 16;
  }
  if ((word & 0xff) == 0xff) {
    word >>= 8;
    bit += 8;
  }
  if ((word & 0xf) == 0xf) {
    word >>= 4;
    bit += 4;
  }
  if ((word & 3) == 3) {
    word >>= 2;
    bit += 2;
  }
  return bit + (word & 1);
}

} // namespace

CGraphicsHandleIndexer_NVN::CGraphicsHandleIndexer_NVN(uint first, uint count)
: mFirst(first), mCount(count), mWord(0), mTaken(ulong((count + 31) / 32)), mNumTaken(0) {}

uint CGraphicsHandleIndexer_NVN::AllocId() {
  // Begins behind the last one, which is looked at again in the end.
  const uint words = mCount / 32;
  uint word = mWord;
  uint i = word;
  do {
    i = (i + 1) % words;
    if (i == word) {
      if (mTaken[ulong(i)] == kFull) {
        return kInvalidId;
      }
      break;
    }
  } while (mTaken[ulong(i)] == kFull);
  word = i;

  const uint bit = LowestClearBit(mTaken[ulong(word)]);
  mTaken[ulong(word)] |= 1u << bit;
  ++mNumTaken;
  mWord = word;
  return mFirst + word * 32 + bit;
}

void CGraphicsHandleIndexer_NVN::FreeId(uint id) {
  const uint i = id - mFirst;
  mTaken[ulong(i / 32)] &= ~(1u << (i % 32));
  --mNumTaken;
}

bool CGraphicsHandleIndexer_NVN::IsAllocated(uint id) const {
  const uint i = id - mFirst;
  return (mTaken[ulong(i / 32)] >> (i % 32)) & 1;
}

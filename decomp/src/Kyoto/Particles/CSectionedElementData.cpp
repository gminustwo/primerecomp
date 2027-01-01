#include "Kyoto/Particles/CSectionedElementData.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"

CSectionedElementData::CSectionedElementData()
: mCounts{0, 0}, mFindCounts{false, false}, mShuffleLater(false), mDimensions(0) {}

void CSectionedElementData::Init(CBuildContext& ctx, CElementTypeInt& count,
                                 NeedsShuffling shuffling) {
  mDimensions = 1;
  bool known = true;
  if (count->IsConstant(nullptr)) {
    int value = 1;
    count->GetConstValue(value);
    if (value == 0) {
      known = false;
      mFindCounts[0] = true;
      mShuffleLater = shuffling == kNS_Yes;
    } else {
      mCounts[0] = uchar(value);
    }
  }
  if (shuffling == kNS_Yes && known) {
    int value = 1;
    count->GetConstValue(value);
    CParticleDataFactory::SetUpShuffledIndexing(ctx, value, mShuffler);
  }
}

void CSectionedElementData::Init(CBuildContext& ctx, IElement** counts, int numCounts,
                                 NeedsShuffling shuffling) {
  mDimensions = uchar(numCounts);
  bool known = true;
  for (int i = 0; i < numCounts; ++i) {
    if (counts[i]->IsConstant(nullptr)) {
      int value = 1;
      counts[i]->GetConstValue(value);
      if (value == 0) {
        known = false;
        mFindCounts[i] = true;
        mShuffleLater = shuffling == kNS_Yes;
      } else {
        mCounts[i] = uchar(value);
      }
    }
  }
  if (shuffling == kNS_Yes && known) {
    int total = 1;
    for (int i = 0; i < numCounts; ++i) {
      int value = 1;
      counts[i]->GetConstValue(value);
      total *= value;
    }
    CParticleDataFactory::SetUpShuffledIndexing(ctx, total, mShuffler);
  }
}

// One section for each particle, 128 at most.
static inline short GetMaxParticles(const CBuildContext& ctx) {
  IElement* const element =
      static_cast< CGenDescription* >(ctx.mDescription)->mEmitter.mMaxParticles.get();
  short count = 1;
  int value = 1;
  if (!element->HasAddlVarRef(nullptr)) {
    element->GetConstValue(value);
    count = short(value);
    count = count > 127 ? 128 : count < 2 ? 1 : count;
  }
  return count;
}

void CSectionedElementData::Compile1d(CBuildContext& ctx) {
  if (!mFindCounts[0]) {
    return;
  }
  const ushort count = GetMaxParticles(ctx);
  mCounts[0] = uchar(count);
  if (mShuffleLater) {
    CParticleDataFactory::SetUpShuffledIndexing(ctx, count, mShuffler);
  }
}

void CSectionedElementData::Compile2d(CBuildContext& ctx) {
  if (!mFindCounts[0] && !mFindCounts[1]) {
    return;
  }
  const ushort count = GetMaxParticles(ctx);
  if (!mFindCounts[0]) {
    mCounts[0] = mCounts[0] != 0 ? mCounts[0] : 1;
    mCounts[1] = uchar(count) / mCounts[0];
  } else if (!mFindCounts[1]) {
    mCounts[1] = mCounts[1] != 0 ? mCounts[1] : 1;
    mCounts[0] = uchar(count) / mCounts[1];
  } else {
    const int side = int(FastSqrtF(float(uchar(count))));
    mCounts[0] = uchar(side);
    mCounts[1] = uchar(side);
    if (uint((side + 1) * side) <= count) {
      mCounts[0] = uchar(side + 1);
    }
  }
  if (mShuffleLater) {
    CParticleDataFactory::SetUpShuffledIndexing(ctx, mCounts[1] * mCounts[0], mShuffler);
  }
}

// The first bit that isn't set; -1 if all are.
static inline int FindFree(uint used) {
  const int bit = ~used != 0 ? __builtin_ctz(~used) : 32;
  return bit < 32 ? bit : -1;
}

uchar CIndexShuffler::NextIndex(const NEvaluator::CVarContext& ctx) const {
  uint* const used = &ctx.Var< uint >(mUsed);
  const uchar index = uchar(ctx.mRandom->RangeI(0, mCount - 1));
  const uchar word = index >> 5;
  const uint bit = 1u << (index & 31);
  if ((used[word] & bit) != 0) {
    // It's used up: the next free one after it, or else the first one.
    const int lastWord = (uchar(mCount + 31) >> 5) - 1;
    uchar i = word;
    int free = FindFree(used[i]);
    while (i < lastWord) {
      if (free >= 0) {
        used[i] |= 1u << free;
        return uchar(free + i * 32);
      }
      ++i;
      free = FindFree(used[i]);
    }
    if (free >= 0 && ((mCount & 31) == 0 || free < (mCount & 31))) {
      used[i] |= 1u << free;
      return uchar(free + i * 32);
    }
    for (i = 0; i < word; ++i) {
      free = FindFree(used[i]);
      if (free >= 0) {
        used[i] |= 1u << free;
        return uchar(free + i * 32);
      }
    }
    CBasics::FastZeroMemory(used, (uchar(mCount + 31) >> 5) * sizeof(uint));
  }
  used[word] |= bit;
  return index;
}

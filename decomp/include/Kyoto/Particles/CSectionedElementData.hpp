#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "types.h"

class CBuildContext;

// Gives each number below a count once, in random order, and then begins again. One bit for each
// number in the variables tells which ones are used up.
class CIndexShuffler {
public:
  inline CIndexShuffler() : mCount(0) {}

  uchar NextIndex(const NEvaluator::CVarContext& ctx) const;

  uchar mCount;
  NEvaluator::SAddVarAddress mUsed;
};
CHECK_SIZEOF(CIndexShuffler, 0x8);

// Where the "with variance" elements put particles: a line or area is split into sections, and each
// particle goes to another one.
class CSectionedElementData {
public:
  enum NeedsShuffling { kNS_No, kNS_Yes }; // the values are guesses

  CSectionedElementData();

  void Init(CBuildContext& ctx, CElementTypeInt& count, NeedsShuffling shuffling);
  void Init(CBuildContext& ctx, IElement** counts, int numCounts, NeedsShuffling shuffling);
  void Compile1d(CBuildContext& ctx);
  void Compile2d(CBuildContext& ctx);

  CIndexShuffler mShuffler;
  uchar mCounts[2];     // sections, if they are constant
  bool mFindCounts[2];  // from the number of particles when it is compiled
  bool mShuffleLater;   // when the counts are found
  uchar mDimensions;
};
CHECK_SIZEOF(CSectionedElementData, 0x10);

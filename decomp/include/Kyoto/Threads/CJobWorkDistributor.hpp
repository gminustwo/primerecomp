#pragma once

#include "types.h"

// The names of the fields are guesses.
struct SJobWorkRange {
  SJobWorkRange(uint begin, uint end);

  uint mBegin;
  uint mEnd;
};

// Splits work between jobs: this is one of so many.
class CJobWorkDistributor {
public:
  CJobWorkDistributor(uint index, uint count);
  ~CJobWorkDistributor();

  // This job's part of so many items. All parts but the last are a multiple of the alignment, a power of two.
  SJobWorkRange GenerateRange(uint total, uint alignment) const;

private:
  uint mIndex;
  uint mCount;
};

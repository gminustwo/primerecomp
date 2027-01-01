#pragma once

#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRandom16;

// Numbers from 0 to below a range, without the runs and patterns that don't look random. The names of the fields are
// guesses.
class CFilteredRandomRange {
public:
  CFilteredRandomRange();
  virtual ~CFilteredRandomRange();

  virtual int Next(CRandom16& rand, int range);

  inline void SetMaxRunLength(int length) { mMaxRunLength = length; }

protected:
  // `last` is the number that came before and is not to come again; of ranges over 16 it still can.
  virtual int __Next(CRandom16& rand, int range, int last);
  virtual int GetPercentChance(int range, int value) const;
  virtual int GetMaxRunLength(int range, int value) const;

private:
  enum { kHistory = 10, kMaxTries = 50 };

  bool LooksRandom(int range); // always inlined

  int mMaxRunLength;
  int mHistory[kHistory];                 // the last one is the newest
  rstl::reserved_vector< int, 16 >* mLeft; // what Next can still try
};
CHECK_SIZEOF(CFilteredRandomRange, 0x40);

// The same with numbers of different weight.
class CFilteredRandomWeightedRange : public CFilteredRandomRange {
public:
  CFilteredRandomWeightedRange(int count, const float* weights);
  ~CFilteredRandomWeightedRange() override;

  int Next(CRandom16& rand);
  void SetWeight(int index, float weight);

protected:
  int Next(CRandom16& rand, int range) override;
  int __Next(CRandom16& rand, int range, int last) override;
  int GetPercentChance(int range, int value) const override;

private:
  void CalculateTotalWeight();

  rstl::vector< float > mWeights;
  float mTotalWeight;
  rstl::reserved_vector< float, 16 >* mLeftWeights; // what Next can still try; 0 for what it did
  float mLeftTotalWeight;
};
CHECK_SIZEOF(CFilteredRandomWeightedRange, 0x68);

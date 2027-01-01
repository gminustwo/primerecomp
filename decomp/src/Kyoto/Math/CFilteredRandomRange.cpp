#include "Kyoto/Math/CFilteredRandomRange.hpp"

#include "Kyoto/CRandom16.hpp"

// By half the chance in percent; the name is a guess.
static const int skMaxRunLengths[50] = {
    1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 7, 8, 9, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
};

CFilteredRandomRange::CFilteredRandomRange()
: mMaxRunLength(1), mHistory{3, 8, 0, 6, 7, 9, 7, 0, 3, 5}, mLeft(nullptr) {}

CFilteredRandomRange::~CFilteredRandomRange() {}

int CFilteredRandomRange::GetPercentChance(int range, int value) const {
  const int percent = int(100.f / float(range));
  return percent < 99 ? percent : 99;
}

int CFilteredRandomRange::GetMaxRunLength(int range, int value) const {
  return skMaxRunLengths[GetPercentChance(range, value) / 2];
}

int CFilteredRandomRange::__Next(CRandom16& rand, int range, int last) {
  if (range > 16) {
    return rand.RangeI(0, range - 1);
  }
  rstl::reserved_vector< int, 16 >& left = *mLeft;
  if (left.size() == 0) {
    for (int i = 0; i < range; ++i) {
      left.push_back(i);
    }
  } else if (left.size() > 1) {
    int i = 0;
    while (i < left.size() && left[i] != last) {
      ++i;
    }
    for (; i < left.size() - 1; ++i) {
      left[i] = left[i + 1];
    }
    left.pop_back();
  }
  return left[rand.RangeI(0, left.size() - 1)];
}

inline bool CFilteredRandomRange::LooksRandom(int range) {
  const int* const h = mHistory;
  const int longest = GetMaxRunLength(range, h[9]);
  const int maxRun = mMaxRunLength < longest ? mMaxRunLength : longest;
  int run = 1;
  for (int i = 8; i >= 0 && h[9] == h[i]; --i) {
    if (++run > maxRun) {
      return false;
    }
  }

  const int percent = GetPercentChance(range, h[9]);
  if (percent < 50) {
    int count = 1;
    for (int i = 8; i >= 0; --i) {
      count += h[i] == h[9];
    }
    if (count > percent / 5) {
      return false;
    }
  }

  // Two pairs, then the same two twice, then three and the same again, also backward.
  if (h[9] == h[8] && h[7] == h[6]) {
    return false;
  }
  if (range < 4) {
    return true;
  }
  if (h[9] == h[7] && h[8] == h[6]) {
    return false;
  }
  if (range < 6) {
    return true;
  }
  for (int i = 6; i >= 3; --i) {
    if (h[9] == h[i] && h[8] == h[i - 1] && h[7] == h[i - 2]) {
      return false;
    }
    if (h[9] == h[i - 2] && h[8] == h[i - 1] && h[7] == h[i]) {
      return false;
    }
  }
  return true;
}

int CFilteredRandomRange::Next(CRandom16& rand, int range) {
  for (int i = 0; i < kHistory - 1; ++i) {
    mHistory[i] = mHistory[i + 1];
  }
  if (range == 1) {
    mHistory[9] = 0;
    return 0;
  }
  rstl::reserved_vector< int, 16 > left;
  mLeft = &left;
  const int tries = range < kMaxTries ? range : int(kMaxTries);
  int value = mHistory[9];
  for (int i = 0; i < tries; ++i) {
    value = __Next(rand, range, value);
    mHistory[9] = value;
    if (LooksRandom(range)) {
      break;
    }
  }
  return mHistory[9];
}

CFilteredRandomWeightedRange::CFilteredRandomWeightedRange(int count, const float* weights)
: mTotalWeight(0.f), mLeftWeights(nullptr), mLeftTotalWeight(0.f) {
  mWeights.reserve(count);
  for (int i = 0; i < count; ++i) {
    mWeights.push_back(weights[i]);
  }
  CalculateTotalWeight();
}

CFilteredRandomWeightedRange::~CFilteredRandomWeightedRange() {}

void CFilteredRandomWeightedRange::CalculateTotalWeight() {
  mTotalWeight = 0.f;
  for (int i = 0; i < int(mWeights.size()); ++i) {
    mTotalWeight += mWeights[i];
  }
}

int CFilteredRandomWeightedRange::GetPercentChance(int range, int value) const {
  const int percent = int(mWeights[value] * 100.f / mTotalWeight);
  return percent < 99 ? percent : 99;
}

void CFilteredRandomWeightedRange::SetWeight(int index, float weight) {
  mWeights[index] = weight;
  CalculateTotalWeight();
}

// The first at which the sum of the weights reaches the target, or the last one.
static inline int FindByWeight(const float* weights, int count, float target) {
  float sum = 0.f;
  int i = 0;
  for (; i < count - 1; ++i) {
    sum += weights[i];
    if (sum >= target) {
      break;
    }
  }
  return i;
}

int CFilteredRandomWeightedRange::__Next(CRandom16& rand, int range, int last) {
  if (range > 16) {
    const float target = mTotalWeight * rand.Float();
    return FindByWeight(mWeights.data(), int(mWeights.size()), target);
  }
  rstl::reserved_vector< float, 16 >& left = *mLeftWeights;
  if (left.size() == 0) {
    for (int i = 0; i < range; ++i) {
      left.push_back(mWeights[i]);
    }
    mLeftTotalWeight = mTotalWeight;
  } else {
    mLeftTotalWeight -= left[last];
    left[last] = 0.f;
  }
  const float target = mLeftTotalWeight * rand.Float();
  return FindByWeight(left.data(), left.size(), target);
}

int CFilteredRandomWeightedRange::Next(CRandom16& rand) {
  rstl::reserved_vector< float, 16 > left;
  mLeftWeights = &left;
  return CFilteredRandomRange::Next(rand, int(mWeights.size()));
}

int CFilteredRandomWeightedRange::Next(CRandom16& rand, int range) { return CFilteredRandomRange::Next(rand, range); }

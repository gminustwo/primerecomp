#include "Kyoto/Threads/CJobWorkDistributor.hpp"

#include "rstl/algorithm.hpp"

SJobWorkRange::SJobWorkRange(uint begin, uint end) : mBegin(begin), mEnd(end) {}

CJobWorkDistributor::CJobWorkDistributor(uint index, uint count) : mIndex(index), mCount(count) {}

CJobWorkDistributor::~CJobWorkDistributor() {}

SJobWorkRange CJobWorkDistributor::GenerateRange(uint total, uint alignment) const {
  const uint each = (alignment + (total + mCount - 1) / mCount - 1) & -alignment;
  return SJobWorkRange(rstl::min_val(each * mIndex, total), rstl::min_val(each * (mIndex + 1), total));
}

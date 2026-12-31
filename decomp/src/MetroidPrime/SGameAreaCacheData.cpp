#include "MetroidPrime/SGameAreaCacheData.hpp"

#include "MetroidPrime/CDependencyGroupManager.hpp"

namespace NGameArea {

SGameAreaCacheData::SGameAreaCacheData() {}

SGameAreaCacheData::~SGameAreaCacheData() {}

SGameAreaCacheData::SGameAreaCacheData(SGameAreaCacheData&& other)
: mTokens(rstl::move(other.mTokens))
, mLoadUnits(rstl::move(other.mLoadUnits))
, mPromotedContent(rstl::move(other.mPromotedContent)) {}

SGameAreaCacheData& SGameAreaCacheData::operator=(SGameAreaCacheData&& other) {
  mTokens = rstl::move(other.mTokens);
  mLoadUnits = rstl::move(other.mLoadUnits);
  mPromotedContent = rstl::move(other.mPromotedContent);
  return *this;
}

} // namespace NGameArea

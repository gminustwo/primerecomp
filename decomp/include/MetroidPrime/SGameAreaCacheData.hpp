#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDependencyGroupManager;

namespace NGameArea {

// What stays when an area goes, for its next time. The names of the fields are guesses.
struct SGameAreaCacheData {
  SGameAreaCacheData();
  SGameAreaCacheData(SGameAreaCacheData&& other);
  ~SGameAreaCacheData();
  SGameAreaCacheData& operator=(SGameAreaCacheData&& other);

  rstl::vector< CToken > mTokens;
  rstl::vector< CGuid > mLoadUnits;
  rstl::single_ptr< CDependencyGroupManager > mPromotedContent;
};
CHECK_SIZEOF(SGameAreaCacheData, 0x28);

} // namespace NGameArea

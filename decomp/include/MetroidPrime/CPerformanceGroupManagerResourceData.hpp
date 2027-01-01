#pragma once

#include "Kyoto/CGuid.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// What an area's file says about the layers that are turned on and off together. The names of the fields are guesses.
struct CScriptPerformanceGroupResourceData {
  CScriptPerformanceGroupResourceData(CInputStream& in);

  CGuid mId;
  bool mActive; // from the start
  rstl::vector< CGuid > mLayers;
};
CHECK_SIZEOF(CScriptPerformanceGroupResourceData, 0x28);

struct CPerformanceGroupManagerResourceData {
  void InitializeFromStream(CInputStream& in);

  rstl::vector< CScriptPerformanceGroupResourceData > mGroups;
};
CHECK_SIZEOF(CPerformanceGroupManagerResourceData, 0x10);

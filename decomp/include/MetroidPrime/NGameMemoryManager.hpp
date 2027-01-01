#pragma once

#include "types.h"

namespace NGameMemoryManager {

// What a bucket's memory is for. The first nine are an area's, by its NGameArea::ERoomType.
enum EMemoryType : uchar {
  kMT_Area,
  kMT_ZoneOrFrontEnd,
  kMT_Universe,
  kMT_HUD,
  kMT_PauseMenu,
  kMT_Kernel,
  kMT_Hallway,
  kMT_Hub,
  kMT_Level,
  kMT_Preload,
  kMT_Max,
  kMT_Invalid = 0xff
};

} // namespace NGameMemoryManager

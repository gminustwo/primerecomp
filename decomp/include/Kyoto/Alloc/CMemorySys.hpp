#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "types.h"

// Starts CMemory and its pools, and ends them.
class CMemorySys {
public:
  enum EDebugLayers : uchar { kDL_None = 0, kDL_Some = 1, kDL_Default = 2, kDL_All = 3 };

  CMemorySys(IAllocator* allocator, EDebugLayers layers); // null: the game's
  ~CMemorySys();

  static IAllocator& GetGameAllocator();
  static IAllocator* GetToolsAllocator();
  static EDebugLayers GetDebugLayers();

private:
  static void PrivateInitialize(IAllocator* allocator);
  static void PrivateShutdown();
};
